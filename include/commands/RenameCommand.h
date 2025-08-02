/**
 * @file RenameCommand.h
 * @brief Defines the RenameCommand class, handling the Redis RENAME command.
 *
 * This file declares the `RenameCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for renaming a key.
 */

#ifndef RENAME_COMMAND_H
#define RENAME_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class RenameCommand
 * @brief Implements the Redis RENAME command.
 *
 * The RENAME command renames `old_key` to `new_key`. If `old_key` does not exist,
 * an error is returned. If `new_key` already exists, it is overwritten.
 */
class RenameCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the RENAME command.
     *
     * Renames an existing key in the database.
     *
     * @param tokens A vector of strings containing the command name ("RENAME"),
     * the old key name, and the new key name.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted "+OK\r\n" simple string reply on success.
     * Returns an error reply if `old_key` does not exist.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "RENAME".
     */
    std::string_view getName() const override { return RedisCommandNames::RENAME; }

    /**
     * @brief Gets the argument specification for the RENAME command.
     * @return A `CommandArgumentSpec` indicating exactly 3 tokens (command name + old_key + new_key).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(3); }
};

#endif