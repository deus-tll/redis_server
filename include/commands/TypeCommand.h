/**
 * @file TypeCommand.h
 * @brief Defines the TypeCommand class, handling the Redis TYPE command.
 *
 * This file declares the `TypeCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for determining the type of a key.
 */

#ifndef TYPE_COMMAND_H
#define TYPE_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class TypeCommand
 * @brief Implements the Redis TYPE command.
 *
 * The TYPE command returns the type of value stored at `key`.
 * Possible types are "string", "list", "hash", "set", "zset", or "none" (if the key does not exist).
 */
class TypeCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the TYPE command.
     *
     * Determines the data type of the value stored at the specified key.
     *
     * @param tokens A vector of strings containing the command name ("TYPE")
     * followed by the key name.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted simple string reply indicating the type of the key
     * (e.g., "string", "list", "hash", "none").
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "TYPE".
     */
    std::string_view getName() const override { return RedisCommandNames::TYPE; }
    
    /**
     * @brief Gets the argument specification for the TYPE command.
     * @return A `CommandArgumentSpec` indicating exactly 2 tokens (command name + key).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(2); }
};

#endif