/**
 * @file HdelCommand.cpp
 * @brief Implements the HdelCommand class for handling the Redis HDEL command.
 *
 * This file contains the implementation details for the `HdelCommand`,
 * including its `execute` method which deletes fields from a hash in the `RedisDatabase`.
 */

#include "../../include/commands/HdelCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string HdelCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    long long deletedFieldsCount = 0;

    for (size_t i = 2; i < tokens.size(); ++i)
    {
        const std::string& field = tokens[i];
        if (db.hdel(key, field))
            ++deletedFieldsCount;
    }

    return RedisReplyFormatter::INTEGER(deletedFieldsCount);
}