/**
 * @file RedisListManager.cpp
 * @brief Implements the RedisListManager class, handling Redis list operations.
 *
 * This file contains the implementation details for various list operations,
 * including manipulation of list elements, index normalization, and type checking.
 */

#include "../../include/managers/RedisListManager.h"
#include "../../include/RedisDatabase.h"
#include "../../include/values/RedisValue.h"
#include "../../include/exceptions/RedisWrongTypeException.h"

#include <algorithm>
#include <iterator>

RedisListManager::RedisListManager(
    std::unordered_map<std::string, std::unique_ptr<IRedisValue>>& store_ref,
    RedisDatabase& db_ref
) : store(store_ref), db(db_ref) {}

std::pair<long long, long long> RedisListManager::normalizeListRangeIndices(long long start, long long stop, long long list_size) const
{
    if (start < 0)
        start = list_size + start;
    if (stop < 0)
        stop = list_size + stop;

    // Clamp indices to valid bounds
    if (start < 0)
        start = 0;
    // Note: stop can be greater than list_size - 1, which means 'to the end of the list'.
    // Here we clamp it to list_size - 1 for direct array access in `lrange` later,
    // as the loop `i <= stop` will naturally handle iterating up to list_size - 1.
    if (stop >= list_size)
        stop = list_size - 1;

    return {start, stop};
}

long long RedisListManager::llen(const std::string& key)
{
    auto it = store.find(key);

    if (!db.validateKey(it))
        return 0;
    
    if (auto* list_val = dynamic_cast<RedisListValue*>(it->second.get()))
        return static_cast<long long>(list_val->value.size());

    throw RedisWrongTypeException();
}

std::vector<std::string> RedisListManager::lrange(const std::string& key, long long start_raw_index, long long stop_raw_index)
{
    auto it = store.find(key);

    if (!db.validateKey(it))
        return {};

    RedisListValue* list_val = dynamic_cast<RedisListValue*>(it->second.get());
    if (!list_val)
        throw RedisWrongTypeException();

    const auto& internal_list = list_val->value;
    long long list_size = static_cast<long long>(internal_list.size());

    auto [start, stop] = normalizeListRangeIndices(start_raw_index, stop_raw_index, list_size);

    // If normalized start is greater than normalized stop, or list is empty, return empty vector.
    if (start > stop || list_size == 0) 
        return {};
    
    std::vector<std::string> result_elements;
    long long num_elements_to_copy = stop - start + 1;

    if (num_elements_to_copy > 0)
        result_elements.reserve(num_elements_to_copy);

    for (long long i = start; i <= stop; ++i)
        result_elements.push_back(internal_list[i]);

    return result_elements;
}

void RedisListManager::lpush(const std::string &key, const std::string &value)
{
    auto it = store.find(key);

    if (db.validateKey(it))
    {
        if (auto* list_val = dynamic_cast<RedisListValue*>(it->second.get()))
        {
            list_val->value.insert(list_val->value.begin(), value);
            return;
        }
        
        throw RedisWrongTypeException();
    }
    
    // If key does not exist or was expired, create a new list with the value.
    auto new_list_val = std::make_unique<RedisListValue>(ListValue{value});
    store[key] = std::move(new_list_val);
}

void RedisListManager::rpush(const std::string &key, const std::string &value)
{
    auto it = store.find(key);

    if (db.validateKey(it))
    {
        if (auto* list_val = dynamic_cast<RedisListValue*>(it->second.get()))
        {
            list_val->value.push_back(value);
            return;
        }
        
        throw RedisWrongTypeException();
    }

    // If key does not exist or was expired, create a new list with the value.
    auto new_list_val = std::make_unique<RedisListValue>(ListValue{value});
    store[key] = std::move(new_list_val);
}

bool RedisListManager::lpop(const std::string &key, std::string &out_value)
{
    auto it = store.find(key);

    if (!db.validateKey(it))
        return false;
    
    RedisListValue* list_val = dynamic_cast<RedisListValue*>(it->second.get());
    if (!list_val)
        throw RedisWrongTypeException();

    if (!list_val->value.empty())
    {
        out_value = list_val->value.front();
        list_val->value.erase(list_val->value.begin());

        if (list_val->value.empty())
            store.erase(it);

        return true;
    }

    return false;
}

bool RedisListManager::rpop(const std::string &key, std::string &out_value)
{
    auto it = store.find(key);

    if (!db.validateKey(it))
        return false;

    RedisListValue *list_val = dynamic_cast<RedisListValue *>(it->second.get());
    if (!list_val)
        throw RedisWrongTypeException();

    if (list_val->value.empty())
        return false;

    out_value = list_val->value.back();
    list_val->value.pop_back();

    if (list_val->value.empty())
        store.erase(it);

    return true;
}

long long RedisListManager::lrem(const std::string &key, long long count, const std::string &value)
{
    auto it = store.find(key);

    if (!db.validateKey(it))
        return 0;

    RedisListValue *list_val = dynamic_cast<RedisListValue *>(it->second.get());
    if (!list_val)
        throw RedisWrongTypeException();

    auto &lst = list_val->value; // Reference to the underlying std::vector
    long long removed_count = 0;

    // Case 1: Remove all occurrences of value
    if (count == 0)
    {
        auto new_end = std::remove(lst.begin(), lst.end(), value);
        removed_count = static_cast<long long>(std::distance(new_end, lst.end()));
        lst.erase(new_end, lst.end());
    }
    // Case 2: Remove 'count' occurrences from the head
    else if (count > 0)
    {
        size_t current_write_idx = 0;

        for (size_t i = 0; i < lst.size(); ++i)
        {
            if (lst[i] == value && removed_count < count)
                ++removed_count;
            else
                lst[current_write_idx++] = lst[i];
        }

        lst.resize(current_write_idx);
    }
    // Case 3: Remove 'abs(count)' occurrences from the tail
    else // count < 0
    {
        long long abs_count = -count;

        std::vector<std::string> temp_list;
        temp_list.reserve(lst.size());

        for (long long i = static_cast<long long>(lst.size()) - 1; i >= 0; --i)
        {
            if (lst[i] == value && removed_count < abs_count)
                ++removed_count;
            else
                temp_list.push_back(lst[i]);
        }

        std::reverse(temp_list.begin(), temp_list.end());

        lst = std::move(temp_list);
    }

    if (lst.empty())
        store.erase(it);

    return removed_count;
}

bool RedisListManager::lindex(const std::string &key, long long index, std::string &out_value)
{
    auto it = store.find(key);

    if (!db.validateKey(it))
        return false;
    
    RedisListValue* list_val = dynamic_cast<RedisListValue*>(it->second.get());
    if (!list_val)
        throw RedisWrongTypeException();

    const auto& lst = list_val->value;
    long long list_size = static_cast<long long>(lst.size());

    // Normalize negative index (e.g., -1 refers to the last element).
    if (index < 0)
        index = list_size + index;

    // Check if the normalized index is within valid bounds.
    if (index < 0 || index >= list_size)
        return false;
    
    out_value = lst[index];

    return true;
}

OperationStatus RedisListManager::lset(const std::string &key, long long index, const std::string &value)
{
    auto it = store.find(key);

    if (!db.validateKey(it))
        return OperationStatus::KEY_NOT_FOUND;

    RedisListValue *list_val = dynamic_cast<RedisListValue *>(it->second.get());
    if (!list_val)
        throw RedisWrongTypeException();

    auto &lst = list_val->value;
    long long list_size = static_cast<long long>(lst.size());

    // Normalize negative index (e.g., -1 refers to the last element).
    if (index < 0)
        index = list_size + index;

    // Check if the normalized index is within valid bounds.
    if (index >= 0 && index < list_size)
    {
        lst[index] = value;
        return OperationStatus::OK;
    }

    return OperationStatus::INDEX_OUT_OF_RANGE;
}