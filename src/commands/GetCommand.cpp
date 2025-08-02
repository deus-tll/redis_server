/**
 * @file GetCommand.cpp
 * @brief Implements the GetCommand class for handling the Redis GET command.
 *
 * This file contains the implementation details for the `GetCommand`,
 * including its `execute` method which retrieves string values from the `RedisDatabase`.
 */

#include "../../include/commands/GetCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string GetCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    std::string value;

    if (db.get(key, value))
        return RedisReplyFormatter::BULK_STRING(value);

    return RedisReplyFormatter::NIL_BULK_STRING();
}