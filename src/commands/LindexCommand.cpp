/**
 * @file LindexCommand.cpp
 * @brief Implements the LindexCommand class for handling the Redis LINDEX command.
 *
 * This file contains the implementation details for the `LindexCommand`,
 * including its `execute` method which retrieves an element from a list by index
 * in the `RedisDatabase`.
 */

#include "../../include/commands/LindexCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string LindexCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    long long index;
    
    try
    {
        index = std::stoll(tokens[2]);
    }
    catch (const std::invalid_argument& e)
    {
        return RedisReplyFormatter::VALUE_IS_NOT_INTEGER_OR_OUT_OF_RANGE_ERROR();
    }
    catch (const std::out_of_range& e)
    {
        return RedisReplyFormatter::VALUE_IS_NOT_INTEGER_OR_OUT_OF_RANGE_ERROR();
    }

    std::string out_value;

    if (db.lindex(key, index, out_value))
        return RedisReplyFormatter::BULK_STRING(out_value);
    
    return RedisReplyFormatter::NIL_BULK_STRING();
}