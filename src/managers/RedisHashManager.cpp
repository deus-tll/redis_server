/**
 * @file RedisHashManager.cpp
 * @brief Implements the RedisHashManager class, handling Redis hash operations.
 *
 * This file contains the implementation details for various hash operations,
 * including field manipulation, existence checks, and retrieval of hash contents.
 */

#include "../../include/managers/RedisHashManager.h"
#include "../../include/RedisDatabase.h"
#include "../../include/values/RedisValue.h"
#include "../../include/exceptions/RedisWrongTypeException.h"

RedisHashManager::RedisHashManager(
    std::unordered_map<std::string, std::unique_ptr<IRedisValue>>& store_ref,
    RedisDatabase& db_ref
) : store(store_ref), db(db_ref) {}

bool RedisHashManager::hset(const std::string &key, const std::string &field, const std::string &value)
{
    auto it = store.find(key);
    bool is_new_field = true;

    if (db.validateKey(it))
    {
        if (auto* hash_val = dynamic_cast<RedisHashValue*>(it->second.get()))
        {
            if (hash_val->value.count(field) > 0)
                is_new_field = false;
            
            hash_val->value[field] = value;

            return is_new_field;
        }

        throw RedisWrongTypeException();
    }

    // If the key is not found, or is expired/of the wrong type and deleted.
    // Create a new hash and add the field. This is always a new field.
    auto new_hash_val = std::make_unique<RedisHashValue>();
    new_hash_val->value[field] = value;
    store[key] = std::move(new_hash_val);

    return true;
}

bool RedisHashManager::hget(const std::string &key, const std::string &field, std::string& out_value)
{
    auto it = store.find(key);

    if (!db.validateKey(it))
        return false;

    if (auto* hash_val = dynamic_cast<RedisHashValue*>(it->second.get()))
    {
        auto field_it = hash_val->value.find(field);

        if (field_it != hash_val->value.end())
        {
            out_value = field_it->second;
            return true;
        }
        
        return false;
    }
    
    throw RedisWrongTypeException();
}

bool RedisHashManager::hexists(const std::string &key, const std::string &field)
{
    auto it = store.find(key);

    if (!db.validateKey(it))
        return false;

    if (auto* hash_val = dynamic_cast<RedisHashValue*>(it->second.get()))
        return hash_val->value.count(field) > 0;

    // If key exists but is not a hash type, return false (as if field doesn't exist in a hash).
    return false;
}

bool RedisHashManager::hdel(const std::string &key, const std::string &field)
{
    auto it = store.find(key);

    if (!db.validateKey(it))
        return false;

    if (auto* hash_val = dynamic_cast<RedisHashValue*>(it->second.get()))
    {
        bool deleted = hash_val->value.erase(field) > 0;

        if (hash_val->value.empty())
            store.erase(it);
        
        return deleted;
    }

    // Key exists but is not a hash type.
    return false;
}

std::unordered_map<std::string, std::string> RedisHashManager::hgetall(const std::string &key)
{
    auto it = store.find(key);

    if (!db.validateKey(it))
        return {};

    if (auto* hash_val = dynamic_cast<RedisHashValue*>(it->second.get()))
        return hash_val->value;

    throw RedisWrongTypeException();
}

std::vector<std::string> RedisHashManager::hkeys(const std::string &key)
{
    auto it = store.find(key);

    if (!db.validateKey(it))
        return {};

    if (auto* hash_val = dynamic_cast<RedisHashValue*>(it->second.get()))
    {
        std::vector<std::string> fields;
        fields.reserve(hash_val->value.size());

        for (const auto& pair : hash_val->value)
            fields.push_back(pair.first);

        return fields;
    }
    
    throw RedisWrongTypeException();
}

std::vector<std::string> RedisHashManager::hvals(const std::string &key)
{
    auto it = store.find(key);

    if (!db.validateKey(it))
        return {};

    std::vector<std::string> values = {};

    if (auto* hash_val = dynamic_cast<RedisHashValue*>(it->second.get()))
    {
        for (const auto& pair : hash_val->value)
            values.push_back(pair.second);

        return values;
    }

    throw RedisWrongTypeException();
}

long long RedisHashManager::hlen(const std::string &key)
{
    auto it = store.find(key);

    if (!db.validateKey(it))
        return 0;

    if (auto* hash_val = dynamic_cast<RedisHashValue*>(it->second.get()))
        return static_cast<long long>(hash_val->value.size());

    throw RedisWrongTypeException();
}

void RedisHashManager::hmset(const std::string &key, const std::vector<std::pair<std::string, std::string>>& fieldValues)
{
    auto it = store.find(key);

    if (db.validateKey(it))
    {
        if (auto* hash_val = dynamic_cast<RedisHashValue*>(it->second.get()))
        {
            for (const auto& pair : fieldValues)
                hash_val->value[pair.first] = pair.second;

            return;
        }
        
        throw RedisWrongTypeException();
    }

    // If the key is not found, or it has expired/is of the wrong type and is deleted
    // Create a new hash and add all fields
    auto new_hash_val = std::make_unique<RedisHashValue>();

    for (const auto& pair : fieldValues)
        new_hash_val->value[pair.first] = pair.second;

    store[key] = std::move(new_hash_val);
}