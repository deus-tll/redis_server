/**
 * @file HgetCommand.h
 * @brief Defines the HgetCommand class, handling the Redis HGET command.
 *
 * This file declares the `HgetCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for retrieving the value associated with
 * a specific field in a hash.
 */

#ifndef HGET_COMMAND_H
#define HGET_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class HgetCommand
 * @brief Implements the Redis HGET command.
 *
 * The HGET command returns the value associated with `field` in the hash stored at `key`.
 * If `field` is not found or `key` does not exist, a null bulk string is returned.
 */
class HgetCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the HGET command.
     *
     * Retrieves the value of the specified field from the hash stored at `key`.
     *
     * @param tokens A vector of strings containing the command name ("HGET"),
     * the key name, and the field name.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted bulk string reply if the field exists.
     * A RESP-formatted null bulk string reply if the field or key does not exist,
     * or if the key does not hold a hash.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "HGET".
     */
    std::string_view getName() const override { return RedisCommandNames::HGET; }

    /**
     * @brief Gets the argument specification for the HGET command.
     * @return A `CommandArgumentSpec` indicating exactly 3 tokens (command name + key + field).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(3); }
};

#endif