/**
 * @file ExpireCommand.h
 * @brief Defines the ExpireCommand class, handling the Redis EXPIRE command.
 *
 * This file declares the `ExpireCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for setting a timeout on a key.
 */

#ifndef EXPIRE_COMMAND_H
#define EXPIRE_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class ExpireCommand
 * @brief Implements the Redis EXPIRE command.
 *
 * The EXPIRE command sets a timeout on `key`. After the timeout has expired,
 * the key will automatically be deleted. The timeout is specified in seconds.
 */
class ExpireCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the EXPIRE command.
     *
     * Sets a timeout on the specified key.
     *
     * @param tokens A vector of strings containing the command name ("EXPIRE"),
     * the key name, and the number of seconds for the timeout.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted integer reply: 1 if the timeout was set, 0 otherwise (e.g., key does not exist).
     * Returns an error if the seconds argument is not a valid integer.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "EXPIRE".
     */
    std::string_view getName() const override { return RedisCommandNames::EXPIRE; }

    /**
     * @brief Gets the argument specification for the EXPIRE command.
     * @return A `CommandArgumentSpec` indicating exactly 3 tokens (command name + key + seconds).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(3); }
};

#endif