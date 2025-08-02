/**
 * @file RenameCommand.cpp
 * @brief Implements the RenameCommand class for handling the Redis RENAME command.
 *
 * This file contains the implementation details for the `RenameCommand`,
 * including its `execute` method which renames a key in the `RedisDatabase`.
 */

#include "../../include/commands/RenameCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string RenameCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& old_key = tokens[1];
    const std::string& new_key = tokens[2];
    
    if (db.rename(old_key, new_key))
        return RedisReplyFormatter::OK();

    return RedisReplyFormatter::NO_SUCH_KEY_ERROR();
}