/**
 * @file HvalsCommand.cpp
 * @brief Implements the HvalsCommand class for handling the Redis HVALS command.
 *
 * This file contains the implementation details for the `HvalsCommand`,
 * including its `execute` method which retrieves all values from a hash
 * in the `RedisDatabase`.
 */

#include "../../include/commands/HvalsCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string HvalsCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    auto values = db.hvals(key);
    return RedisReplyFormatter::MULTI_BULK_ARRAY(values);
}