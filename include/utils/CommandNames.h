/**
 * @file CommandNames.h
 * @brief Defines compile-time constant string views for all supported Redis command names.
 *
 * This file centralizes the declaration of `std::string_view` constants for
 * Redis command names, ensuring consistency and preventing "magic strings"
 * throughout the codebase. It improves readability and maintainability.
 */

#ifndef COMMAND_NAMES_H
#define COMMAND_NAMES_H

#include <string_view>

/**
 * @namespace RedisCommandNames
 * @brief A namespace containing `static constexpr std::string_view` constants for Redis command names.
 *
 * This namespace provides a centralized and type-safe way to refer to Redis command
 * names throughout the application, minimizing typos and enhancing code clarity.
 */
namespace RedisCommandNames
{
    // --- Common commands ---
    static constexpr std::string_view FLUSHALL = "FLUSHALL"; ///< @brief Command to remove all keys from the database.
    static constexpr std::string_view PING = "PING";         ///< @brief Command to test connection.
    static constexpr std::string_view ECHO = "ECHO";         ///< @brief Command to echo a given string.
    static constexpr std::string_view KEYS = "KEYS";         ///< @brief Command to find all keys matching a pattern.
    static constexpr std::string_view TYPE = "TYPE";         ///< @brief Command to determine the type of value stored at a key.
    static constexpr std::string_view DEL = "DEL";           ///< @brief Command to delete a key.
    static constexpr std::string_view UNLINK = "UNLINK";     ///< @brief Alias command for DEL (asynchronous delete not implemented right now).
    static constexpr std::string_view EXPIRE = "EXPIRE";     ///< @brief Command to set a key's time to live in seconds.
    static constexpr std::string_view RENAME = "RENAME";     ///< @brief Command to rename a key.

    // --- String commands ---
    static constexpr std::string_view SET = "SET";           ///< @brief Command to set the string value of a key.
    static constexpr std::string_view GET = "GET";           ///< @brief Command to get the string value of a key.

    // --- List commands ---
    static constexpr std::string_view LLEN = "LLEN";         ///< @brief Command to get the length of a list.
    static constexpr std::string_view LRANGE = "LRANGE";     ///< @brief Command to get a range of elements from a list.
    static constexpr std::string_view LPUSH = "LPUSH";       ///< @brief Command to prepend one or multiple values to a list.
    static constexpr std::string_view RPUSH = "RPUSH";       ///< @brief Command to append one or multiple values to a list.
    static constexpr std::string_view LPOP = "LPOP";         ///< @brief Command to remove and get the first element in a list.
    static constexpr std::string_view RPOP = "RPOP";         ///< @brief Command to remove and get the last element in a list.
    static constexpr std::string_view LREM = "LREM";         ///< @brief Command to remove elements from a list.
    static constexpr std::string_view LINDEX = "LINDEX";     ///< @brief Command to get an element from a list by its index.
    static constexpr std::string_view LSET = "LSET";         ///< @brief Command to set the value of an element in a list by its index.

    // --- Hash commands ---
    static constexpr std::string_view HSET = "HSET";         ///< @brief Command to set the string value of a hash field.
    static constexpr std::string_view HGET = "HGET";         ///< @brief Command to get the value of a hash field.
    static constexpr std::string_view HEXISTS = "HEXISTS";   ///< @brief Command to determine if a hash field exists.
    static constexpr std::string_view HDEL = "HDEL";         ///< @brief Command to delete one or more hash fields.
    static constexpr std::string_view HGETALL = "HGETALL";   ///< @brief Command to get all the fields and values in a hash.
    static constexpr std::string_view HKEYS = "HKEYS";       ///< @brief Command to get all the fields in a hash.
    static constexpr std::string_view HVALS = "HVALS";       ///< @brief Command to get all the values in a hash.
    static constexpr std::string_view HLEN = "HLEN";         ///< @brief Command to get the number of fields in a hash.
    static constexpr std::string_view HMSET = "HMSET";       ///< @brief Command to set multiple hash fields to multiple values.
}

#endif