/**
 * @file CommandFactory.cpp
 * @brief Implements the CommandFactory class for creating Redis command instances.
 *
 * This file contains the implementation of the `CommandFactory` singleton,
 * including its command registration logic within the private constructor
 * and the method for dynamic command creation.
 */

#include "../include/factories/CommandFactory.h"
#include "../include/interfaces/IRedisCommand.h"
#include "../include/utils/CommandNames.h"

// Include all concrete command headers
#include "../include/commands/PingCommand.h"
#include "../include/commands/EchoCommand.h"
#include "../include/commands/FlushAllCommand.h"
#include "../include/commands/SetCommand.h"
#include "../include/commands/GetCommand.h"
#include "../include/commands/KeysCommand.h"
#include "../include/commands/TypeCommand.h"
#include "../include/commands/DelCommand.h"
#include "../include/commands/ExpireCommand.h"
#include "../include/commands/RenameCommand.h"
#include "../include/commands/LlenCommand.h"
#include "../include/commands/LrangeCommand.h"
#include "../include/commands/LpushCommand.h"
#include "../include/commands/RpushCommand.h"
#include "../include/commands/LpopCommand.h"
#include "../include/commands/RpopCommand.h"
#include "../include/commands/LremCommand.h"
#include "../include/commands/LindexCommand.h"
#include "../include/commands/LsetCommand.h"
#include "../include/commands/HsetCommand.h"
#include "../include/commands/HgetCommand.h"
#include "../include/commands/HexistsCommand.h"
#include "../include/commands/HdelCommand.h"
#include "../include/commands/HgetallCommand.h"
#include "../include/commands/HkeysCommand.h"
#include "../include/commands/HvalsCommand.h"
#include "../include/commands/HlenCommand.h"
#include "../include/commands/HmsetCommand.h"

CommandFactory& CommandFactory::getInstance()
{
    static CommandFactory instance;
    return instance;
}

// Private constructor: registers all known commands
// This constructor is called only once when getInstance() is first invoked.
CommandFactory::CommandFactory() {
    // Registering common commands
    registerCommand<FlushAllCommand>(RedisCommandNames::FLUSHALL);
    registerCommand<PingCommand>(RedisCommandNames::PING);
    registerCommand<EchoCommand>(RedisCommandNames::ECHO);
    registerCommand<KeysCommand>(RedisCommandNames::KEYS);
    registerCommand<TypeCommand>(RedisCommandNames::TYPE);
    registerCommand<DelCommand>(RedisCommandNames::DEL);
    registerCommand<DelCommand>(RedisCommandNames::UNLINK); // Alias for DEL
    registerCommand<ExpireCommand>(RedisCommandNames::EXPIRE);
    registerCommand<RenameCommand>(RedisCommandNames::RENAME);

    // Registering String commands
    registerCommand<SetCommand>(RedisCommandNames::SET);
    registerCommand<GetCommand>(RedisCommandNames::GET);
    
    // Registering List commands
    registerCommand<LlenCommand>(RedisCommandNames::LLEN);
    registerCommand<LrangeCommand>(RedisCommandNames::LRANGE);
    registerCommand<LpushCommand>(RedisCommandNames::LPUSH);
    registerCommand<RpushCommand>(RedisCommandNames::RPUSH);
    registerCommand<LpopCommand>(RedisCommandNames::LPOP);
    registerCommand<RpopCommand>(RedisCommandNames::RPOP);
    registerCommand<LremCommand>(RedisCommandNames::LREM);
    registerCommand<LindexCommand>(RedisCommandNames::LINDEX);
    registerCommand<LsetCommand>(RedisCommandNames::LSET);

    // Registering Hash commands
    registerCommand<HsetCommand>(RedisCommandNames::HSET);
    registerCommand<HgetCommand>(RedisCommandNames::HGET);
    registerCommand<HexistsCommand>(RedisCommandNames::HEXISTS);
    registerCommand<HdelCommand>(RedisCommandNames::HDEL);
    registerCommand<HgetallCommand>(RedisCommandNames::HGETALL);
    registerCommand<HkeysCommand>(RedisCommandNames::HKEYS);
    registerCommand<HvalsCommand>(RedisCommandNames::HVALS);
    registerCommand<HlenCommand>(RedisCommandNames::HLEN);
    registerCommand<HmsetCommand>(RedisCommandNames::HMSET);
}

std::unique_ptr<IRedisCommand> CommandFactory::createCommand(const std::string& commandName) const {
    auto it = commandCreators.find(commandName);

    if (it != commandCreators.end()) {
        return it->second(); // Call the stored lambda to create the command
    }

    return nullptr; // Command not found
}