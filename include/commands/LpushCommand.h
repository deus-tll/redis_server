/**
 * @file LpushCommand.h
 * @brief Defines the LpushCommand class, handling the Redis LPUSH command.
 *
 * This file declares the `LpushCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for prepending one or multiple values to a list.
 */

#ifndef LPUSH_COMMAND_H
#define LPUSH_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class LpushCommand
 * @brief Implements the Redis LPUSH command.
 *
 * The LPUSH command inserts all the specified values at the head of the list
 * stored at `key`. If `key` does not exist, it is created as an empty list before
 * the prepends operations are performed.
 */
class LpushCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the LPUSH command.
     *
     * Prepends one or more values to the list specified by `key`.
     *
     * @param tokens A vector of strings containing the command name ("LPUSH"),
     * the key name, and one or more values to prepend.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted integer reply representing the length of the list
     * after the push operations.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "LPUSH".
     */
    std::string_view getName() const override { return RedisCommandNames::LPUSH; }

    /**
     * @brief Gets the argument specification for the LPUSH command.
     * @return A `CommandArgumentSpec` indicating a minimum of 3 tokens
     * (command name + key + at least one value).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::min(3); }
};

#endif