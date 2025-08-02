/**
 * @file LpopCommand.h
 * @brief Defines the LpopCommand class, handling the Redis LPOP command.
 *
 * This file declares the `LpopCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for removing and returning the first element of a list.
 */

#ifndef LPOP_COMMAND_H
#define LPOP_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class LpopCommand
 * @brief Implements the Redis LPOP command.
 *
 * The LPOP command removes and returns the first element of the list stored at `key`.
 * If `key` does not exist, a null bulk string is returned.
 */
class LpopCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the LPOP command.
     *
     * Removes and returns the first element from the list specified by `key`.
     *
     * @param tokens A vector of strings containing the command name ("LPOP")
     * followed by the key name.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted bulk string reply containing the popped element.
     * Returns a null bulk string if the list is empty or `key` does not exist
     * or does not hold a list.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "LPOP".
     */
    std::string_view getName() const override { return RedisCommandNames::LPOP; }

    /**
     * @brief Gets the argument specification for the LPOP command.
     * @return A `CommandArgumentSpec` indicating exactly 2 tokens (command name + key).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(2); }
};

#endif