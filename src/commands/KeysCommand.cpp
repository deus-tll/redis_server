/**
 * @file KeysCommand.cpp
 * @brief Implements the KeysCommand class for handling the Redis KEYS command.
 *
 * This file contains the implementation details for the `KeysCommand`,
 * including its `execute` method which retrieves all keys from the `RedisDatabase`.
 */

#include "../../include/commands/KeysCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string KeysCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    auto allKeys = db.keys();
    return RedisReplyFormatter::MULTI_BULK_ARRAY(allKeys);
}