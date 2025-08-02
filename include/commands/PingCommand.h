/**
 * @file PingCommand.h
 * @brief Defines the PingCommand class, handling the Redis PING command.
 *
 * This file declares the `PingCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for checking the server's availability.
 */

#ifndef PING_COMMAND_H
#define PING_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class PingCommand
 * @brief Implements the Redis PING command.
 *
 * The PING command is used to test if a connection is still alive.
 * It simply returns "PONG".
 */
class PingCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the PING command.
     *
     * Returns a simple "PONG" reply.
     *
     * @param tokens A vector of strings containing only the command name ("PING").
     * @param db A reference to the `RedisDatabase` instance (not used by PING).
     * @return A RESP-formatted simple string reply "PONG".
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "PING".
     */
    std::string_view getName() const override { return RedisCommandNames::PING; }

    /**
     * @brief Gets the argument specification for the PING command.
     * @return A `CommandArgumentSpec` indicating exactly 1 token (command name itself).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(1); }
};

#endif