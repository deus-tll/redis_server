/**
 * @file HgetallCommand.h
 * @brief Defines the HgetallCommand class, handling the Redis HGETALL command.
 *
 * This file declares the `HgetallCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for retrieving all fields and values from a hash.
 */

#ifndef HGETALL_COMMAND_H
#define HGETALL_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class HgetallCommand
 * @brief Implements the Redis HGETALL command.
 *
 * The HGETALL command returns all fields and values of the hash stored at `key`.
 * In the reply, every field name is followed by its value, so the length of the
 * reply is twice the number of fields.
 */
class HgetallCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the HGETALL command.
     *
     * Retrieves all field-value pairs from the hash specified by `key`.
     *
     * @param tokens A vector of strings containing the command name ("HGETALL")
     * followed by the key name.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted multi-bulk array of field-value pairs. Returns an
     * empty multi-bulk array if the key does not exist or does not hold a hash.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "HGETALL".
     */
    std::string_view getName() const override { return RedisCommandNames::HGETALL; }

    /**
     * @brief Gets the argument specification for the HGETALL command.
     * @return A `CommandArgumentSpec` indicating exactly 2 tokens (command name + key).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(2); }
};

#endif