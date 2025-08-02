/**
 * @file HmsetCommand.cpp
 * @brief Implements the HmsetCommand class for handling the Redis HMSET command.
 *
 * This file contains the implementation details for the `HmsetCommand`,
 * including its `execute` method which sets multiple fields and values in a hash
 * in the `RedisDatabase`.
 */

#include "../../include/commands/HmsetCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string HmsetCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    // Check if the number of arguments (excluding command and key) is even
    // Each field must have a corresponding value.
    if ((tokens.size() % 2) != 0) {
        return RedisReplyFormatter::WRONG_NUMBER_OF_ARGUMENTS_ERROR();
    }

    const std::string& key = tokens[1];
    std::vector<std::pair<std::string, std::string>> fieldValues;

    // Iterate through field-value pairs starting from index 2
    for (size_t i = 2; i < tokens.size(); i += 2) {
        fieldValues.emplace_back(tokens[i], tokens[i+1]);
    }

    db.hmset(key, fieldValues);

    return RedisReplyFormatter::OK();
}