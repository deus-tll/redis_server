/**
 * @file CommandFactory.h
 * @brief Declares the CommandFactory class, implementing a Singleton factory for Redis commands.
 *
 * This file defines the `CommandFactory` class, which is responsible for
 * creating instances of various `IRedisCommand` concrete implementations
 * based on a given command name. It uses the Singleton pattern to ensure
 * a single point of command creation and registration.
 */

#ifndef COMMAND_FACTORY_H
#define COMMAND_FACTORY_H

#include <string>
#include <string_view>
#include <functional>
#include <map>
#include <memory>

// Forward declarations to avoid circular includes.
class IRedisCommand;

/**
 * @class CommandFactory
 * @brief A Singleton factory for creating instances of `IRedisCommand`.
 *
 * This class follows the Singleton pattern, providing a centralized mechanism
 * to register and create `IRedisCommand` objects dynamically based on their string names.
 * It's crucial for mapping incoming client commands to their respective handlers.
 */
class CommandFactory
{
public:
    /**
     * @brief Gets the single instance of the CommandFactory.
     *
     * This method implements the Meyers Singleton pattern, ensuring that
     * the factory is initialized only once and is globally accessible.
     *
     * @return A reference to the single `CommandFactory` instance.
     */
    static CommandFactory& getInstance();

    /**
     * @brief Creates and returns a `std::unique_ptr` to an `IRedisCommand` instance.
     *
     * This method looks up the provided command name in its internal registry
     * and, if found, invokes the corresponding creator function to instantiate
     * the command object.
     *
     * @param commandName The string name of the Redis command (e.g., "PING", "SET").
     * @return A `std::unique_ptr` to the created command object if successful,
     * or `nullptr` if the command name is not recognized.
     */
    std::unique_ptr<IRedisCommand> createCommand(const std::string& commandName) const;

private:
    /**
     * @brief Private constructor to enforce the Singleton pattern.
     *
     * This constructor is called only once internally to initialize the single
     * instance of the factory. It's responsible for registering all known
     * Redis commands with their respective creation functions.
     */
    CommandFactory();

    /**
     * @brief Default destructor.
     *
     * Although explicitly defaulted, it's good practice to declare it for singletons
     * if any cleanup logic were ever required.
     */
    ~CommandFactory() = default;

    // Delete copy constructor, copy assignment operator, move constructor, and move assignment operator
    // to enforce Singleton property and prevent unintended copying/moving.
    CommandFactory(const CommandFactory&) = delete;
    CommandFactory& operator=(const CommandFactory&) = delete;
    CommandFactory(CommandFactory&&) = delete;
    CommandFactory& operator=(CommandFactory&&) = delete;

    /**
     * @brief Helper template method to register commands with their creators.
     *
     * This template method simplifies the registration process by automatically
     * creating a lambda function that constructs a `std::unique_ptr` to a command type `T`.
     *
     * @tparam T The concrete command class type (e.g., `PingCommand`, `SetCommand`).
     * @param name The string name of the command (e.g., "PING", "SET").
     */
    template<typename T>
    void registerCommand(std::string_view name)
    {
        commandCreators[std::string(name)] = []() {
            return std::make_unique<T>();
        };
    }

    /**
     * @brief A map storing command creation functions (lambdas).
     *
     * Each entry maps a command name (string) to a function object that, when called,
     * creates and returns a `std::unique_ptr` to an `IRedisCommand` implementation.
     */
    std::map<std::string, std::function<std::unique_ptr<IRedisCommand>()>> commandCreators;
};

#endif