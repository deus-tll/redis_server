/**
 * @file RedisStringManager.cpp
 * @brief Implements the RedisStringManager class, handling Redis string operations.
 *
 * This file contains the implementation details for setting and getting Redis
 * string values, including type checking and interaction with the central
 * database store.
 */

#include "../../include/managers/RedisStringManager.h"
#include "../../include/RedisDatabase.h"
#include "../../include/values/RedisValue.h"
#include "../../include/exceptions/RedisWrongTypeException.h"

RedisStringManager::RedisStringManager(
    std::unordered_map<std::string, std::unique_ptr<IRedisValue>>& store_ref,
    RedisDatabase& db_ref
) : store(store_ref), db(db_ref) {}

//-------------------------------------------------------------
// String Operations
// NOTE: Thread safety (locking) for the 'store' is handled externally by the RedisDatabase facade's `executeProtected` method.
// These manager methods assume they are called within a locked context.
//-------------------------------------------------------------

// Sets the string 'value' associated with 'key'.
// If 'key' already exists, its value is overwritten (regardless of type) and any previous TTL is cleared.
void RedisStringManager::set(const std::string &key, const std::string &value) 
{
    store[key] = std::make_unique<RedisStringValue>(value);
}

// Retrieves the string value associated with 'key'.
// Returns true if the key exists, is not expired, and holds a string value.
// Returns false otherwise.
bool RedisStringManager::get(const std::string &key, std::string &value) 
{
    auto it = store.find(key);

    if (!db.validateKey(it))
        return false;

    if (auto* string_val = dynamic_cast<RedisStringValue*>(it->second.get()))
    {
        value = string_val->value;
        return true;
    }

    throw RedisWrongTypeException();
}