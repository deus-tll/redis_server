/**
 * @file HgetallCommand.cpp
 * @brief Implements the HgetallCommand class for handling the Redis HGETALL command.
 *
 * This file contains the implementation details for the `HgetallCommand`,
 * including its `execute` method which retrieves all fields and values from a hash
 * in the `RedisDatabase`.
 */

#include "../../include/commands/HgetallCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string HgetallCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    auto hash_data = db.hgetall(key);

    if (hash_data.empty())
        return RedisReplyFormatter::EMPTY_MULTI_BULK();

    std::vector<std::string> elements;
    elements.reserve(hash_data.size() * 2); // Pre-allocate space for performance

    for (const auto& pair : hash_data) {
        elements.push_back(pair.first);  // Field name
        elements.push_back(pair.second); // Field value
    }

    return RedisReplyFormatter::MULTI_BULK_ARRAY(elements);
}