/**
 * @file RedisCommandHandler.cpp
 * @brief Implements the RedisCommandHandler class for processing client commands.
 *
 * This file provides the implementation for parsing, validating, and executing
 * Redis commands received from clients. It leverages the Command Pattern
 * and Factory Method Pattern for extensible command handling.
 */

#include "../include/RedisCommandHandler.h"
#include "../include/RedisDatabase.h"
#include "../include/RespParser.h"
#include "../include/factories/CommandFactory.h"
#include "../include/interfaces/IRedisCommand.h"
#include "../include/utils/RedisReplyFormatter.h"
#include "../include/exceptions/RedisWrongTypeException.h"

#include <iostream>
#include <algorithm>
#include <functional>
#include <map>
#include <memory>

RedisCommandHandler::RedisCommandHandler() {};

std::string RedisCommandHandler::processCommand(const std::string &commandLine)
{
    // 1. Parse the raw command line string using the RESP protocol parser.
    auto tokens = parseRespCommand(commandLine);
    if (tokens.empty())
        return "-ERR Empty or invalid command format\r\n";

    // 2. Normalize the command name: Convert the first token (command name) to uppercase
    // to ensure case-insensitivity, similar to actual Redis.
    std::string cmd = tokens[0];
    std::transform(cmd.begin(), cmd.end(), cmd.begin(), ::toupper);

    // 3. Obtain the singleton instance of RedisDatabase.
    // All command executions will operate on this single database instance.
    RedisDatabase &db = RedisDatabase::getInstance();

    // 4. Create a command object using the CommandFactory.
    // The factory abstracts the creation of concrete command implementations (e.g., PingCommand, SetCommand).
    // It returns a std::unique_ptr for automatic memory management of the command object.
    std::unique_ptr<IRedisCommand> command = CommandFactory::getInstance().createCommand(cmd);

    // 5. Execute the command or return an error for unknown commands.
    if (command)
    {
        // Retrieve argument specification for the command to validate input.
        CommandArgumentSpec spec = command->getArgumentSpec();

        // Validate the number of arguments against the command's specification.
        if (tokens.size() < spec.minTokens || (spec.maxTokens && tokens.size() > *spec.maxTokens))
            return RedisReplyFormatter::WRONG_NUMBER_OF_ARGUMENTS_ERROR();

        try
        {
            // Execute the command and return its RESP-formatted result.
            return command->execute(tokens, db);
        } catch (const RedisWrongTypeException& e) {
            return RedisReplyFormatter::WRONGTYPE_ERROR();
        }
    }
    else
        return RedisReplyFormatter::UNKNOWN_COMMAND(cmd);
}