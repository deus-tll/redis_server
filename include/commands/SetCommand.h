/**
 * @file SetCommand.h
 * @brief Defines the SetCommand class, handling the Redis SET command.
 *
 * This file declares the `SetCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for setting the string value of a key.
 */

#ifndef SET_COMMAND_H
#define SET_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class SetCommand
 * @brief Implements the Redis SET command.
 *
 * The SET command sets the string value of `key`. If `key` already holds a value,
 * it is overwritten, regardless of its type.
 */
class SetCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the SET command.
     *
     * Sets the value of the specified key.
     *
     * @param tokens A vector of strings containing the command name ("SET"),
     * the key name, and the value to set.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted "+OK\r\n" simple string reply on success.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "SET".
     */
    std::string_view getName() const override { return RedisCommandNames::SET; }

    /**
     * @brief Gets the argument specification for the SET command.
     * @return A `CommandArgumentSpec` indicating exactly 3 tokens (command name + key + value).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(3); }
};

#endif