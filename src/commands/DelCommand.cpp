/**
 * @file DelCommand.cpp
 * @brief Implements the DelCommand class for handling the Redis DEL command.
 *
 * This file contains the implementation details for the `DelCommand`,
 * including its `execute` method which performs the deletion of keys
 * in the `RedisDatabase`.
 */

#include "../../include/commands/DelCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string DelCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    long long deletedCount = 0;
    for (size_t i = 1; i < tokens.size(); ++i)
    {
        const std::string& key = tokens[i];
        if (db.del(key))
            ++deletedCount;
    }
    return RedisReplyFormatter::INTEGER(deletedCount);
}