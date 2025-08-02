/**
 * @file RedisCommonKeyManager.h
 * @brief Declares the RedisCommonKeyManager class, responsible for common key-level operations.
 *
 * This file defines the RedisCommonKeyManager, which implements operations that
 * apply to any key in the Redis database, regardless of its associated
 * value's data type. It interacts directly with the shared data store and leverages
 * RedisDatabase's helper methods for key validation and expiration.
 */

#ifndef REDIS_GENERIC_KEY_MANAGER_H
#define REDIS_GENERIC_KEY_MANAGER_H

#include <string>
#include <vector>
#include <unordered_map>
#include <mutex>
#include <memory>

// Forward declarations to avoid circular includes.
class RedisDatabase;
class IRedisValue;

/**
 * @class RedisCommonKeyManager
 * @brief Manages common key-level operations in the Redis database.
 *
 * This class handles operations like `FLUSHALL`, `KEYS`, `TYPE`, `DEL`, `EXPIRE`,
 * and `RENAME`. It operates on the `RedisDatabase`'s shared `store` and uses
 * `RedisDatabase`'s `validateKey` helper. It assumes that calls to its
 * public methods are already protected by a mutex in `RedisDatabase`.
 */
class RedisCommonKeyManager
{
public:
    /**
     * @brief Constructs a RedisCommonKeyManager.
     * @param store_ref A reference to the main `unordered_map` storing key-value pairs.
     * @param db_ref A reference to the `RedisDatabase` singleton instance, used for helpers like `validateKey`.
     */
    RedisCommonKeyManager(
        std::unordered_map<std::string, std::unique_ptr<IRedisValue>>& store_ref,
        RedisDatabase& db_ref
    );

    // Public methods for common key operations.
    // Detailed documentation for these operations is provided in RedisDatabase.h.
    // These methods assume they are called within a locked context by RedisDatabase.

    // Clears all key-value pairs from the database's internal store.
    void flushAll();

    // Retrieves all non-expired keys from the database.
    std::vector<std::string> keys();

    // Determines the type of value associated with a given key.
    std::string type(const std::string& key);

    // Deletes a key and its associated value from the database.
    bool del(const std::string& key);

    // Sets an expiration time for a key.
    bool expire(const std::string& key, int seconds);

    // Renames an existing key to a new key name.
    bool rename(const std::string& oldKey, const std::string& newKey);

private:
    /**
     * @brief A reference to the main in-memory key-value store of RedisDatabase.
     * This manager operates directly on this map.
     */
    std::unordered_map<std::string, std::unique_ptr<IRedisValue>>& store;

    /**
     * @brief A reference to the RedisDatabase singleton instance.
     * Used to access common database helpers, such as `validateKey`, for consistent
     * key validation and expiration handling.
     */
    RedisDatabase& db;
};

#endif