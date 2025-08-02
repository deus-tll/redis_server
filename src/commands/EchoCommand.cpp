/**
 * @file EchoCommand.cpp
 * @brief Implements the EchoCommand class for handling the Redis ECHO command.
 *
 * This file contains the implementation details for the `EchoCommand`,
 * including its `execute` method which simply returns the input message.
 */

#include "../../include/commands/EchoCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string EchoCommand::execute(const std::vector<std::string>& tokens, RedisDatabase& /*db*/)
{
    std::string message = tokens[1];
    return RedisReplyFormatter::BULK_STRING(message);
}