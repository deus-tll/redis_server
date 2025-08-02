/**
 * @file RedisDatabase.cpp
 * @brief Implements the RedisDatabase class, serving as the central data store and operation dispatcher.
 *
 * This file contains the implementation details for the RedisDatabase Singleton,
 * including its constructor/destructor, initialization, background key purging,
 * and delegation of Redis command implementations to specialized manager classes.
 */

#include "../include/RedisDatabase.h"
#include "../include/managers/RedisCommonKeyManager.h"
#include "../include/managers/RedisStringManager.h"
#include "../include/managers/RedisListManager.h"
#include "../include/managers/RedisHashManager.h"
#include "../include/managers/RedisRdbPersistenceManager.h"

#include <fstream>
#include <sstream>
#include <algorithm>
#include <iterator>
#include <memory>
#include <iostream>



//-------------------------------------------------------------
// Singleton and Thread Management
//-------------------------------------------------------------

RedisDatabase::RedisDatabase() : initialized_config(false), running(false)
{
    // Initialize unique_ptr members with newly created manager objects.
    // Managers are responsible for handling operations specific to different Redis data types.
    key_manager = std::make_unique<RedisCommonKeyManager>(store, *this);
    string_manager = std::make_unique<RedisStringManager>(store, *this);
    list_manager = std::make_unique<RedisListManager>(store, *this);
    hash_manager = std::make_unique<RedisHashManager>(store, *this);
    persistence_manager = std::make_unique<RedisRdbPersistenceManager>(store);
}

RedisDatabase::~RedisDatabase()
{
    running = false; // Signal the background purge thread to terminate its loop.

    // Notify the condition variable to wake up the purge thread immediately
    // so it can check the 'running' flag and exit its loop.
    purge_cv.notify_one();

    // Wait for the purge thread to complete its execution.
    if (purge_thread.joinable())
        purge_thread.join();
}

RedisDatabase& RedisDatabase::getInstance()
{
    static RedisDatabase instance;
    return instance;
}

void RedisDatabase::init(int purge_interval_seconds)
{
    // Atomically set `initialized_config` to true and check its previous value.
    // This ensures `init()` is called only once to prevent re-initialization issues.
    if (this->initialized_config.exchange(true))
    {
        std::cerr << "Warning: RedisDatabase::init() called more than once. Ignoring subsequent calls.\n";
        return;
    }

    this->purge_interval_seconds = purge_interval_seconds;
    this->running = true; // Set running flag to true before starting the background thread.

    // Start a dedicated background thread for proactive purging of expired keys.
    // The thread executes the `backgroundPurge` method of this instance.
    purge_thread = std::thread(&RedisDatabase::backgroundPurge, this);
}



//-------------------------------------------------------------
// Private Helper Methods
//-------------------------------------------------------------

bool RedisDatabase::validateKey(std::unordered_map<std::string, std::unique_ptr<IRedisValue>>::iterator& it)
{
    if (it == store.end())
        return false; // Key does not exist in the store.

    if (it->second->isExpired())
    {
        store.erase(it);
        return false; // Key was expired and removed.
    }

    return true; // Key is valid and not expired.
}

void RedisDatabase::backgroundPurge()
{
    while (running)
    {
        // Acquire a unique_lock for the purge_mutex to protect the condition variable and 'running' flag.
        std::unique_lock<std::mutex> purge_lock(purge_mutex);

        // Wait for a specified interval or until the 'running' flag becomes false (signaling shutdown).
        // The predicate `[this]{ return !running; }` protects against spurious wakeups.
        purge_cv.wait_for(
            purge_lock, 
            std::chrono::seconds(purge_interval_seconds), 
            [this]{ return !running; }
        );

        // If 'running' is false after waking up (due to shutdown signal), exit the loop.
        if (!running)
            break;

        // Release the purge_mutex before acquiring the db_mutex to avoid deadlock scenarios
        // (e.g., if another thread needs db_mutex while purge_mutex is held).
        purge_lock.unlock();

        // Acquire a lock on the main database mutex to safely modify the 'store'.
        std::lock_guard<std::mutex> db_lock(db_mutex);

        // Collect keys to be purged to avoid modifying the map while iterating directly.
        std::vector<std::string> keys_to_purge;
        for (const auto& pair : store)
        {
            if (pair.second->isExpired())
                keys_to_purge.push_back(pair.first);
        }

        for (const auto& key : keys_to_purge)
            store.erase(key);
    }
}



//-------------------------------------------------------------
// Common operations (Delegated to RedisCommonKeyManager)
// These methods encapsulate operations that apply to keys regardless of their value type.
// All operations are wrapped in `executeProtected` to ensure thread safety via `db_mutex`.
//-------------------------------------------------------------

void RedisDatabase::flushAll()
{
    return executeProtected([this]() {
        return key_manager->flushAll();
    });
}

std::vector<std::string> RedisDatabase::keys() 
{
    return executeProtected([this]() {
        return key_manager->keys();
    });
}

std::string RedisDatabase::type(const std::string &key) 
{
    return executeProtected([this, &key]() {
        return key_manager->type(key);
    });
}

bool RedisDatabase::del(const std::string &key) 
{
    return executeProtected([this, &key]() {
        return key_manager->del(key);
    });
}

bool RedisDatabase::expire(const std::string &key, int seconds) 
{
    return executeProtected([this, &key, seconds]() {
        return key_manager->expire(key, seconds);
    });
}

bool RedisDatabase::rename(const std::string &oldKey, const std::string &newKey) 
{
    return executeProtected([this, &oldKey, &newKey]() {
        return key_manager->rename(oldKey, newKey);
    });
}



//-------------------------------------------------------------
// String operations (Delegated to RedisStringManager)
// These methods handle operations specific to Redis string values.
//-------------------------------------------------------------

void RedisDatabase::set(const std::string &key, const std::string &value) 
{
    executeProtected([this, &key, &value]() {
        string_manager->set(key, value);
    });
}

bool RedisDatabase::get(const std::string &key, std::string &value) 
{
    return executeProtected([this, &key, &value]() {
        return string_manager->get(key, value);
    });
}



//-------------------------------------------------------------
// List operations (Delegated to RedisListManager)
// These methods handle operations specific to Redis list values.
//-------------------------------------------------------------

long long RedisDatabase::llen(const std::string& key)
{
    return executeProtected([this, &key]() {
        return list_manager->llen(key);
    });
}

std::vector<std::string> RedisDatabase::lrange(const std::string& key, long long start_raw_index, long long stop_raw_index)
{
    return executeProtected([this, &key, start_raw_index, stop_raw_index]() {
        return list_manager->lrange(key, start_raw_index, stop_raw_index);
    });
}

void RedisDatabase::lpush(const std::string &key, const std::string &value)
{
    executeProtected([this, &key, &value]() {
        list_manager->lpush(key, value);
    });
}

void RedisDatabase::rpush(const std::string &key, const std::string &value)
{
    executeProtected([this, &key, &value]() {
        list_manager->rpush(key, value);
    });
}

bool RedisDatabase::lpop(const std::string &key, std::string &out_value)
{
    return executeProtected([this, &key, &out_value]() {
        return list_manager->lpop(key, out_value);
    });
}

bool RedisDatabase::rpop(const std::string &key, std::string &out_value)
{
    return executeProtected([this, &key, &out_value]() {
        return list_manager->rpop(key, out_value);
    });
}

long long RedisDatabase::lrem(const std::string &key, long long count, const std::string &value)
{
    return executeProtected([this, &key, count, &value]() {
        return list_manager->lrem(key, count, value);
    });
}

bool RedisDatabase::lindex(const std::string &key, long long index, std::string &out_value)
{
    return executeProtected([this, &key, index, &out_value]() {
        return list_manager->lindex(key, index, out_value);
    });
}

OperationStatus RedisDatabase::lset(const std::string &key, long long index, const std::string &value)
{
    return executeProtected([this, &key, index, &value]() {
        return list_manager->lset(key, index, value);
    });
}



//-------------------------------------------------------------
// Hash operations (Delegated to RedisHashManager)
// These methods handle operations specific to Redis hash values.
//-------------------------------------------------------------

bool RedisDatabase::hset(const std::string &key, const std::string &field, const std::string &value)
{
    return executeProtected([this, &key, &field, &value]() {
        return hash_manager->hset(key, field, value);
    });
}

bool RedisDatabase::hget(const std::string &key, const std::string &field, std::string& out_value)
{
    return executeProtected([this, &key, &field, &out_value]() {
        return hash_manager->hget(key, field, out_value);
    });
}

bool RedisDatabase::hexists(const std::string &key, const std::string &field)
{
    return executeProtected([this, &key, &field]() {
        return hash_manager->hexists(key, field);
    });
}

bool RedisDatabase::hdel(const std::string &key, const std::string &field)
{
    return executeProtected([this, &key, &field]() {
        return hash_manager->hdel(key, field);
    });
}

std::unordered_map<std::string, std::string> RedisDatabase::hgetall(const std::string &key)
{
    return executeProtected([this, &key]() {
        return hash_manager->hgetall(key);
    });
}

std::vector<std::string> RedisDatabase::hkeys(const std::string &key)
{
    return executeProtected([this, &key]() {
        return hash_manager->hkeys(key);
    });
}

std::vector<std::string> RedisDatabase::hvals(const std::string &key)
{
    return executeProtected([this, &key]() {
        return hash_manager->hvals(key);
    });
}

long long RedisDatabase::hlen(const std::string &key)
{
    return executeProtected([this, &key]() {
        return hash_manager->hlen(key);
    });
}

void RedisDatabase::hmset(const std::string &key, const std::vector<std::pair<std::string, std::string>>& fieldValues)
{
    executeProtected([this, &key, &fieldValues]() {
        hash_manager->hmset(key, fieldValues);
    });
}



//-------------------------------------------------------------
// Persistence operations (Delegated to RedisRdbPersistenceManager)
// These methods handle loading and dumping the database to/from an RDB file.
//-------------------------------------------------------------

bool RedisDatabase::dump(const std::string& filename)
{
    return executeProtected([this, &filename]() {
        return persistence_manager->dump(filename);
    });
}

bool RedisDatabase::load(const std::string& filename)
{
    return executeProtected([this, &filename]() {
        return persistence_manager->load(filename);
    });
}