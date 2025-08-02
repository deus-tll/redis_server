/**
 * @file IRedisValue.h
 * @brief Defines the base interface for all Redis-like value types.
 *
 * This file introduces `IRedisValue`, an abstract base class that provides common
 * functionalities such as expiration management for all concrete Redis value types
 * (String, List, Hash, etc.). It also defines type aliases for clarity.
 */

#ifndef I_REDIS_VALUE_H
#define I_REDIS_VALUE_H

#include <string>
#include <vector>
#include <unordered_map>
#include <chrono>
#include <optional>

// Type aliases for clarity and potential future changes.
using StringValue = std::string;                                ///< @brief Alias for string values.
using ListValue = std::vector<std::string>;                     ///< @brief Alias for list values (vector of strings).
using HashValue = std::unordered_map<std::string, std::string>; ///< @brief Alias for hash values (map of string to string).

/**
 * @class IRedisValue
 * @brief Abstract base class providing a common interface for all Redis-like value types.
 *
 * This interface mandates a `getType()` method for type identification and provides
 * functionality for managing key expiration, including checking if a value has expired,
 * setting an expiry time, and clearing any existing expiry.
 */
class IRedisValue
{
public:
    /**
     * @brief Optional field storing the time point at which the value is considered expired.
     * If `std::nullopt`, the value does not have an expiration set.
     */
    std::optional<std::chrono::steady_clock::time_point> expires_at;

    /**
     * @brief Default constructor for IRedisValue.
     */
    IRedisValue() = default;

    /**
     * @brief Virtual destructor to ensure proper cleanup of derived class objects
     * when deleted through an `IRedisValue` pointer (polymorphic destruction).
     */
    virtual ~IRedisValue() = default;

    /**
     * @brief Checks if the Redis value has expired.
     * @return True if an expiration time is set and the current time is past it, false otherwise.
     * If no expiration is set, returns false.
     */
    bool isExpired() const
    {
        if (expires_at.has_value())
            return std::chrono::steady_clock::now() > expires_at.value();
        
        return false; // No expiration set, so not expired.
    }

    /**
     * @brief Sets an expiration time for the Redis value.
     * The value will expire `seconds` from the current time.
     * @param seconds The duration in seconds after which the value should expire.
     */
    void setExpiry(int seconds)
    {
        expires_at = std::chrono::steady_clock::now() + std::chrono::seconds(seconds);
    }

    /**
     * @brief Clears any existing expiration time for the Redis value.
     * After this call, the value will not expire.
     */
    void clearExpiry()
    {
        expires_at.reset();
    }

    /**
     * @brief Pure virtual method to get the type of the Redis value as a string.
     * Concrete derived classes must implement this method to return their specific type string.
     * @return A string representing the type of the Redis value (e.g., "string", "list", "hash").
     */
    virtual std::string getType() const = 0;
};

#endif