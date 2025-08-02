/**
 * @file RpopCommand.h
 * @brief Defines the RpopCommand class, handling the Redis RPOP command.
 *
 * This file declares the `RpopCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for removing and returning the last element of a list.
 */

#ifndef RPOP_COMMAND_H
#define RPOP_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class RpopCommand
 * @brief Implements the Redis RPOP command.
 *
 * The RPOP command removes and returns the last element of the list stored at `key`.
 * If `key` does not exist, a null bulk string is returned.
 */
class RpopCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the RPOP command.
     *
     * Removes and returns the last element from the list specified by `key`.
     *
     * @param tokens A vector of strings containing the command name ("RPOP")
     * followed by the key name.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted bulk string reply containing the popped element.
     * Returns a null bulk string if the list is empty or `key` does not exist
     * or does not hold a list.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "RPOP".
     */
    std::string_view getName() const override { return RedisCommandNames::RPOP; }

    /**
     * @brief Gets the argument specification for the RPOP command.
     * @return A `CommandArgumentSpec` indicating exactly 2 tokens (command name + key).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(2); }
};

#endif