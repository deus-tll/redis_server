/**
 * @file RedisCommonKeyManager.cpp
 * @brief Implements the RedisCommonKeyManager class, handling generic key-level operations.
 *
 * This file provides the implementation for common Redis key operations such as
 * `FLUSHALL`, `KEYS`, `TYPE`, `DEL`, `EXPIRE`, and `RENAME`. These operations
 * work across different Redis value types and interact with the main database
 * store and its key validation helpers.
 */

#include "../../include/managers/RedisCommonKeyManager.h"
#include "../../include/RedisDatabase.h"
#include "../../include/values/RedisValue.h"

RedisCommonKeyManager::RedisCommonKeyManager(
    std::unordered_map<std::string, std::unique_ptr<IRedisValue>>& store_ref,
    RedisDatabase& db_ref
) : store(store_ref), db(db_ref) {}

//-------------------------------------------------------------
// Common Key Operations
// NOTE: Thread safety (locking) for the 'store' is handled externally by the RedisDatabase facade's `executeProtected` method.
// These manager methods assume they are called within a locked context.
//-------------------------------------------------------------

void RedisCommonKeyManager::flushAll()
{
    store.clear();
}

std::vector<std::string> RedisCommonKeyManager::keys()
{
    std::vector<std::string> result;
    result.reserve(store.size()); // Pre-allocate memory to optimize insertions.

    for (const auto& pair : store)
    {
        if (!pair.second->isExpired())
            result.push_back(pair.first);
    }

    return result;
}

std::string RedisCommonKeyManager::type(const std::string &key)
{
    auto it = store.find(key);

    if (!db.validateKey(it))
        return RedisValueTypeStrings::NONE_TYPE_STRING;

    if (dynamic_cast<RedisStringValue*>(it->second.get())) return it->second->getType();
    if (dynamic_cast<RedisListValue*>(it->second.get())) return it->second->getType();
    if (dynamic_cast<RedisHashValue*>(it->second.get())) return it->second->getType();

    return RedisValueTypeStrings::NONE_TYPE_STRING;
}

bool RedisCommonKeyManager::del(const std::string &key)
{
    return store.erase(key) > 0;
}

bool RedisCommonKeyManager::expire(const std::string &key, int seconds) 
{
    auto it = store.find(key);

    if (it == store.end())
        return false;

    if (seconds <= 0)
        store.erase(key);
    else
        it->second->setExpiry(seconds);

    return true;
}

// Renames a key to a new key.
// If the `oldKey` is expired, it behaves as if it doesn't exist.
// If `newKey` already exists, it is overwritten, regardless of its type or expiry.
bool RedisCommonKeyManager::rename(const std::string &oldKey, const std::string &newKey)
{
    auto it_old = store.find(oldKey);

    if (!db.validateKey(it_old))
        return false;

    if (oldKey == newKey)
        return true;

    // Use std::move to transfer ownership of the unique_ptr from oldKey's value.
    // This avoids unnecessary copying of the underlying RedisValue object.
    std::unique_ptr<IRedisValue> value_to_move = std::move(it_old->second);

    store.erase(oldKey);
    store.erase(newKey);

    // Insert the value under the new key, transferring ownership.
    store[newKey] = std::move(value_to_move);

    return true;
}