/**
 * @file RespParser.h
 * @brief Declares utility functions for parsing Redis Serialization Protocol (RESP) messages.
 *
 * This file provides the declaration for `parseRespCommand`, a function designed
 * to convert a raw RESP-formatted string (typically an Array of Bulk Strings)
 * or a simple command-line string into a vector of string tokens.
 */

#ifndef RESP_PARSER_H
#define RESP_PARSER_H

#include <string>
#include <vector>

/**
 * @brief Parses a RESP-formatted command string or a simple command line into a vector of tokens.
 *
 * This function handles two primary input formats:
 * 1. RESP Array format (e.g., "*2\\r\\n$4\\r\\nPING\\r\\n$4\\r\\nTEST\\r\\n").
 * 2. Simple command line format (e.g., "PING" or "SET mykey \"my value\"").
 * For simple command lines, it tokenizes by spaces, supporting quoted strings.
 *
 * @param input The raw input string from the client.
 * @return A `std::vector<std::string>` where each string is a token from the command.
 * Returns an empty vector if the input is empty or malformed.
 */
std::vector<std::string> parseRespCommand(const std::string &input);

#endif