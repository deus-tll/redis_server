/**
 * @file CommandArgumentSpec.h
 * @brief Defines the structure for specifying Redis command argument requirements.
 *
 * This file introduces `CommandArgumentSpec`, a simple structure used to define
 * the minimum and optional maximum number of arguments (tokens) expected by
 * a Redis command. It includes static helper methods for common specifications.
 */

#ifndef COMMAND_ARGUMENT_SPEC_H
#define COMMAND_ARGUMENT_SPEC_H

#include <cstddef>
#include <optional>

/**
 * @struct CommandArgumentSpec
 * @brief Specifies the expected number of arguments (tokens) for a Redis command.
 *
 * This structure helps in validating the input token count received for a command,
 * ensuring it meets minimum requirements and optionally does not exceed a maximum.
 */
struct CommandArgumentSpec
{
    /**
     * @brief The minimum number of tokens (command name + arguments) required for the command.
     * This includes the command itself as the first token.
     */
    size_t minTokens;

    /**
     * @brief The maximum number of tokens allowed for the command.
     * If `std::nullopt`, there is no upper limit on the number of tokens.
     */
    std::optional<size_t> maxTokens;

    /**
     * @brief Creates a CommandArgumentSpec for a fixed number of tokens.
     * @param count The exact number of tokens expected (command name + arguments).
     * @return A CommandArgumentSpec where minTokens and maxTokens are both equal to `count`.
     */
    static CommandArgumentSpec fixed(size_t count) { return {count, count}; }

    /**
     * @brief Creates a CommandArgumentSpec for a minimum number of tokens with no upper limit.
     * @param minCount The minimum number of tokens expected (command name + arguments).
     * @return A CommandArgumentSpec where minTokens is `minCount` and maxTokens is `std::nullopt`.
     */
    static CommandArgumentSpec min(size_t minCount) { return {minCount, std::nullopt}; }
};

#endif