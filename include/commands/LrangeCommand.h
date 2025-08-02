/**
 * @file LrangeCommand.h
 * @brief Defines the LrangeCommand class, handling the Redis LRANGE command.
 *
 * This file declares the `LrangeCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for retrieving a range of elements from a list.
 */

#ifndef LRANGE_COMMAND_H
#define LRANGE_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class LrangeCommand
 * @brief Implements the Redis LRANGE command.
 *
 * The LRANGE command returns the specified elements of the list stored at `key`.
 * The offsets `start` and `stop` are zero-based, with 0 being the first element
 * of the list, 1 being the second, and so on. Negative offsets can be used to
 * specify offsets starting at the end of the list, where -1 is the last element,
 * -2 is the penultimate, and so on.
 */
class LrangeCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the LRANGE command.
     *
     * Retrieves a sub-list of elements from the list specified by `key`,
     * within the given start and stop indices.
     *
     * @param tokens A vector of strings containing the command name ("LRANGE"),
     * the key name, the start index, and the stop index.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted multi-bulk array containing the requested elements.
     * Returns an empty multi-bulk array if the key does not exist, does not hold a list,
     * or if the range is empty. Returns an error if indices are not valid integers.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "LRANGE".
     */
    std::string_view getName() const override { return RedisCommandNames::LRANGE; }

    /**
     * @brief Gets the argument specification for the LRANGE command.
     * @return A `CommandArgumentSpec` indicating exactly 4 tokens (command name + key + start + stop).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(4); }
};

#endif