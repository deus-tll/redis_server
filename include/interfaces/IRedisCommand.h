/**
 * @file IRedisCommand.h
 * @brief Defines the abstract base interface for all Redis command implementations.
 *
 * This file introduces `IRedisCommand`, a pure virtual class that serves as
 * the common contract for all specific Redis commands (e.g., SET, GET, LPUSH).
 * It mandates methods for command execution, name retrieval, and argument
 * specification, ensuring a polymorphic approach to command handling.
 */

#ifndef I_REDIS_COMMAND_H
#define I_REDIS_COMMAND_H

#include "../RedisDatabase.h"
#include "../utils/CommandArgumentSpec.h"
#include "../utils/CommandNames.h"

#include <sstream>

/**
 * @class IRedisCommand
 * @brief Abstract base class defining the interface for all Redis-like commands.
 *
 * All concrete Redis command implementations (e.g., `SetCommand`, `PingCommand`)
 * must inherit from `IRedisCommand` and implement its pure virtual methods.
 * This interface enables polymorphic command execution and argument validation.
 */
class IRedisCommand
{
public:
    /**
     * @brief Virtual destructor to ensure proper cleanup of derived class objects
     * when deleted through an `IRedisCommand` pointer (polymorphic destruction).
     */
    virtual ~IRedisCommand() = default;

    /**
     * @brief Executes the Redis command with the given tokens and database context.
     *
     * This pure virtual method must be implemented by concrete command classes
     * to perform the actual logic of the Redis command.
     *
     * @param tokens A vector of strings representing the parsed command and its arguments.
     * The first token is typically the command name itself.
     * @param db A reference to the `RedisDatabase` instance, allowing the command
     * to interact with the data store and other database functionalities.
     * @return A `std::string` representing the RESP-formatted reply to be sent back to the client.
     */
    virtual std::string execute(const std::vector<std::string> &tokens, RedisDatabase &db) = 0;

    /**
     * @brief Gets the string name of the Redis command.
     *
     * This pure virtual method should return the canonical name of the command
     * (e.g., "PING", "SET"). It is used by the `CommandFactory` and for logging.
     *
     * @return A `std::string_view` representing the command's name.
     */
    virtual std::string_view getName() const = 0;

    /**
     * @brief Gets the argument specification for the Redis command.
     *
     * This pure virtual method should return a `CommandArgumentSpec`
     * defining the minimum and (optionally) maximum number of tokens expected by the command,
     * including the command name itself. This is used for early validation.
     *
     * @return A `CommandArgumentSpec` object detailing the command's argument requirements.
     */
    virtual CommandArgumentSpec getArgumentSpec() const = 0;
};

#endif