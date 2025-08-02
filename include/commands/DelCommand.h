/**
 * @file DelCommand.h
 * @brief Defines the DelCommand class, handling the Redis DEL command.
 *
 * This file declares the `DelCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for deleting one or more keys from the database.
 * It also serves as an alias for the UNLINK command.
 */

#ifndef DEL_COMMAND_H
#define DEL_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class DelCommand
 * @brief Implements the Redis DEL command to delete keys.
 *
 * The DEL command removes the specified keys. A key is ignored if it does not exist.
 * This command returns the number of keys that were removed. It also serves
 * as the handler for the UNLINK command alias.
 */
class DelCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the DEL command.
     *
     * Removes the specified keys from the database.
     *
     * @param tokens A vector of strings containing the command name ("DEL" or "UNLINK")
     * followed by one or more key names to delete.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted integer reply indicating the number of keys that were removed.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "DEL".
     */
    std::string_view getName() const override { return RedisCommandNames::DEL; }

    /**
     * @brief Gets the argument specification for the DEL command.
     * @return A `CommandArgumentSpec` indicating a minimum of 2 tokens (command name + at least one key).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::min(2); }
};

#endif