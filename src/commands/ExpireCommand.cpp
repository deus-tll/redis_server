/**
 * @file ExpireCommand.cpp
 * @brief Implements the ExpireCommand class for handling the Redis EXPIRE command.
 *
 * This file contains the implementation details for the `ExpireCommand`,
 * including its `execute` method which sets an expiration time on a key
 * in the `RedisDatabase`.
 */

#include "../../include/commands/ExpireCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string ExpireCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    int seconds;

    try
    {
        seconds = std::stoi(tokens[2]);
    }
    catch (const std::invalid_argument& e)
    {
        return RedisReplyFormatter::VALUE_IS_NOT_INTEGER_OR_OUT_OF_RANGE_ERROR();
    }
    catch (const std::out_of_range& e)
    {
        return RedisReplyFormatter::VALUE_IS_NOT_INTEGER_OR_OUT_OF_RANGE_ERROR();
    }

    bool success = db.expire(key, seconds);

    return RedisReplyFormatter::INTEGER(success ? 1 : 0);
}