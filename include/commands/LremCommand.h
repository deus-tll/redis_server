/**
 * @file LremCommand.h
 * @brief Defines the LremCommand class, handling the Redis LREM command.
 *
 * This file declares the `LremCommand` class, which implements the `IRedisCommand`
 * interface to provide functionality for removing elements from a list.
 */

#ifndef LREM_COMMAND_H
#define LREM_COMMAND_H

#include "../interfaces/IRedisCommand.h"

/**
 * @class LremCommand
 * @brief Implements the Redis LREM command.
 *
 * The LREM command removes the first `count` occurrences of elements equal to `value`
 * from the list stored at `key`. The count argument influences the operation in the following ways:
 * - `count > 0`: Remove elements equal to `value` moving from head to tail.
 * - `count < 0`: Remove elements equal to `value` moving from tail to head.
 * - `count = 0`: Remove all elements equal to `value`.
 */
class LremCommand : public IRedisCommand
{
public:
    /**
     * @brief Executes the LREM command.
     *
     * Removes elements from a list based on count and value.
     *
     * @param tokens A vector of strings containing the command name ("LREM"),
     * the key name, the count, and the value to remove.
     * @param db A reference to the `RedisDatabase` instance.
     * @return A RESP-formatted integer reply indicating the number of elements removed.
     * Returns an error if the count is not a valid integer.
     */
    std::string execute(const std::vector<std::string>& tokens, RedisDatabase& db) override;
    
    /**
     * @brief Gets the name of the command.
     * @return A `std::string_view` representing the command name, "LREM".
     */
    std::string_view getName() const override { return RedisCommandNames::LREM; }

    /**
     * @brief Gets the argument specification for the LREM command.
     * @return A `CommandArgumentSpec` indicating exactly 4 tokens (command name + key + count + value).
     */
    CommandArgumentSpec getArgumentSpec() const override { return CommandArgumentSpec::fixed(4); }
};

#endif