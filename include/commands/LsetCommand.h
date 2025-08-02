/**
 * @file LsetCommand.h
 * @brief Defines the LsetCommand class, handling the Redis LSET command.
 *
 * This file declares the `LsetCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for setting the value of an element in a list by its index.
 */

#ifndef LSET_COMMAND_H
#define LSET_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class LsetCommand
 * @brief Implements the Redis LSET command.
 *
 * The LSET command sets the list element at `index` with `value`.
 * An error is returned if `key` does not exist or if the list is empty,
 * or if the `index` is out of range.
 */
class LsetCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the LSET command.
     *
     * Sets the value of a specific element in the list at a given index.
     *
     * @param tokens A vector of strings containing the command name ("LSET"),
     * the key name, the index, and the new value.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted simple string reply "+OK\r\n" on success.
     * Returns an error reply if the key does not exist, the list is empty,
     * the index is out of range, or the index is not a valid integer.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "LSET".
     */
    std::string_view getName() const override { return RedisCommandNames::LSET; }

    /**
     * @brief Gets the argument specification for the LSET command.
     * @return A `CommandArgumentSpec` indicating exactly 4 tokens (command name + key + index + value).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(4); }
};

#endif