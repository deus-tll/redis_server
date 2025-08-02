/**
 * @file LlenCommand.h
 * @brief Defines the LlenCommand class, handling the Redis LLEN command.
 *
 * This file declares the `LlenCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for retrieving the length of a list.
 */

#ifndef LLEN_COMMAND_H
#define LLEN_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class LlenCommand
 * @brief Implements the Redis LLEN command.
 *
 * The LLEN command returns the length of the list stored at `key`.
 * If `key` does not exist, it is interpreted as an empty list and 0 is returned.
 */
class LlenCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the LLEN command.
     *
     * Retrieves the number of elements in the list specified by `key`.
     *
     * @param tokens A vector of strings containing the command name ("LLEN")
     * followed by the key name.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted integer reply representing the length of the list.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "LLEN".
     */
    std::string_view getName() const override { return RedisCommandNames::LLEN; }

    /**
     * @brief Gets the argument specification for the LLEN command.
     * @return A `CommandArgumentSpec` indicating exactly 2 tokens (command name + key).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(2); }
};

#endif