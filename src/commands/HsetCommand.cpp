/**
 * @file HsetCommand.cpp
 * @brief Implements the HsetCommand class for handling the Redis HSET command.
 *
 * This file contains the implementation details for the `HsetCommand`,
 * including its `execute` method which sets a field-value pair in a hash
 * in the `RedisDatabase`.
 */

#include "../../include/commands/HsetCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string HsetCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    const std::string& field = tokens[2];
    const std::string& value = tokens[3];

    // hset returns true if the field was new, false if it was updated
    bool is_new_field = db.hset(key, field, value);

    return RedisReplyFormatter::INTEGER(is_new_field ? 1 : 0);
}