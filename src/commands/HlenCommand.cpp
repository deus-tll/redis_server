/**
 * @file HlenCommand.cpp
 * @brief Implements the HlenCommand class for handling the Redis HLEN command.
 *
 * This file contains the implementation details for the `HlenCommand`,
 * including its `execute` method which retrieves the number of fields in a hash
 * from the `RedisDatabase`.
 */

#include "../../include/commands/HlenCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string HlenCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    auto len = db.hlen(key);
    return RedisReplyFormatter::INTEGER(len);
}