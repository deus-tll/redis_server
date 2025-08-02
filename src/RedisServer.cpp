/**
 * @file RedisServer.cpp
 * @brief Implements the RedisServer class, handling server operations, client connections, and persistence.
 *
 * This file contains the implementation details for the RedisServer Singleton,
 * including socket setup, the main client acceptance loop, multi-threading for
 * client handling, graceful shutdown procedures, and management of the
 * background database persistence thread.
 */

#include "../include/RedisServer.h"
#include "../include/RedisCommandHandler.h"
#include "../include/RedisDatabase.h"
#include "../include/RedisConfig.h"

#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <vector>
#include <thread>
#include <cstring>
#include <signal.h>
#include <cerrno>
#include <algorithm>

RedisServer::RedisServer()
    : port(0),
      server_socket(-1),
      running(true), // Server starts with running flag true, adjusted by init/shutdown
      dump_interval_seconds(0),
      max_listen_backlog(0),
      initialized_config(false),
      running_persistence_thread(false)
{
    // Set up signal handler when the singleton instance is created.
    setupSignalHandler();
}

RedisServer::~RedisServer()
{
    // Ensure all cleanup is done if the server was still considered 'running' when destroyed.
    // This handles cases where run() might not have been called, or if it finished abruptly.
    if (running)
    {
        shutdown();
    }
}

RedisServer &RedisServer::getInstance()
{
    static RedisServer instance;
    return instance;
}

void RedisServer::init(int port, const std::string &rdb_filename, uint16_t dump_interval_seconds, int max_listen_backlog)
{
    // Atomically set `initialized_config` to true and check its previous value.
    // This ensures `init()` is called only once to prevent re-initialization issues.
    if (this->initialized_config.exchange(true))
    {
        std::cerr << "Warning: RedisServer::init() called more than once. Ignoring subsequent calls.\n";
        return;
    }

    this->port = port;
    this->rdb_filename = rdb_filename;
    this->dump_interval_seconds = dump_interval_seconds;
    this->max_listen_backlog = max_listen_backlog;

    uint16_t purge_interval_seconds = RedisConfig::getInstance().getPurgeIntervalSeconds();
    RedisDatabase::getInstance().init(purge_interval_seconds);

    databaseLoad(
        std::string("Database loaded from " + this->rdb_filename + "\n"),
        std::string("No dump found or load failed; starting with an empty database.\n")
    );

    startPersistenceThread();
}

void signalHandler(int signum)
{
    std::cout << "\nCaught signal " << signum << ", initiating graceful shutdown...\n";
    RedisServer::getInstance().shutdown();
}

void RedisServer::setupSignalHandler()
{
    // Register the custom signal handler for SIGINT (Ctrl+C).
    signal(SIGINT, signalHandler);
}

void RedisServer::databaseDump(const std::string& successText, const std::string& errorText)
{
    if (RedisDatabase::getInstance().dump(rdb_filename))
        std::cout << successText;
    else
        std::cerr << errorText << std::endl;
}

void RedisServer::databaseLoad(const std::string& successText, const std::string& errorText)
{
    if (RedisDatabase::getInstance().load(rdb_filename))
        std::cout << successText;
    else
        std::cerr << errorText << std::endl;
}

void RedisServer::startPersistenceThread()
{
    // Prevent starting the thread if it's already running.
    if (persistence_thread.joinable())
    {
        std::cerr << "Warning: Persistence thread already running. Not starting again.\n";
        return;
    }

    if (dump_interval_seconds == 0) {
        std::cout << "Automatic dumping is disabled (dump_interval_seconds is 0).\n";
        return;
    }

    // Set atomic flag to true to signal the thread to run.
    running_persistence_thread = true;

    // Create and run the persistence thread.
    // The lambda captures 'this' to access member variables (e.g., rdb_filename, mutex, cv).
    persistence_thread = std::thread([this]()
    {
        while (running_persistence_thread) {
            std::unique_lock<std::mutex> lock(persistence_mutex);

            // Wait for the specified interval or until shutdown is signaled.
            persistence_cv.wait_for(
                lock, 
                std::chrono::seconds(dump_interval_seconds), 
                [this]{ return !running_persistence_thread; }
            );
            
            // Re-check the shutdown flag after waking up to ensure shutdown was not requested during sleep.
            if (!running_persistence_thread)
                break;

            lock.unlock();

            databaseDump(
                "Database dumped to " + rdb_filename + "\n",
                "Error dumping database"
            );
        }

        std::cout << "Persistence thread stopped.\n"; 
    });
}

void RedisServer::stopPersistenceThread()
{
    // Signal the persistence thread to stop its loop.
    running_persistence_thread = false;

    // Notify the condition variable to wake up the waiting persistence thread.
    persistence_cv.notify_one();

    // Wait for the persistence thread to finish its execution.
    if (persistence_thread.joinable())
        persistence_thread.join();
}

void RedisServer::shutdown()
{
    // Signal the main server 'run()' loop to terminate.
    running = false;

    // Stop and join the persistence thread before main server components are closed.
    stopPersistenceThread();

    // Close the server listening socket to unblock any pending accept() calls.
    if (server_socket != -1)
    {
        close(server_socket);
        server_socket = -1; // Invalidate the socket file descriptor.
    }
}

void RedisServer::run()
{
    // Verify that the server configuration has been initialized.
    if (!initialized_config)
    {
        std::cerr << "Error: RedisServer::run() called before RedisServer::init(). Please initialize the server first.\n";
        return;
    }

    // 1. Create a socket: AF_INET for IPv4, SOCK_STREAM for TCP.
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0)
    {
        std::cerr << "Error creating server socket" << std::endl;
        return;
    }

    // 2. Set socket options: SO_REUSEADDR allows immediate reuse of port after server shutdown.
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
    {
        std::cerr << "Error setting socket options" << std::endl;
        close(server_socket);
        server_socket = -1;
        return;
    }

    // 3. Bind the socket to an address and port.
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(this->port); // Convert port to network byte order
    serverAddr.sin_addr.s_addr = INADDR_ANY;  // Listen on all available network interfaces

    if (bind(server_socket, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0)
    {
        std::cerr << "Error binding server socket to port " << port << ". Is it already in use?" << std::endl;
        close(server_socket); // Clean up on error
        server_socket = -1;
        return;
    }

    // 4. Start listening for incoming client connection requests.
    if (listen(server_socket, max_listen_backlog) < 0)
    {
        std::cerr << "Error listening on server socket\n";
        close(server_socket);
        server_socket = -1;
        return;
    }

    std::cout << "Redis server listening on port " << this->port << "\n";

    std::vector<std::thread> client_threads;

    // Single command handler instance reused across all client threads.
    RedisCommandHandler cmdHandler;

    // 5. Main server loop: Continuously accept new client connections.
    while (running)
    {
        // Proactively clean up threads that have finished their execution.
        // This prevents the client_threads vector from growing indefinitely.
        client_threads.erase(
            std::remove_if(client_threads.begin(), client_threads.end(),
                [](std::thread &t)
                {
                    if (t.joinable())
                        {
                            t.join(); // Blocks briefly if thread is still finishing, then reclaims resources.
                            return true; // Mark for removal if successfully joined.
                        }
                    return false; // Keep if not joinable (e.g., still active or invalid).
                }),
            client_threads.end()
        );

        // Attempt to accept a new client connection. This call blocks until a client connects.
        int client_socket = accept(server_socket, nullptr, nullptr);

        if (client_socket < 0)
        {
            // Handle errors from accept().
            // If 'running' is false (server is shutting down), an error might be expected (e.g., EINTR).
            if (running)
            {
                // EINTR indicates the call was interrupted by a signal (e.g., SIGINT), which is normal during shutdown.
                if (errno == EINTR)
                {
                    continue; // Re-enter loop to check 'running' flag.
                }
                std::cerr << "Error accepting client connection: " << strerror(errno) << "\n";
            }
            break; // Exit the loop on critical error or when server is shutting down.
        }

        // 6. Handle the new client connection in a separate thread.
        // The lambda captures client_socket by value (ownership transfer) and cmdHandler by reference.
        client_threads.emplace_back([client_socket, &cmdHandler]()
        {
            char buffer[1024]; // Buffer for receiving client data.
            while (true)
            {
                // Clear the buffer before each read operation.
                memset(buffer, 0, sizeof(buffer));

                // Receive data from the client socket.
                int bytes = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
                // Client disconnected (bytes == 0) or an error occurred (bytes < 0).
                if (bytes <= 0) break;

                std::string request(buffer, bytes); // Convert received bytes to a string request.
                std::string response = cmdHandler.processCommand(request);

                send(client_socket, response.c_str(), response.size(), 0);
            }

            // Close the client socket when the client handler loop terminates.
            close(client_socket);
        });
    }

    // 7. Join any remaining client threads before the server fully exits.
    // This ensures all client handlers complete their work, typically only for
    // threads that were still active or just finished at the moment of shutdown signal.
    for (auto &t : client_threads)
    {
        if (t.joinable())
            t.join();
    }

    // Perform a final database dump at shutdown.
    databaseDump(
        "Database dumped to " + rdb_filename + " during shutdown.\n",
        "Error dumping database during shutdown."
    );

    std::cout << "Server shutdown complete!\n";
}