/**
 * @file LpushCommand.cpp
 * @brief Implements the LpushCommand class for handling the Redis LPUSH command.
 *
 * This file contains the implementation details for the `LpushCommand`,
 * including its `execute` method which prepends elements to a list
 * in the `RedisDatabase`.
 */

#include "../../include/commands/LpushCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string LpushCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];

    for (std::size_t i = 2; i < tokens.size(); ++i)
        db.lpush(key, tokens[i]);

    // Return the new length of the list
    long long len = db.llen(key);
    
    return RedisReplyFormatter::INTEGER(len);
}