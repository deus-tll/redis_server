/**
 * @file HgetCommand.cpp
 * @brief Implements the HgetCommand class for handling the Redis HGET command.
 *
 * This file contains the implementation details for the `HgetCommand`,
 * including its `execute` method which retrieves a specific field's value from a hash
 * in the `RedisDatabase`.
 */

#include "../../include/commands/HgetCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string HgetCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    const std::string& field = tokens[2];
    std::string out_value;

    if (!db.hget(key, field, out_value))
        return RedisReplyFormatter::NIL_BULK_STRING();
    
    return RedisReplyFormatter::BULK_STRING(out_value);    
}