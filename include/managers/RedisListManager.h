/**
 * @file RedisListManager.h
 * @brief Declares the RedisListManager class, responsible for Redis list operations.
 *
 * This file defines the RedisListManager, which handles operations specifically
 * related to Redis list data types, such as manipulating list elements (push, pop,
 * range, set, remove, index, length). It interacts with the main database store
 * and utilizes RedisDatabase's helpers for key validation.
 */

#ifndef REDIS_LIST_MANAGER_H
#define REDIS_LIST_MANAGER_H

#include "../utils/OperationStatus.h"

#include <string>
#include <vector>
#include <unordered_map>
#include <mutex>
#include <memory>

// Forward declarations to avoid circular includes.
class RedisDatabase;
class IRedisValue;
class RedisListValue;

/**
 * @class RedisListManager
 * @brief Manages operations specifically for Redis list values.
 *
 * This class provides implementations for `LLEN`, `LRANGE`, `LPUSH`, `RPUSH`,
 * `LPOP`, `RPOP`, `LREM`, `LINDEX`, and `LSET` commands.
 * It operates on the `RedisDatabase`'s shared `store` and relies on `RedisDatabase`'s
 * `validateKey` helper. Calls to its public methods are assumed to be protected by a
 * mutex in `RedisDatabase`, ensuring thread safety of the underlying data store.
 */
class RedisListManager
{
public:
    /**
     * @brief Constructs a RedisListManager.
     * @param store_ref A reference to the main `unordered_map` storing key-value pairs.
     * @param db_ref A reference to the `RedisDatabase` singleton instance, used for helpers like `validateKey`.
     */
    RedisListManager(
        std::unordered_map<std::string, std::unique_ptr<IRedisValue>>& store_ref,
        RedisDatabase& db_ref
    );

    // Returns the length of the list stored at 'key'.
    long long llen(const std::string& key);

    // Retrieves a range of elements from the list stored at 'key'.
    std::vector<std::string> lrange(const std::string& key, long long start_raw_index, long long stop_raw_index);

    // Inserts 'value' at the head (left side) of the list stored at 'key'.
    void lpush(const std::string& key, const std::string& value);

    // Appends 'value' at the tail (right side) of the list stored at 'key'.
    void rpush(const std::string& key, const std::string& value);

    // Removes and returns the first element of the list stored at 'key'.
    bool lpop(const std::string& key, std::string& out_value);

    // Removes and returns the last element of the list stored at 'key'.
    bool rpop(const std::string& key, std::string& out_value);

    // Removes `count` of elements from a list.
    long long lrem(const std::string& key, long long count, const std::string& value);

    // Returns the element at the specified 'index' in the list.
    bool lindex(const std::string& key, long long index, std::string& value);

    // Sets the element at the specified 'index' in the list to 'value'.
    OperationStatus lset(const std::string& key, long long index, const std::string& value);

private:
    /**
     * @brief Reference to the main in-memory key-value store of RedisDatabase.
     * All operations performed by this manager directly manipulate this map.
     */
    std::unordered_map<std::string, std::unique_ptr<IRedisValue>>& store;

    /**
     * @brief Reference to the RedisDatabase singleton instance.
     * Used to access common database helpers, such as `validateKey`, for consistent
     * key validation and expiration handling.
     */
    RedisDatabase& db;

    // Normalizes list range indices (start and stop) based on list_size.
    // Handles negative indices and clamps them within valid bounds.
    std::pair<long long, long long> normalizeListRangeIndices(long long start, long long stop, long long list_size) const;
};

#endif