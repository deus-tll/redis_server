/**
 * @file RedisConfig.cpp
 * @brief Implements the RedisConfig class for server configuration management.
 *
 * This file provides the implementation details for the RedisConfig Singleton,
 * including loading settings from a file, parsing lines, trimming whitespace,
 * and retrieving specific configuration values with appropriate error handling
 * and default fallback mechanisms.
 */

#include "../include/RedisConfig.h"

#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>
#include <stdexcept>

/**
 * @brief Helper function to trim whitespace from both ends of a string.
 *
 * Removes leading and trailing whitespace characters (space, tab, newline,
 * carriage return, form feed, vertical tab) from the input string.
 *
 * @param str The string to trim.
 * @return The trimmed string.
 */
static std::string trim(const std::string& str)
{
    size_t first = str.find_first_not_of(" \t\n\r\f\v");
    if (first == std::string::npos)
        return str; // String consists entirely of whitespace

    size_t last = str.find_last_not_of(" \t\n\r\f\v");

    return str.substr(first, (last - first + 1));
}

RedisConfig::RedisConfig()
    : default_port(6379),
      default_rdb_filename("redis_dump.rdb"),
      default_dump_interval_seconds(300),
      default_max_listen_backlog(128),
      default_purge_interval_seconds(15)
{}

RedisConfig& RedisConfig::getInstance()
{
    static RedisConfig instance;
    return instance;
}

bool RedisConfig::load(const std::string& filepath)
{
    std::ifstream file(filepath);

    if (!file.is_open())
    {
        std::cerr << "Warning: Could not open config file: " << filepath << ". Using default settings.\n";

        config_map.clear();

        return false;
    }

    std::string line;
    while (std::getline(file, line))
    {
        line = trim(line);
        if (line.empty() || line[0] == '#' || line[0] == ';')
            continue;

        size_t delimiterPos = line.find('=');
        if (delimiterPos == std::string::npos)
        {
            std::cerr << "Warning: Skipping malformed config line: " << line << "\n";
            continue;
        }

        std::string key = trim(line.substr(0, delimiterPos));
        std::string value = trim(line.substr(delimiterPos + 1));

        config_map[key] = value;
    }
    
    std::cout << "Configuration loaded from " << filepath << ".\n";

    return true;
}

std::string RedisConfig::getString(const std::string& key, const std::string& default_val) const
{
    auto it = config_map.find(key);

    if (it != config_map.end())
        return it->second;

    return default_val;
}

int RedisConfig::getInt(const std::string& key, int default_val) const
{
    auto it = config_map.find(key);

    if (it != config_map.end())
    {
        try
        {
            return std::stoi(it->second);
        }
        catch(const std::exception& e)
        {
            std::cerr << "Warning: Invalid integer value for config key '"
                      << key << "': '"
                      << it->second
                      << "'. Using default: "
                      << default_val << ".\n";
        }
    }

    return default_val;
}

int RedisConfig::getPort() const
{
    return getInt("port", default_port);
}

std::string RedisConfig::getRdbFilename() const
{
    return getString("rdb_filename", default_rdb_filename); 
}

uint16_t RedisConfig::getDumpIntervalSeconds() const {
    return static_cast<uint16_t>(getInt("dump_interval_seconds", default_dump_interval_seconds));
}

int RedisConfig::getMaxListenBacklog() const {
    return getInt("max_listen_backlog", default_max_listen_backlog);
}

uint16_t RedisConfig::getPurgeIntervalSeconds() const {
    return static_cast<uint16_t>(getInt("purge_interval_seconds", default_purge_interval_seconds));
}