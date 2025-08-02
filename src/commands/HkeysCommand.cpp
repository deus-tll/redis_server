/**
 * @file HkeysCommand.cpp
 * @brief Implements the HkeysCommand class for handling the Redis HKEYS command.
 *
 * This file contains the implementation details for the `HkeysCommand`,
 * including its `execute` method which retrieves all field names from a hash
 * in the `RedisDatabase`.
 */

#include "../../include/commands/HkeysCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string HkeysCommand::execute(const std::vector<std::string> &tokens, RedisDatabase &db)
{
    const std::string &key = tokens[1];
    auto keys = db.hkeys(key); // Retrieve the vector of field names
    return RedisReplyFormatter::MULTI_BULK_ARRAY(keys);
}