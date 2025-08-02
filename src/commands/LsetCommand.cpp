/**
 * @file LsetCommand.cpp
 * @brief Implements the LsetCommand class for handling the Redis LSET command.
 *
 * This file contains the implementation details for the `LsetCommand`,
 * including its `execute` method which sets a list element by index
 * in the `RedisDatabase`.
 */

#include "../../include/commands/LsetCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string LsetCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& db)
{
    const std::string& key = tokens[1];
    long long index;
    const std::string& value = tokens[3];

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

    OperationStatus status = db.lset(key, index, value);
    
    switch (status) {
        case OperationStatus::OK:
            return RedisReplyFormatter::OK();
        case OperationStatus::KEY_NOT_FOUND:
            return RedisReplyFormatter::NO_SUCH_KEY_ERROR();
        case OperationStatus::INDEX_OUT_OF_RANGE:
            return RedisReplyFormatter::INDEX_OUT_OF_RANGE_ERROR();
        default:
            return RedisReplyFormatter::UNKNOWN_ERROR("Unknown internal error");
    }
}