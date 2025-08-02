/**
 * @file RedisWrongTypeException.h
 * @brief Defines a custom exception for operations on Redis keys with incorrect data types.
 *
 * This file declares `RedisWrongTypeException`, a specialized exception class
 * that inherits from `std::runtime_error`. It is thrown when a Redis operation
 * is attempted on a key that holds a value of an incompatible data type,
 * mimicking Redis's "WRONGTYPE" error.
 */

#ifndef REDIS_WRONG_TYPE_EXCEPTION_H
#define REDIS_WRONG_TYPE_EXCEPTION_H

#include <stdexcept>
#include <string>

/**
 * @class RedisWrongTypeException
 * @brief Exception thrown when a Redis operation is performed on a key of the wrong type.
 *
 * This exception signifies that an operation, such as trying to perform list
 * operations on a string key, has failed because the key's data type does
 * not match the expected type for the operation. It inherits from `std::runtime_error`.
 */
class RedisWrongTypeException : public std::runtime_error {
public:
    /**
     * @brief Constructs a new RedisWrongTypeException.
     *
     * Initializes the exception with a predefined error message typical
     * for Redis's "WRONGTYPE" errors.
     */
    RedisWrongTypeException() : std::runtime_error("Operation against a key holding the wrong kind of value") {}
};

#endif