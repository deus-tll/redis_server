/**
 * @file HkeysCommand.h
 * @brief Defines the HkeysCommand class, handling the Redis HKEYS command.
 *
 * This file declares the `HkeysCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for retrieving all field names (keys) from a hash.
 */

#ifndef HKEYS_COMMAND_H
#define HKEYS_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class HkeysCommand
 * @brief Implements the Redis HKEYS command.
 *
 * The HKEYS command returns all field names in the hash stored at `key`.
 * If `key` does not exist or does not hold a hash, it returns an empty list.
 */
class HkeysCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the HKEYS command.
     *
     * Retrieves all field names (keys) from the hash specified by `key`.
     *
     * @param tokens A vector of strings containing the command name ("HKEYS")
     * followed by the key name.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted multi-bulk array containing all field names in the hash.
     * Returns an empty multi-bulk array if the key does not exist or does not hold a hash.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "HKEYS".
     */
    std::string_view getName() const override { return RedisCommandNames::HKEYS; }

    /**
     * @brief Gets the argument specification for the HKEYS command.
     * @return A `CommandArgumentSpec` indicating exactly 2 tokens (command name + key).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(2); }
};

#endif