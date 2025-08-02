/**
 * @file RedisCommandHandler.h
 * @brief Defines the RedisCommandHandler class for processing client commands.
 *
 * This header declares the RedisCommandHandler class, responsible for parsing
 * incoming client command strings, normalizing command names, creating
 * appropriate command objects using a factory, and executing them against
 * the RedisDatabase. It handles command argument validation and error responses.
 */

#ifndef REDIS_COMMAND_HANDLER_H
#define REDIS_COMMAND_HANDLER_H

#include <string>

/**
 * @class RedisCommandHandler
 * @brief Processes incoming Redis commands from clients.
 *
 * This class acts as the central dispatcher for client requests. It parses
 * raw command strings, validates arguments, and delegates execution to
 * specific command implementations.
 */
class RedisCommandHandler
{
public:
    /**
     * @brief Constructs a RedisCommandHandler instance.
     * This constructor performs no specific initialization as the class is stateless.
     */
    RedisCommandHandler();

    /**
     * @brief Processes a raw Redis command line string received from a client.
     *
     * This method parses the command, normalizes its name, validates the number
     * of arguments, and executes the corresponding command logic. It returns
     * a RESP-formatted string representing the command's reply or an error.
     *
     * @param commandLine The raw command string received from the client (e.g., "SET mykey myvalue").
     * @return A RESP-formatted string representing the server's reply (e.g., "+OK\r\n", "-ERR ...\r\n", "$N\r\nvalue\r\n", etc.).
     */
    std::string processCommand(const std::string& commandLine);
};

#endif