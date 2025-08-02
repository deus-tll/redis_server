/**
 * @file GetCommand.h
 * @brief Defines the GetCommand class, handling the Redis GET command.
 *
 * This file declares the `GetCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for retrieving the string value associated
 * with a key.
 */

#ifndef GET_COMMAND_H
#define GET_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class GetCommand
 * @brief Implements the Redis GET command.
 *
 * The GET command returns the string value of `key`. If the key does not exist
 * or holds a value of a type other than string, a null bulk string is returned.
 */
class GetCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the GET command.
     *
     * Retrieves the string value associated with the specified key.
     *
     * @param tokens A vector of strings containing the command name ("GET")
     * followed by the key name.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted bulk string reply if the key exists and holds a string value.
     * A RESP-formatted null bulk string reply if the key does not exist or its type is not a string.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "GET".
     */
    std::string_view getName() const override { return RedisCommandNames::GET; }

    /**
     * @brief Gets the argument specification for the GET command.
     * @return A `CommandArgumentSpec` indicating exactly 2 tokens (command name + key).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(2); } 
};

#endif