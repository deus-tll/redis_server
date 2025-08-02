/**
 * @file RedisServer.h
 * @brief Defines the RedisServer class, which manages the core functionalities of the Redis-compatible server.
 *
 * This file declares the RedisServer class, implemented as a Singleton.
 * It is responsible for setting up the server socket, listening for incoming client connections,
 * managing client threads, handling graceful shutdown, and orchestrating background
 * database persistence (dumping data to an RDB file).
 */

#ifndef REDIS_SERVER_H
#define REDIS_SERVER_H

#include <string>
#include <atomic>
#include <thread>
#include <cstdint>
#include <mutex>
#include <condition_variable>

/**
 * @brief Global signal handler function for graceful server shutdown.
 *
 * This function is registered to handle signals like SIGINT (Ctrl+C).
 * When triggered, it calls the `shutdown()` method of the RedisServer Singleton
 * to initiate a controlled termination of the server.
 *
 * @param signum The signal number caught (e.g., SIGINT).
 */
void signalHandler(int signum);

/**
 * @class RedisServer
 * @brief Implements the core Redis-compatible server functionalities as a Singleton.
 *
 * This class handles server setup, client connection management, background
 * persistence, and graceful shutdown. It is designed as a Singleton to ensure
 * a single instance of the server is running.
 */
class RedisServer {
public:
    /**
     * @brief Gets the single instance of the RedisServer class (Singleton pattern).
     * @return A reference to the RedisServer instance.
     */
    static RedisServer& getInstance();

    /**
     * @brief Initializes the RedisServer instance with configuration parameters.
     *
     * This method must be called exactly once after the RedisServer singleton
     * has been retrieved. It configures the server port, RDB filename,
     * dump interval, listen backlog, and initializes the RedisDatabase instance.
     * It also initiates the background persistence thread.
     *
     * @param port The port number on which the server will listen for incoming connections.
     * @param rdb_filename The filename for the Redis Database (RDB) persistence file.
     * @param dump_interval_seconds The interval in seconds at which the database should be
     * automatically dumped to disk. A value of 0 disables auto-dumping.
     * @param max_listen_backlog The maximum length of the queue of pending connections for the listen socket.
     */
    void init(int port, const std::string& rdb_filename, uint16_t dump_interval_seconds, int max_listen_backlog);

    /**
     * @brief Starts the main server loop, accepting incoming client connections.
     *
     * This method sets up the server socket, binds it to the specified port,
     * and enters an infinite loop to accept new client connections. Each client
     * connection is handled in a separate thread. This method also includes
     * logic for periodically cleaning up finished client threads.
     * The loop runs until the `running` flag is set to false (e.g., by `shutdown()`).
     */
    void run();

    /**
     * @brief Initiates a graceful shutdown of the RedisServer.
     *
     * This method sets the `running` flag to false to stop the main acceptance loop,
     * stops and joins the background persistence thread, closes the server socket,
     * and performs a final database dump before signaling full shutdown completion.
     */
    void shutdown();

private:
    /**
     * @brief Private constructor to enforce the Singleton pattern.
     * Initializes member variables with default or uninitialized values and sets up the signal handler.
     */
    RedisServer();

    /**
     * @brief Private destructor for the RedisServer, called automatically at program exit for a Meyers Singleton.
     * Ensures all necessary cleanup (like joining threads) is performed even if shutdown was abrupt.
     */
    ~RedisServer();

    // Delete copy constructor, copy assignment operator, move constructor, and move assignment operator
    // to enforce Singleton property and prevent unintended copying/moving.
    RedisServer(const RedisServer&) = delete;
    RedisServer& operator=(const RedisServer&) = delete;
    RedisServer(RedisServer&&) = delete;
    RedisServer& operator=(RedisServer&&) = delete;

    int port;                  ///< @brief The port number on which the server is listening.
    int server_socket;         ///< @brief The file descriptor for the server's listening socket.
    std::atomic<bool> running; ///< @brief Atomic flag indicating if the main server loop should continue running.

    std::string rdb_filename;             ///< @brief The filename for the Redis Database (RDB) persistence.
    uint16_t dump_interval_seconds;       ///< @brief The interval in seconds for automatic database dumping.
    int max_listen_backlog;               ///< @brief The maximum length of the queue of pending connections for the listen socket.
    std::atomic<bool> initialized_config; ///< @brief Atomic flag ensuring RedisServer::init() is called only once.

    std::thread persistence_thread;               ///< @brief The background thread responsible for periodic database dumping.
    std::atomic<bool> running_persistence_thread; ///< @brief Atomic flag controlling the persistence thread's loop.

    std::mutex persistence_mutex;           ///< @brief Mutex for synchronizing access to persistence-related shared data.
    std::condition_variable persistence_cv; ///< @brief Condition variable for signaling the persistence thread to wake up or stop.

    /**
     * @brief Starts the background thread for automatic database persistence (dumping).
     * The thread periodically saves the database to the specified RDB file based on `dump_interval_seconds`.
     * If `dump_interval_seconds` is 0, automatic dumping is disabled.
     */
    void startPersistenceThread();

    /**
     * @brief Signals the background persistence thread to stop and waits for its completion.
     * Ensures proper cleanup and joining of the persistence thread during server shutdown.
     */
    void stopPersistenceThread();

    /**
     * @brief Sets up the signal handler for graceful server shutdown.
     * Registers `signalHandler` to catch signals like SIGINT (Ctrl+C).
     */
    void setupSignalHandler();

    /**
     * @brief Performs a database dump and prints corresponding success or error messages.
     * This is a helper method to centralize database dumping logic.
     *
     * @param successText The message to print to standard output on successful dump.
     * @param errorText The message to print to standard error on dump failure.
     */
    void databaseDump(const std::string& successText, const std::string& errorText);

    /**
     * @brief Loads the database from the RDB file and prints corresponding success or error messages.
     * This is a helper method to centralize database loading logic.
     *
     * @param successText The message to print to standard output on successful load.
     * @param errorText The message to print to standard error on load failure.
     */
    void databaseLoad(const std::string& successText, const std::string& errorText);
};

#endif