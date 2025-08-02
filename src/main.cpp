/**
 * @file main.cpp
 * @brief Entry point and initial configuration handler for the Redis-compatible server.
 *
 * This file sets up the server's environment, processes command-line arguments,
 * loads the configuration from `redis_config.conf`, initializes the RedisServer
 * instance, and starts its main operational loop.
 */

#include "../include/RedisServer.h"
#include "../include/RedisConfig.h"

#include <iostream>
#include <string>
#include <stdexcept>

/**
 * @brief Initializes and runs the Redis-compatible server application.
 *
 * Handles server configuration loading, optional port override via command-line
 * arguments, and orchestrates the server's lifecycle until graceful shutdown.
 *
 * @param argc The number of command-line arguments.
 * @param argv An array of C-style strings representing the command-line arguments.
 * Optionally expects a single argument: the port number to listen on.
 * @return 0 if the server terminates successfully, a non-zero value otherwise.
 */
int main(int argc, char* argv[]) {
    RedisConfig& config = RedisConfig::getInstance();
    config.load(RedisConfig::DEFAULT_CONFIG_FILENAME);

    int port = config.getPort();

    if (argc >= 2)
    {
        try
        {
            int arg_port = std::stoi(argv[1]);
            if (arg_port > 0 && arg_port <= 65535)
                port = arg_port;
            else
                std::cerr << "Error: Port number '"
                          << argv[1]
                          << "' is out of valid range (1-65535). Using config/default port "
                          << port
                          << ".\n";
        }
        catch(const std::invalid_argument& e)
        {
            std::cerr << "Error: Invalid port number '" << argv[1] << "'. Using config/default port " << port << ".\n";
        }
        catch (const std::out_of_range& e)
        {
            std::cerr << "Error: Port number '" << argv[1] << "' out of range. Using config/default port " << port << ".\n";
        }
        
    }

    RedisServer& server = RedisServer::getInstance();

    server.init(
        port,
        config.getRdbFilename(),
        config.getDumpIntervalSeconds(),
        config.getMaxListenBacklog()
    );

    // The server's main loop blocks until a graceful shutdown is initiated (e.g., via SIGINT).
    server.run();

    return 0;
}