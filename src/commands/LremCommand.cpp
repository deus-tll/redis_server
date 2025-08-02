/**
 * @file LremCommand.cpp
 * @brief Implements the LremCommand class for handling the Redis LREM command.
 *
 * This file contains the implementation details for the `LremCommand`,
 * including its `execute` method which removes elements from a list
 * in the `RedisDatabase`.
 */

#include "../../include/commands/LremCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string LremCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    long long count;
    const std::string& value = tokens[3];
    
    try
    {
        count = std::stoll(tokens[2]);
    }
    catch (const std::invalid_argument& e)
    {
        return RedisReplyFormatter::VALUE_IS_NOT_INTEGER_OR_OUT_OF_RANGE_ERROR();
    }
    catch (const std::out_of_range& e)
    {
        return RedisReplyFormatter::VALUE_IS_NOT_INTEGER_OR_OUT_OF_RANGE_ERROR();
    }

    long long removed = db.lrem(key, count, value);

    return RedisReplyFormatter::INTEGER(removed);
}