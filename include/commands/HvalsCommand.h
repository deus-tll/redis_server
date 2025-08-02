/**
 * @file HvalsCommand.h
 * @brief Defines the HvalsCommand class, handling the Redis HVALS command.
 *
 * This file declares the `HvalsCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for retrieving all values from a hash.
 */

#ifndef HVALS_COMMAND_H
#define HVALS_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class HvalsCommand
 * @brief Implements the Redis HVALS command.
 *
 * The HVALS command returns all values in the hash stored at `key`.
 * If `key` does not exist or does not hold a hash, it returns an empty list.
 */
class HvalsCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the HVALS command.
     *
     * Retrieves all values from the hash specified by `key`.
     *
     * @param tokens A vector of strings containing the command name ("HVALS")
     * followed by the key name.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted multi-bulk array containing all values in the hash.
     * Returns an empty multi-bulk array if the key does not exist or does not hold a hash.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "HVALS".
     */
    std::string_view getName() const override { return RedisCommandNames::HVALS; }

    /**
     * @brief Gets the argument specification for the HVALS command.
     * @return A `CommandArgumentSpec` indicating exactly 2 tokens (command name + key).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(2); }
};

#endif