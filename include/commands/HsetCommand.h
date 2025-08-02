/**
 * @file HsetCommand.h
 * @brief Defines the HsetCommand class, handling the Redis HSET command.
 *
 * This file declares the `HsetCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for setting a hash field to a value.
 */

#ifndef HSET_COMMAND_H
#define HSET_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class HsetCommand
 * @brief Implements the Redis HSET command.
 *
 * The HSET command sets the string value of a hash field. If the field already exists
 * in the hash, its value is overwritten. If `key` does not exist, a new key holding a
 * hash is created.
 */
class HsetCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the HSET command.
     *
     * Sets the value of a specific field in the hash stored at `key`.
     *
     * @param tokens A vector of strings containing the command name ("HSET"),
     * the key name, the field name, and the value to set.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted integer reply: 1 if `field` is a new field in the hash,
     * 0 if `field` already exists and the value was updated.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "HSET".
     */
    std::string_view getName() const override { return RedisCommandNames::HSET; }

    /**
     * @brief Gets the argument specification for the HSET command.
     * @return A `CommandArgumentSpec` indicating exactly 4 tokens (command name + key + field + value).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(4); }
};

#endif