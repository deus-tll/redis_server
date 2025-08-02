/**
 * @file RedisReplyFormatter.h
 * @brief Defines a utility namespace for formatting Redis RESP (REdis Serialization Protocol) replies.
 *
 * This file provides a collection of static functions to generate standardized
 * RESP formatted strings for various Redis responses, including simple strings,
 * bulk strings, multi-bulk arrays, integers, and error messages.
 */

#ifndef REDIS_REPLY_FORMATTER_H
#define REDIS_REPLY_FORMATTER_H

#include <string>
#include <vector>

/**
 * @namespace RedisReplyFormatter
 * @brief Provides static methods to format responses according to the Redis Serialization Protocol (RESP).
 *
 * This namespace encapsulates all logic for generating RESP-compliant replies,
 * ensuring consistency in communication with Redis clients.
 */
namespace RedisReplyFormatter
{
    // --- Success Replies ---
    /**
     * @brief Returns the RESP "+OK\r\n" simple string.
     */
    const std::string OK();
    
    /**
     * @brief Returns the RESP "+PONG\r\n" simple string.
     */
    const std::string PONG();

    // --- Data Replies ---
    /**
     * @brief Returns the RESP "$-1\r\n" null bulk string.
     */
    const std::string NIL_BULK_STRING();
    
    /**
     * @brief Formats a string into a RESP Bulk String.
     * @param value The string to be formatted.
     * @return The RESP formatted bulk string.
     */
    std::string BULK_STRING(const std::string& value);
    
    /**
     * @brief Formats a vector of strings into a RESP Multi-Bulk Array.
     * @param elements A vector of strings to be included in the array.
     * @return The RESP formatted multi-bulk array.
     */
    std::string MULTI_BULK_ARRAY(const std::vector<std::string>& elements);
    
    /**
     * @brief Returns the RESP "*0\r\n" empty multi-bulk array.
     */
    const std::string EMPTY_MULTI_BULK();
    
    /**
     * @brief Formats a long long into a RESP Integer reply.
     * @param value The integer value to be formatted.
     * @return The RESP formatted integer string.
     */
    std::string INTEGER(long long value);
    
    /**
     * @brief Formats a string into a RESP Simple String.
     * @param value The string to be formatted.
     * @return The RESP formatted simple string.
     */
    const std::string SIMPLE_STRING(const std::string& value);

    // --- Error Replies ---
    /**
     * @brief Returns the RESP error for incorrect argument count.
     * @return The RESP formatted error string.
     */
    const std::string WRONG_NUMBER_OF_ARGUMENTS_ERROR();
    
    /**
     * @brief Returns the RESP error for operation on wrong key type.
     * @return The RESP formatted error string.
     */
    const std::string WRONGTYPE_ERROR();
    
    /**
     * @brief Returns the RESP error for a key that does not exist.
     * @return The RESP formatted error string.
     */
    const std::string NO_SUCH_KEY_ERROR();
    
    /**
     * @brief Returns the RESP error for non-integer or out-of-range value.
     * @return The RESP formatted error string.
     */
    const std::string VALUE_IS_NOT_INTEGER_OR_OUT_OF_RANGE_ERROR();
    
    /**
     * @brief Returns the RESP error for an index that is out of range.
     * @return The RESP formatted error string.
     */
    const std::string INDEX_OUT_OF_RANGE_ERROR();
    
    /**
     * @brief Returns the RESP error for an unknown command.
     * @param cmd The unknown command string.
     * @return The RESP formatted error string.
     */
    const std::string UNKNOWN_COMMAND(const std::string& cmd);
    
    /**
     * @brief Returns the RESP error for a syntax error.
     * @return The RESP formatted error string.
     */
    const std::string SYNTAX_ERROR();
    
    /**
     * @brief Returns a generic unknown error.
     * @param cmd The command that caused the error (can be ignored if not applicable).
     * @return The RESP formatted error string.
     */
    const std::string UNKNOWN_ERROR(const std::string& cmd);
}

#endif