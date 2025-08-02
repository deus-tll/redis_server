/**
 * @file RedisHashManager.h
 * @brief Declares the RedisHashManager class, responsible for Redis hash operations.
 *
 * This file defines the RedisHashManager, which handles operations specifically
 * related to Redis hash data types, such as setting/getting fields, checking
 * existence, deleting fields, and retrieving hash contents. It interacts with
 * the main database store and utilizes RedisDatabase's helpers for key validation.
 */

#ifndef REDIS_HASH_MANAGER_H
#define REDIS_HASH_MANAGER_H

#include <string>
#include <vector>
#include <unordered_map>
#include <mutex>
#include <memory>

// Forward declarations to avoid circular includes.
class RedisDatabase;
class IRedisValue;
class RedisHashValue;

/**
 * @class RedisHashManager
 * @brief Manages operations specifically for Redis hash values.
 *
 * This class provides implementations for `HSET`, `HGET`, `HEXISTS`, `HDEL`,
 * `HGETALL`, `HKEYS`, `HVALS`, `HLEN`, and `HMSET` commands.
 * It operates on the `RedisDatabase`'s shared `store` and relies on `RedisDatabase`'s
 * `validateKey` helper. Calls to its public methods are assumed to be protected by a
 * mutex in `RedisDatabase`, ensuring thread safety of the underlying data store.
 */
class RedisHashManager
{
public:
    /**
     * @brief Constructs a RedisHashManager.
     * @param store_ref A reference to the main `unordered_map` storing key-value pairs.
     * @param db_ref A reference to the `RedisDatabase` singleton instance, used for helpers like `validateKey`.
     */
    RedisHashManager(std::unordered_map<std::string, std::unique_ptr<IRedisValue>>& store_ref,
                     RedisDatabase& db_ref);

    // Sets the string value of a hash field.
    bool hset(const std::string& key, const std::string& field, const std::string& value);

    // Retrieves the value associated with a field in a hash.
    bool hget(const std::string &key, const std::string &field, std::string& out_value);

    // Checks if a field exists within a hash.
    bool hexists(const std::string& key, const std::string& field);

    // Deletes a field from a hash.
    bool hdel(const std::string& key, const std::string& field);

    // Retrieves all fields and values of a hash.
    std::unordered_map<std::string, std::string> hgetall(const std::string& key);

    // Retrieves all field names (keys) of a hash.
    std::vector<std::string> hkeys(const std::string& key);

    // Retrieves all values of a hash.
    std::vector<std::string> hvals(const std::string& key);

    // Returns the number of fields in a hash.
    long long hlen(const std::string& key);

    // Sets multiple fields and values in a hash.
    void hmset(const std::string& key, const std::vector<std::pair<std::string, std::string>>& fieldValues);

private:
    /**
     * @brief Reference to the main in-memory key-value store of RedisDatabase.
     * All operations performed by this manager directly manipulate this map.
     */
    std::unordered_map<std::string, std::unique_ptr<IRedisValue>>& store;

    /**
     * @brief Reference to the RedisDatabase singleton instance.
     * Used to access common database helpers, suchs as `validateKey`, for consistent
     * key validation and expiration handling.
     */
    RedisDatabase& db;
};

#endif