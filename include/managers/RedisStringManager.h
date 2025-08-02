/**
 * @file RedisStringManager.h
 * @brief Declares the RedisStringManager class, responsible for Redis string operations.
 *
 * This file defines the RedisStringManager, which handles operations specifically
 * related to Redis string data types, such as setting and getting string values.
 * It interacts with the main database store and utilizes RedisDatabase's helpers
 * for key validation.
 */

#ifndef REDIS_STRING_MANAGER_H
#define REDIS_STRING_MANAGER_H

#include <string>
#include <unordered_map>
#include <mutex>
#include <memory>

// Forward declarations to avoid circular includes.
class RedisDatabase; 
class IRedisValue;
class RedisStringValue;

/**
 * @class RedisStringManager
 * @brief Manages operations specifically for Redis string values.
 *
 * This class provides implementations for `SET` and `GET` commands.
 * It operates on the `RedisDatabase`'s shared `store` and relies on `RedisDatabase`'s
 * `validateKey` helper. Calls to its public methods are assumed to be protected by a
 * mutex in `RedisDatabase`, ensuring thread safety of the underlying data store.
 */
class RedisStringManager
{
public:
    /**
     * @brief Constructs a RedisStringManager.
     * @param store_ref A reference to the main `unordered_map` storing key-value pairs.
     * @param db_ref A reference to the `RedisDatabase` singleton instance, used for helpers like `validateKey`.
     */
    RedisStringManager(
        std::unordered_map<std::string, std::unique_ptr<IRedisValue>>& store_ref,
        RedisDatabase& db_ref
    );
    
    // Sets the string 'value' associated with 'key'.
    void set(const std::string& key, const std::string& value);

    // Retrieves the string value associated with 'key'.
    bool get(const std::string& key, std::string& value);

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
};

#endif