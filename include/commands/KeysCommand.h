/**
 * @file KeysCommand.h
 * @brief Defines the KeysCommand class, handling the Redis KEYS command.
 *
 * This file declares the `KeysCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for retrieving all keys in the database.
 */

#ifndef KEYS_COMMAND_H
#define KEYS_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class KeysCommand
 * @brief Implements the Redis KEYS command.
 *
 * The KEYS command returns all keys in the database.
 * Note: In a production Redis environment, KEYS can be a very expensive operation
 * as it iterates over all keys. This implementation provides basic functionality.
 */
class KeysCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the KEYS command.
     *
     * Retrieves all keys currently stored in the database.
     *
     * @param tokens A vector of strings containing only the command name ("KEYS").
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted multi-bulk array containing all key names.
     * Returns an empty multi-bulk array if no keys are present.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "KEYS".
     */
    std::string_view getName() const override { return RedisCommandNames::KEYS; }

    /**
     * @brief Gets the argument specification for the KEYS command.
     * @return A `CommandArgumentSpec` indicating exactly 1 token (command name itself).
     * @note This implementation does not support the `pattern` argument of the original Redis KEYS command.
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(1); }
};

#endif