/**
 * @file RpopCommand.cpp
 * @brief Implements the RpopCommand class for handling the Redis RPOP command.
 *
 * This file contains the implementation details for the `RpopCommand`,
 * including its `execute` method which removes and returns the last element
 * from a list in the `RedisDatabase`.
 */

#include "../../include/commands/RpopCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string RpopCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    std::string out_value;

    if (db.rpop(key, out_value))
        return RedisReplyFormatter::BULK_STRING(out_value);

    return RedisReplyFormatter::NIL_BULK_STRING();
}