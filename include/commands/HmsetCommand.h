/**
 * @file HmsetCommand.h
 * @brief Defines the HmsetCommand class, handling the Redis HMSET command.
 *
 * This file declares the `HmsetCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for setting multiple hash fields to multiple values.
 */

#ifndef HMSET_COMMAND_H
#define HMSET_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class HmsetCommand
 * @brief Implements the Redis HMSET command.
 *
 * The HMSET command sets multiple hash fields to multiple values. If `key` does not
 * exist, a new key holding a hash is created. If `field` already exists in the hash,
 * its value is overwritten.
 */
class HmsetCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the HMSET command.
     *
     * Sets multiple field-value pairs in the hash specified by `key`.
     *
     * @param tokens A vector of strings containing the command name ("HMSET"),
     * the key name, and then alternating field and value arguments.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted "+OK\r\n" simple string reply on success.
     * Returns a wrong number of arguments error if the total number of arguments
     * (excluding command name and key) is not an even number.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "HMSET".
     */
    std::string_view getName() const override { return RedisCommandNames::HMSET; }

    /**
     * @brief Gets the argument specification for the HMSET command.
     * @return A `CommandArgumentSpec` indicating a minimum of 4 tokens
     * (command name + key + field + value).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::min(4); }
};

#endif