/**
 * @file RedisValue.h
 * @brief Defines concrete Redis value types inheriting from IRedisValue.
 *
 * This file provides concrete implementations for different Redis data types:
 * String, List, and Hash. Each class encapsulates its specific data structure
 * and implements the `getType()` method from the `IRedisValue` interface.
 * It also defines string literals for Redis value type names.
 */

#ifndef REDIS_VALUE_H
#define REDIS_VALUE_H

#include "../interfaces/IRedisValue.h"

/**
 * @namespace RedisValueTypeStrings
 * @brief Provides constant string literals for various Redis value types.
 *
 * This namespace centralizes string representations of Redis data types
 * to ensure consistency across the application, particularly when identifying
 * types (e.g., for the `TYPE` command).
 */
namespace RedisValueTypeStrings {
    inline const std::string NONE_TYPE_STRING = "none";
    inline const std::string STRING_TYPE_STRING = "string";
    inline const std::string LIST_TYPE_STRING = "list";
    inline const std::string HASH_TYPE_STRING = "hash";
}

/**
 * @class RedisStringValue
 * @brief Represents a Redis string value.
 *
 * Inherits from `IRedisValue` and stores a single `StringValue` (std::string).
 */
class RedisStringValue : public IRedisValue
{
public:
    StringValue value; ///< @brief The actual string data.

    /**
     * @brief Constructs a RedisStringValue with the given string.
     * @param val The string value to store.
     */
    RedisStringValue(const StringValue& val) : value(val) {}

    /**
     * @brief Returns the string representation of this value's type.
     * @return "string".
     */
    std::string getType() const override { return RedisValueTypeStrings::STRING_TYPE_STRING; }
};

/**
 * @class RedisListValue
 * @brief Represents a Redis list value.
 *
 * Inherits from `IRedisValue` and stores a `ListValue` (std::vector<std::string>).
 */
class RedisListValue : public IRedisValue
{
public:
    ListValue value; ///< @brief The actual list data (vector of strings).

    /**
     * @brief Constructs a RedisListValue with the given list of strings.
     * @param val The vector of strings to store as the list.
     */
    RedisListValue(const ListValue &val) : value(val) {}

    /**
     * @brief Returns the string representation of this value's type.
     * @return "list".
     */
    std::string getType() const override { return RedisValueTypeStrings::LIST_TYPE_STRING; }
};

/**
 * @class RedisHashValue
 * @brief Represents a Redis hash value.
 *
 * Inherits from `IRedisValue` and stores a `HashValue` (std::unordered_map<std::string, std::string>).
 */
class RedisHashValue : public IRedisValue
{
public:
    HashValue value; ///< @brief The actual hash data (unordered map of string to string).

    /**
     * @brief Default constructor for an empty RedisHashValue.
     */
    RedisHashValue() = default; 

    /**
     * @brief Constructs a RedisHashValue with the given map of field-value pairs.
     * @param val The unordered map of strings to strings to store as the hash.
     */
    RedisHashValue(const HashValue &val) : value(val) {}

    /**
     * @brief Returns the string representation of this value's type.
     * @return "hash".
     */
    std::string getType() const override { return RedisValueTypeStrings::HASH_TYPE_STRING; }
};

#endif