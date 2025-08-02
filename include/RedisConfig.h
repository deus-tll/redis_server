/**
 * @file RedisConfig.h
 * @brief Defines the RedisConfig class for managing server configuration settings.
 *
 * This header declares the RedisConfig class, implemented as a Singleton,
 * responsible for loading configuration from a file and providing access
 * to various server settings such as port, RDB filename, dump interval,
 * and listen backlog.
 */

#ifndef REDIS_CONFIG_H
#define REDIS_CONFIG_H

#include <string>
#include <unordered_map>
#include <cstdint>

/**
 * @class RedisConfig
 * @brief Manages server configuration settings, implemented as a Singleton.
 *
 * The RedisConfig class provides a centralized mechanism to load and access
 * various configuration parameters for the Redis-compatible server.
 * It reads settings from a specified file (defaulting to `redis_config.conf`)
 * and provides default values if a setting is not found or is invalid.
 * This class uses the Singleton pattern to ensure only one instance of the
 * configuration manager exists throughout the application.
 */
class RedisConfig
{
public:
    /**
     * @brief Get the single instance of the RedisConfig class (Singleton pattern).
     * @return A reference to the RedisConfig instance.
     */
    static RedisConfig& getInstance();

    /**
     * @brief Loads configuration settings from the specified file.
     *
     * Parses the configuration file, expecting key-value pairs (e.g., `port = 6379`).
     * Lines starting with `#` or `;` are treated as comments.
     * If the file cannot be opened, default settings will be used.
     *
     * @param filepath The path to the configuration file to load.
     * @return `true` if the file was successfully opened and parsed, `false` otherwise.
     */
    bool load(const std::string& filepath);

    /**
     * @brief Gets the configured server port number.
     * @return The port number. Defaults to `default_port` if not found or invalid in config.
     */
    int getPort() const;

    /**
     * @brief Gets the configured Redis RDB filename for persistence.
     * @return The Redis RDB filename. Defaults to `default_rdb_filename` if not found in config.
     */
    std::string getRdbFilename() const;

    /**
     * @brief Gets the configured interval in seconds for automatic Redis RDB dumps (snapshots).
     * @return The dump interval in seconds. Defaults to `default_dump_interval_seconds` if not found or invalid in config.
     */
    uint16_t getDumpIntervalSeconds() const;

    /**
     * @brief Gets the configured maximum number of pending connections (listen backlog).
     * @return The maximum listen backlog value. Defaults to `default_max_listen_backlog` if not found or invalid in config.
     */
    int getMaxListenBacklog() const;

    /**
     * @brief Gets the configured interval in seconds for background key purging.
     * @return The purge interval in seconds. Defaults to `default_purge_interval_seconds` if not found or invalid in config.
     */
    uint16_t getPurgeIntervalSeconds() const;

    /**
     * @brief The default filename for the Redis configuration file.
     * This constant is used when no specific file path is provided (e.g., in main.cpp).
     */
    static constexpr const char* DEFAULT_CONFIG_FILENAME = "redis_config.conf";

private:
    /**
     * @brief Private constructor for the Singleton pattern.
     * Initializes default configuration values.
     */
    RedisConfig();

    // Delete copy constructor, copy assignment operator, move constructor, and move assignment operator
    // to enforce Singleton property and prevent unintended copying/moving.
    RedisConfig(const RedisConfig&) = delete;
    RedisConfig& operator=(const RedisConfig&) = delete;
    RedisConfig(RedisConfig&&) = delete;
    RedisConfig& operator=(RedisConfig&&) = delete;

    std::unordered_map<std::string, std::string> config_map; ///< @brief Stores the loaded configuration as key-value pairs.

    const int default_port;                        ///< @brief Default port number (6379).
    const std::string default_rdb_filename;        ///< @brief Default RDB filename ("redis_dump.rdb").
    const uint16_t default_dump_interval_seconds;  ///< @brief Default interval for automatic database dumps (300 seconds).
    const int default_max_listen_backlog;          ///< @brief Default maximum number of pending connections (128).
    const uint16_t default_purge_interval_seconds; ///< @brief Default interval for background key purging (15 seconds).

    /**
     * @brief Helper method to retrieve a string value from the config map.
     * @param key The configuration key.
     * @param default_val The default value to return if the key is not found.
     * @return The configured string value or the default value.
     */
    std::string getString(const std::string& key, const std::string& default_val) const;

    /**
     * @brief Helper method to retrieve an integer value from the config map.
     * @param key The configuration key.
     * @param default_val The default value to return if the key is not found or conversion fails.
     * @return The configured integer value or the default value.
     * @warning Logs a warning message to `std::cerr` if the value is found but cannot be converted to an integer.
     */
    int getInt(const std::string& key, int default_val) const;
};

#endif