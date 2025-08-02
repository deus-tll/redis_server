/**
 * @file FlushAllCommand.h
 * @brief Defines the FlushAllCommand class, handling the Redis FLUSHALL command.
 *
 * This file declares the `FlushAllCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for removing all keys from the current database.
 */

#ifndef FLUSHALL_COMMAND_H
#define FLUSHALL_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class FlushAllCommand
 * @brief Implements the Redis FLUSHALL command.
 *
 * The FLUSHALL command removes all keys from all databases on the server.
 * In this simplified implementation, it removes all keys from the single database.
 */
class FlushAllCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the FLUSHALL command.
     *
     * Deletes all keys from the database.
     *
     * @param tokens A vector of strings containing only the command name ("FLUSHALL").
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted "+OK\r\n" simple string reply.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "FLUSHALL".
     */
    std::string_view getName() const override { return RedisCommandNames::FLUSHALL; }

    /**
     * @brief Gets the argument specification for the FLUSHALL command.
     * @return A `CommandArgumentSpec` indicating a minimum of 1 token (command name itself).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::min(1); } 
};

#endif