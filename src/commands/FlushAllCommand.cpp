/**
 * @file FlushAllCommand.cpp
 * @brief Implements the FlushAllCommand class for handling the Redis FLUSHALL command.
 *
 * This file contains the implementation details for the `FlushAllCommand`,
 * including its `execute` method which clears all data in the `RedisDatabase`.
 */

#include "../../include/commands/FlushAllCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string FlushAllCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    db.flushAll();
    return RedisReplyFormatter::OK();
}