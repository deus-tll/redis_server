/**
 * @file EchoCommand.h
 * @brief Defines the EchoCommand class, handling the Redis ECHO command.
 *
 * This file declares the `EchoCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for echoing back the provided string.
 */

#ifndef ECHO_COMMAND_H
#define ECHO_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class EchoCommand
 * @brief Implements the Redis ECHO command.
 *
 * The ECHO command simply returns the given string argument.
 */
class EchoCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the ECHO command.
     *
     * Returns the provided message as a bulk string reply.
     *
     * @param tokens A vector of strings containing the command name ("ECHO")
     * followed by the message string.
     * @param db A reference to the `RedisDatabase` instance (not used by ECHO).
     * @return A RESP-formatted bulk string reply containing the echoed message.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "ECHO".
     */
    std::string_view getName() const override { return RedisCommandNames::ECHO; }

    /**
     * @brief Gets the argument specification for the ECHO command.
     * @return A `CommandArgumentSpec` indicating exactly 2 tokens (command name + message).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(2); } 
};

#endif