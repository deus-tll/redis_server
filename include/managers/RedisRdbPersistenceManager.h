/**
 * @file RedisRdbPersistenceManager.h
 * @brief Declares the RedisRdbPersistenceManager class for RDB persistence operations.
 *
 * This file defines the RedisRdbPersistenceManager, which is responsible for
 * dumping the current in-memory database state to a file and loading it back,
 * using Google Protobuf for serialization.
 */

#ifndef REDIS_RDB_PERSISTENCE_MANAGER_H
#define REDIS_RDB_PERSISTENCE_MANAGER_H

#include "../interfaces/IRedisValue.h"

#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <fstream>
#include <chrono>
#include <iostream>

/**
 * @class RedisRdbPersistenceManager
 * @brief Manages RDB (Redis Database) persistence, including dumping to and loading from files.
 *
 * This class provides functionality to serialize the current in-memory database
 * (key-value store) to a binary file and deserialize it back. It leverages
 * Google Protobuf for efficient and structured data storage.
 */
class RedisRdbPersistenceManager
{
public:
    /**
     * @brief Constructs a RedisRdbPersistenceManager.
     * @param store_ref A reference to the main `unordered_map` that holds the key-value store of RedisDatabase.
     * This manager operates directly on this store.
     */
    explicit RedisRdbPersistenceManager(
        std::unordered_map<std::string, std::unique_ptr<IRedisValue>>& store_ref
    );

    // Dumps the current database state to a specified file.
    bool dump(const std::string& filename);
    // Loads the database state from a specified file.
    bool load(const std::string& filename);

private:
    /**
     * @brief Reference to the main in-memory key-value store.
     * This manager directly accesses and modifies this map for persistence operations.
     */
    std::unordered_map<std::string, std::unique_ptr<IRedisValue>>& store;
};

#endif