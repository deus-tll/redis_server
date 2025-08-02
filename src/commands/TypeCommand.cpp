/**
 * @file TypeCommand.cpp
 * @brief Implements the TypeCommand class for handling the Redis TYPE command.
 *
 * This file contains the implementation details for the `TypeCommand`,
 * including its `execute` method which retrieves the data type of a key
 * from the `RedisDatabase`.
 */

#include "../../include/commands/TypeCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string TypeCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    std::string type_string = db.type(key);
    return RedisReplyFormatter::SIMPLE_STRING(type_string);
}