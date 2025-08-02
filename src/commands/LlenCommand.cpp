/**
 * @file LlenCommand.cpp
 * @brief Implements the LlenCommand class for handling the Redis LLEN command.
 *
 * This file contains the implementation details for the `LlenCommand`,
 * including its `execute` method which retrieves the length of a list
 * from the `RedisDatabase`.
 */

#include "../../include/commands/LlenCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string LlenCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    long long len = db.llen(key);
    return RedisReplyFormatter::INTEGER(len);
}