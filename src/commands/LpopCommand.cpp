/**
 * @file LpopCommand.cpp
 * @brief Implements the LpopCommand class for handling the Redis LPOP command.
 *
 * This file contains the implementation details for the `LpopCommand`,
 * including its `execute` method which removes and returns the first element
 * from a list in the `RedisDatabase`.
 */

#include "../../include/commands/LpopCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string LpopCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    std::string out_value;

    if (db.lpop(key, out_value))
        return RedisReplyFormatter::BULK_STRING(out_value);

    return RedisReplyFormatter::NIL_BULK_STRING();
}