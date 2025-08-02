/**
 * @file RedisDatabase.h
 * @brief Defines the RedisDatabase class, serving as the central data store and operation dispatcher.
 *
 * This file declares the RedisDatabase class, implemented as a Singleton.
 * It manages the in-memory key-value store, handles thread-safe access,
 * performs background expiration (purging) of keys, and delegates specific
 * data type operations (strings, lists, hashes) to dedicated manager classes.
 * It also orchestrates persistence operations (RDB dump/load).
 */

#ifndef REDIS_DATABSE_H
#define REDIS_DATABSE_H

#include "values/RedisValue.h"
#include "utils/OperationStatus.h"

#include <string>
#include <vector>
#include <unordered_map>
#include <mutex>
#include <chrono>
#include <thread>
#include <atomic>
#include <memory>
#include <condition_variable>

// Forward declarations of manager classes to avoid circular dependencies and reduce compile times.
// These managers handle specific data type operations and persistence.
class RedisCommonKeyManager;
class RedisStringManager;
class RedisListManager;
class RedisHashManager;
class RedisRdbPersistenceManager;

/**
 * @class RedisDatabase
 * @brief Manages the in-memory Redis-compatible key-value store as a Singleton.
 *
 * This class provides thread-safe access to the database, handles key expiration,
 * and delegates specific data type operations to dedicated manager classes.
 * It also manages background persistence and cleanup tasks.
 */
class RedisDatabase
{
public:
    /**
     * @brief Gets the single instance of the RedisDatabase class (Singleton pattern).
     * @return A reference to the RedisDatabase instance.
     */
    static RedisDatabase &getInstance();

    /**
     * @brief Initializes the RedisDatabase instance with configuration parameters.
     *
     * This method must be called exactly once after the RedisDatabase singleton
     * has been retrieved. It configures the purge interval and starts the
     * background key expiration thread.
     *
     * @param purge_interval_seconds The interval in seconds at which expired keys
     * should be checked and removed from the database.
     */
    void init(int purge_interval_seconds);



    // Common key operations (delegated to RedisCommonKeyManager)

    /**
     * @brief Deletes all keys from the current database.
     */
    void flushAll();

    /**
     * @brief Returns all keys matching a pattern. (Currently returns all keys due to no pattern support).
     * @return A vector of strings containing all keys in the database.
     */
    std::vector<std::string> keys();

    /**
     * @brief Returns the type of value stored at the specified key.
     * @param key The key to check.
     * @return A string representing the type of the value (e.g., "string", "list", "hash", "none").
     */
    std::string type(const std::string &key);

    /**
     * @brief Deletes a specified key from the database.
     * @param key The key to delete.
     * @return True if the key was deleted, false if the key did not exist.
     */
    bool del(const std::string &key);

    /**
     * @brief Sets a timeout on key. After the timeout has expired, the key will automatically be deleted.
     * @param key The key to set the expiration on.
     * @param seconds The expiration time in seconds.
     * @return True if the timeout was set, false if the key does not exist or an error occurred.
     */
    bool expire(const std::string &key, int seconds);

    /**
     * @brief Renames key to newkey.
     * @param oldKey The current name of the key.
     * @param newKey The new name for the key.
     * @return True if the key was renamed, false if oldKey does not exist or newKey already exists.
     */
    bool rename(const std::string &oldKey, const std::string &newKey);



    // String operations (delegated to RedisStringManager)

    /**
     * @brief Sets the string value of a key.
     * @param key The key to set.
     * @param value The string value to store.
     */
    void set(const std::string &key, const std::string &value);

    /**
     * @brief Gets the string value of a key.
     * @param key The key to retrieve.
     * @param value Output parameter to store the retrieved string value.
     * @return True if the key exists and holds a string, false otherwise.
     */
    bool get(const std::string &key, std::string &value);
    


    // List operations (delegated to RedisListManager)

    /**
     * @brief Returns the length of the list stored at key.
     * @param key The key of the list.
     * @return The length of the list, or 0 if the key does not exist or is not a list.
     */
    long long llen(const std::string &key);

    /**
     * @brief Returns the specified elements of the list stored at key.
     * @param key The key of the list.
     * @param start_raw_index The start index (can be negative).
     * @param stop_raw_index The stop index (can be negative).
     * @return A vector of strings representing the elements in the specified range.
     * Returns an empty vector if the key does not exist or is not a list.
     */
    std::vector<std::string> lrange(const std::string &key, long long start_raw_index, long long stop_raw_index);

    /**
     * @brief Inserts all the specified values at the head of the list stored at key.
     * @param key The key of the list.
     * @param value The value to push.
     */
    void lpush(const std::string &key, const std::string &value);

    /**
     * @brief Inserts all the specified values at the tail of the list stored at key.
     * @param key The key of the list.
     * @param value The value to push.
     */
    void rpush(const std::string &key, const std::string &value);

    /**
     * @brief Removes and returns the first element of the list stored at key.
     * @param key The key of the list.
     * @param out_value Output parameter to store the popped value.
     * @return True if an element was popped, false if the list is empty or key does not exist/is not a list.
     */
    bool lpop(const std::string &key, std::string &out_value);

    /**
     * @brief Removes and returns the last element of the list stored at key.
     * @param key The key of the list.
     * @param out_value Output parameter to store the popped value.
     * @return True if an element was popped, false if the list is empty or key does not exist/is not a list.
     */
    bool rpop(const std::string &key, std::string &out_value);

    /**
     * @brief Removes the first `count` occurrences of elements equal to `value` from the list.
     * @param key The key of the list.
     * @param count The number of occurrences to remove (positive: from head, negative: from tail, 0: all).
     * @param value The value to remove.
     * @return The number of elements removed from the list. 0 if key does not exist or is not a list.
     */
    long long lrem(const std::string &key, long long count, const std::string &value);

    /**
     * @brief Returns the element at index `index` in the list stored at key.
     * @param key The key of the list.
     * @param index The index of the element to retrieve (can be negative).
     * @param out_value Output parameter to store the retrieved value.
     * @return True if an element at the specified index exists, false otherwise.
     */
    bool lindex(const std::string &key, long long index, std::string &out_value);

    /**
     * @brief Sets the list element at `index` to `value`.
     * @param key The key of the list.
     * @param index The index to set (can be negative).
     * @param value The value to set at the index.
     * @return `OperationStatus::OK` on success, `OperationStatus::KEY_NOT_FOUND` if the key doesn't exist or is not a list,
     * `OperationStatus::INDEX_OUT_OF_RANGE` if the index is out of bounds.
     */
    OperationStatus lset(const std::string &key, long long index, const std::string &value);

    

    // Hash operations (delegated to RedisHashManager)

    /**
     * @brief Sets the string value of a hash field.
     * @param key The key of the hash.
     * @param field The field within the hash.
     * @param value The value to set for the field.
     * @return True if the field was new and set, false if the field already existed and its value was updated.
     */
    bool hset(const std::string &key, const std::string &field, const std::string &value);

    /**
     * @brief Gets the value associated with the field in the hash stored at key.
     * @param key The key of the hash.
     * @param field The field within the hash to retrieve.
     * @param out_value Output parameter to store the retrieved value.
     * @return True if the field exists in the hash, false otherwise.
     */
    bool hget(const std::string &key, const std::string &field, std::string& out_value);

    /**
     * @brief Determines if a hash field exists.
     * @param key The key of the hash.
     * @param field The field within the hash to check.
     * @return True if the field exists in the hash, false otherwise.
     */
    bool hexists(const std::string &key, const std::string &field);

    /**
     * @brief Deletes one or more hash fields.
     * @param key The key of the hash.
     * @param field The field within the hash to delete.
     * @return True if the field was deleted, false if the field did not exist.
     */
    bool hdel(const std::string &key, const std::string &field);

    /**
     * @brief Returns all fields and values of the hash stored at key.
     * @param key The key of the hash.
     * @return An unordered map containing all field-value pairs.
     * Returns an empty map if the key does not exist or is not a hash.
     */
    std::unordered_map<std::string, std::string> hgetall(const std::string &key);

    /**
     * @brief Returns all field names in the hash stored at key.
     * @param key The key of the hash.
     * @return A vector of strings containing all field names.
     * Returns an empty vector if the key does not exist or is not a hash.
     */
    std::vector<std::string> hkeys(const std::string &key);

    /**
     * @brief Returns all values in the hash stored at key.
     * @param key The key of the hash.
     * @return A vector of strings containing all values.
     * Returns an empty vector if the key does not exist or is not a hash.
     */
    std::vector<std::string> hvals(const std::string &key);

    /**
     * @brief Returns the number of fields contained in the hash at key.
     * @param key The key of the hash.
     * @return The number of fields in the hash, or 0 if the key does not exist or is not a hash.
     */
    long long hlen(const std::string &key);

    /**
     * @brief Sets multiple hash fields to multiple values.
     * @param key The key of the hash.
     * @param fieldValues A vector of pairs, where each pair is a (field, value).
     */
    void hmset(const std::string &key, const std::vector<std::pair<std::string, std::string>> &fieldValues);

    

    // Persistence operations (delegated to RedisRdbPersistenceManager)
    
    /**
     * @brief Dumps the current state of the database to an RDB file.
     * @param filename The path to the RDB file.
     * @return True on successful dump, false otherwise.
     */
    bool dump(const std::string &filename);

    /**
     * @brief Loads the database state from an RDB file.
     * @param filename The path to the RDB file.
     * @return True on successful load, false otherwise.
     */
    bool load(const std::string &filename);



    // Public helper methods

    /**
     * @brief Validates if a key exists in the store and is not expired.
     * If the key is expired, it is removed from the store.
     *
     * @param it An iterator to the key-value pair in the internal `store`.
     * @return True if the key is valid (exists and not expired), false otherwise.
     */
    bool validateKey(std::unordered_map<std::string, std::unique_ptr<IRedisValue>>::iterator &it);

private:
    /**
     * @brief Private constructor to enforce the Singleton pattern.
     * Initializes manager objects and flags.
     */
    RedisDatabase();

    /**
     * @brief Private destructor for RedisDatabase, called automatically at program exit for a Meyers Singleton.
     * Ensures the background purge thread is gracefully stopped and joined.
     */
    ~RedisDatabase();

    // Delete copy constructor, copy assignment operator, move constructor, and move assignment operator
    // to enforce Singleton property and prevent unintended copying/moving.
    RedisDatabase(const RedisDatabase&) = delete;
    RedisDatabase &operator=(const RedisDatabase &) = delete;
    RedisDatabase(RedisDatabase&&) = delete;
    RedisDatabase& operator=(RedisDatabase&&) = delete;

    uint16_t purge_interval_seconds;      ///< @brief Interval in seconds for background key purging.
    std::atomic<bool> initialized_config; ///< @brief Atomic flag ensuring `init()` is called only once.

    std::unordered_map<std::string, std::unique_ptr<IRedisValue>> store; ///< @brief The main in-memory key-value store.
    std::mutex db_mutex;                                                 ///< @brief Mutex to protect `store` from concurrent access.
    std::thread purge_thread;                                            ///< @brief Background thread for purging expired keys.
    std::atomic<bool> running;                                           ///< @brief Atomic flag controlling the purge thread's loop.

    // Unique pointers to manager classes, which handle specific data type operations.
    // They abstract the database's core logic into manageable components.
    std::unique_ptr<RedisCommonKeyManager> key_manager;
    std::unique_ptr<RedisStringManager> string_manager;
    std::unique_ptr<RedisListManager> list_manager;
    std::unique_ptr<RedisHashManager> hash_manager;
    std::unique_ptr<RedisRdbPersistenceManager> persistence_manager;

    std::mutex purge_mutex;           ///< @brief Mutex for synchronizing access related to the purge thread's state.
    std::condition_variable purge_cv; ///< @brief Condition variable to signal the purge thread to wake up or stop.

    /**
     * @brief Background task for periodically purging expired keys from the database.
     * Runs in a separate thread and wakes up at `purge_interval_seconds` to check for and remove expired keys.
     */
    void backgroundPurge();

    /**
     * @brief A generic helper to execute a function with the database mutex locked.
     * Ensures thread-safe access to the `store` by acquiring `db_mutex` before execution
     * and releasing it afterwards. Handles both void and non-void return types.
     *
     * @tparam Func The type of the function (lambda) to execute.
     * @param f The function (lambda) to be executed under mutex protection.
     * @return The result of the function `f`, or void if `f` returns void.
     */
    template <typename Func>
    auto executeProtected(Func f);
};

template <typename Func>
auto RedisDatabase::executeProtected(Func f)
{
    // std::lock_guard ensures the mutex is acquired and automatically released when it goes out of scope.
    std::lock_guard<std::mutex> lock(db_mutex);

    // Use if constexpr for compile-time branching based on the return type of the callable 'f'.
    if constexpr (std::is_void_v<decltype(f())>)
        f(); // If 'f' returns void, just call it.
    else
        return f(); // Otherwise, call 'f' and return its result.
}

#endif