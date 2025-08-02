/**
 * @file HexistsCommand.cpp
 * @brief Implements the HexistsCommand class for handling the Redis HEXISTS command.
 *
 * This file contains the implementation details for the `HexistsCommand`,
 * including its `execute` method which checks for the existence of a hash field
 * in the `RedisDatabase`.
 */

#include "../../include/commands/HexistsCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string HexistsCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    const std::string& field = tokens[2];

    bool exists = db.hexists(key, field);

    return RedisReplyFormatter::INTEGER(exists ? 1 : 0);
}