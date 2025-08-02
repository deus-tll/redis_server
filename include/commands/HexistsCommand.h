/**
 * @file HexistsCommand.h
 * @brief Defines the HexistsCommand class, handling the Redis HEXISTS command.
 *
 * This file declares the `HexistsCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for checking the existence of a field in a hash.
 */

#ifndef HEXISTS_COMMAND_H
#define HEXISTS_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class HexistsCommand
 * @brief Implements the Redis HEXISTS command.
 *
 * The HEXISTS command returns if `field` is an existing field in the hash stored at `key`.
 */
class HexistsCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the HEXISTS command.
     *
     * Checks if the specified field exists within the hash stored at `key`.
     *
     * @param tokens A vector of strings containing the command name ("HEXISTS"),
     * the key name, and the field name to check.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted integer reply: 1 if the hash contains the field, 0 otherwise.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "HEXISTS".
     */
    std::string_view getName() const override { return RedisCommandNames::HEXISTS; }
    
    /**
     * @brief Gets the argument specification for the HEXISTS command.
     * @return A `CommandArgumentSpec` indicating exactly 3 tokens (command name + key + field).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(3); }
};

#endif