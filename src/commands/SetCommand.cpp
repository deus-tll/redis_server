/**
 * @file SetCommand.cpp
 * @brief Implements the SetCommand class for handling the Redis SET command.
 *
 * This file contains the implementation details for the `SetCommand`,
 * including its `execute` method which sets a string value for a key
 * in the `RedisDatabase`.
 */

#include "../../include/commands/SetCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string SetCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    const std::string& value = tokens[2];

    db.set(key, value);

    return RedisReplyFormatter::OK();
}