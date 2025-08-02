/**
 * @file HdelCommand.h
 * @brief Defines the HdelCommand class, handling the Redis HDEL command.
 *
 * This file declares the `HdelCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for deleting one or more fields from a hash.
 */

#ifndef HDEL_COMMAND_H
#define HDEL_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class HdelCommand
 * @brief Implements the Redis HDEL command.
 *
 * The HDEL command deletes one or more hash fields from the hash stored at `key`.
 * Non-existing fields are ignored. If `key` does not exist, it is treated as an
 * empty hash and the command returns 0.
 */
class HdelCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the HDEL command.
     *
     * Deletes the specified fields from the hash stored at `key`.
     *
     * @param tokens A vector of strings containing the command name ("HDEL"),
     * the key name, and one or more field names to delete.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted integer reply indicating the number of fields that were removed from the hash.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "HDEL".
     */
    std::string_view getName() const override { return RedisCommandNames::HDEL; }

    /**
     * @brief Gets the argument specification for the HDEL command.
     * @return A `CommandArgumentSpec` indicating a minimum of 3 tokens (command name + key + at least one field).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::min(3); }
};

#endif