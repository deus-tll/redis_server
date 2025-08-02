/**
 * @file RpushCommand.h
 * @brief Defines the RpushCommand class, handling the Redis RPUSH command.
 *
 * This file declares the `RpushCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for appending one or multiple values to a list.
 */

#ifndef RPUSH_COMMAND_H
#define RPUSH_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class RpushCommand
 * @brief Implements the Redis RPUSH command.
 *
 * The RPUSH command inserts all the specified values at the tail of the list
 * stored at `key`. If `key` does not exist, it is created as an empty list before
 * the append operations are performed.
 */
class RpushCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the RPUSH command.
     *
     * Appends one or more values to the list specified by `key`.
     *
     * @param tokens A vector of strings containing the command name ("RPUSH"),
     * the key name, and one or more values to append.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted integer reply representing the length of the list
     * after the push operations.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "RPUSH".
     */
    std::string_view getName() const override { return RedisCommandNames::RPUSH; }

    /**
     * @brief Gets the argument specification for the RPUSH command.
     * @return A `CommandArgumentSpec` indicating a minimum of 3 tokens
     * (command name + key + at least one value).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::min(3); }
};

#endif