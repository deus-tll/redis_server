/**
 * @file PingCommand.cpp
 * @brief Implements the PingCommand class for handling the Redis PING command.
 *
 * This file contains the implementation details for the `PingCommand`,
 * including its `execute` method which returns a simple "PONG" response.
 */

#include "../../include/commands/PingCommand.h"
#include "../../include/utils/RedisReplyFormatter.h"

std::string PingCommand::execute(const std::vector<std::string>& /*tokens*/, RedisDatabase& /*db*/)
{
    return RedisReplyFormatter::PONG();
}