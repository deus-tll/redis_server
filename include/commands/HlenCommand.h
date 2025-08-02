/**
 * @file HlenCommand.h
 * @brief Defines the HlenCommand class, handling the Redis HLEN command.
 *
 * This file declares the `HlenCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for retrieving the number of fields in a hash.
 */

#ifndef HLEN_COMMAND_H
#define HLEN_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class HlenCommand
 * @brief Implements the Redis HLEN command.
 *
 * The HLEN command returns the number of fields contained in the hash stored at `key`.
 * If `key` does not exist or does not hold a hash, it is treated as an empty hash.
 */
class HlenCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the HLEN command.
     *
     * Retrieves the number of fields in the hash specified by `key`.
     *
     * @param tokens A vector of strings containing the command name ("HLEN")
     * followed by the key name.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted integer reply representing the number of fields in the hash.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "HLEN".
     */
    std::string_view getName() const override { return RedisCommandNames::HLEN; }

    /**
     * @brief Gets the argument specification for the HLEN command.
     * @return A `CommandArgumentSpec` indicating exactly 2 tokens (command name + key).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(2); }
};

#endif