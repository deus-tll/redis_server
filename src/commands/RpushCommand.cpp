/**
 * @file RpushCommand.cpp
 * @brief Implements the RpushCommand class for handling the Redis RPUSH command.
 *
 * This file contains the implementation details for the `RpushCommand`,
 * including its `execute` method which appends elements to a list
 * in the `RedisDatabase`.
 */

#include "../../include/commands/RpushCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string RpushCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];

    for (std::size_t i = 2; i < tokens.size(); ++i)
    {
        db.rpush(key, tokens[i]);
    }

    long long len = db.llen(key);

    return RedisReplyFormatter::INTEGER(len);
}