/**
 * @file LindexCommand.h
 * @brief Defines the LindexCommand class, handling the Redis LINDEX command.
 *
 * This file declares the `LindexCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for retrieving an element from a list by its index.
 */

#ifndef LINDEX_COMMAND_H
#define LINDEX_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class LindexCommand
 * @brief Implements the Redis LINDEX command.
 *
 * The LINDEX command returns the element at `index` in the list stored at `key`.
 * The index is zero-based, meaning that 0 is the first element, 1 is the second element, and so on.
 * Negative indices can be used to designate elements starting from the tail of the list,
 * where -1 is the last element, -2 is the penultimate, and so on.
 */
class LindexCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the LINDEX command.
     *
     * Retrieves the element at the specified index from the list.
     *
     * @param tokens A vector of strings containing the command name ("LINDEX"),
     * the key name, and the index.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted bulk string reply containing the element at the index.
     * Returns a null bulk string if the index is out of range or if `key` does not exist
     * or does not hold a list. Returns an error if the index is not a valid integer.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "LINDEX".
     */
    std::string_view getName() const override { return RedisCommandNames::LINDEX; }

    /**
     * @brief Gets the argument specification for the LINDEX command.
     * @return A `CommandArgumentSpec` indicating exactly 3 tokens (command name + key + index).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(3); }
};

#endif