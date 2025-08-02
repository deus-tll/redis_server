/**
 * @file RedisReplyFormatter.cpp
 * @brief Implements functions for formatting Redis RESP (REdis Serialization Protocol) replies.
 *
 * This file contains the definitions for generating various types of RESP
 * responses, including success messages, data replies (strings, arrays, integers),
 * and standardized error messages.
 */

#include "../../include/utils/RedisReplyFormatter.h"

#include <sstream>

namespace RedisReplyFormatter
{
    const std::string OK() { return "+OK\r\n"; }
    const std::string PONG() { return "+PONG\r\n"; }

    const std::string NIL_BULK_STRING()
    { 
        return "$-1\r\n"; 
    }
    std::string BULK_STRING(const std::string& value)
    {
        return "$" + std::to_string(value.length()) + "\r\n" + value + "\r\n";
    }
    std::string MULTI_BULK_ARRAY(const std::vector<std::string>& elements)
    {
        if (elements.empty()) {
            return EMPTY_MULTI_BULK();
        }

        std::ostringstream oss;
        oss << "*" << elements.size() << "\r\n"; // Add array header

        for (const auto& element : elements) {
            oss << BULK_STRING(element); // Add each element as a bulk string
        }
        return oss.str();
    }
    const std::string EMPTY_MULTI_BULK()
    {
        return "*0\r\n"; 
    }
    std::string INTEGER(long long value)
    {
        return ":" + std::to_string(value) + "\r\n";
    }
    const std::string SIMPLE_STRING(const std::string& value)
    {
        return "+" + value + "\r\n";
    }

    const std::string WRONG_NUMBER_OF_ARGUMENTS_ERROR()
    {
        return "-ERR wrong number of arguments for command\r\n";
    }
    const std::string WRONGTYPE_ERROR()
    {
        return "-WRONGTYPE Operation against a key holding the wrong kind of value\r\n";
    }
    const std::string NO_SUCH_KEY_ERROR()
    {
        return "-ERR no such key\r\n";
    }
    const std::string VALUE_IS_NOT_INTEGER_OR_OUT_OF_RANGE_ERROR()
    {
        return "-ERR value is not an integer or out of range\r\n";
    }
    const std::string INDEX_OUT_OF_RANGE_ERROR()
    {
        return "-ERR index out of range\r\n";
    }
    const std::string UNKNOWN_COMMAND(const std::string& cmd)
    {
        return "-ERR unknown command '" + cmd + "'\r\n";
    }
    const std::string SYNTAX_ERROR()
    {
        return "-ERR syntax error\r\n";
    }
    const std::string UNKNOWN_ERROR(const std::string& cmd)
    {
        return "-ERR unknown error\r\n";
    }
}