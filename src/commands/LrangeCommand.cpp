/**
 * @file LrangeCommand.cpp
 * @brief Implements the LrangeCommand class for handling the Redis LRANGE command.
 *
 * This file contains the implementation details for the `LrangeCommand`,
 * including its `execute` method which retrieves a range of elements from a list
 * in the `RedisDatabase`.
 */

#include "../../include/commands/LrangeCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string LrangeCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    long long start_index;
    long long stop_index;

    try
    {
        start_index = std::stoll(tokens[2]);
        stop_index = std::stoll(tokens[3]);
    }
    catch(const std::invalid_argument& e)
    {
        return RedisReplyFormatter::VALUE_IS_NOT_INTEGER_OR_OUT_OF_RANGE_ERROR();
    }
    catch (const std::out_of_range& e)
    {
        return RedisReplyFormatter::VALUE_IS_NOT_INTEGER_OR_OUT_OF_RANGE_ERROR();
    }
    
    auto elements = db.lrange(key, start_index, stop_index);
    return RedisReplyFormatter::MULTI_BULK_ARRAY(elements);
}