/**
 * @file RespParser.cpp
 * @brief Implements the RESP (Redis Serialization Protocol) parsing logic.
 *
 * This file contains the definition of the `parseRespCommand` function,
 * which handles parsing both RESP Array messages and simplified command-line
 * inputs into a structured format (vector of strings) for further processing.
 */

#include "../include/RespParser.h"

#include <iostream>
#include <stdexcept>

std::vector<std::string> parseRespCommand(const std::string &input)
{
    std::vector<std::string> tokens;
    if (input.empty())
        return tokens;

    // If the input does not start with '*', assume it's a simple command line.
    if (input[0] != '*')
    {
        std::string currentToken;
        bool inQuote = false;
        
        for (size_t i = 0; i < input.length(); ++i) {
            char c = input[i];

            if (c == '"') {
                if (inQuote)
                { // Closing quote: end of quoted token
                    tokens.push_back(currentToken);
                    currentToken = "";
                    inQuote = false;
                }
                else
                { // Opening quote: start of quoted token
                    if (!currentToken.empty())
                    { // Push any preceding non-quoted token
                        tokens.push_back(currentToken);
                        currentToken = "";
                    }
                    inQuote = true;
                }
            }
            else if (std::isspace(c) && !inQuote)
            {
                // Outside a quote and hit a space: end of non-quoted token
                if (!currentToken.empty())
                {
                    tokens.push_back(currentToken);
                    currentToken = "";
                }
            }
            else if (c == '\r' || c == '\n')
            {
                // Handle CR/LF as end of command if not in a quote
                if (!inQuote && !currentToken.empty())
                {
                    tokens.push_back(currentToken);
                    currentToken = "";
                }
                // Don't add CR/LF to a token, just skip them
            }
            else
            {
                currentToken += c; // Append character to the current token.
            }
        }

        // Add the last token if any remains after the loop
        if (!currentToken.empty()) {
            tokens.push_back(currentToken);
        }

        return tokens;
    }

    // --- RESP Array Parsing Logic ---
    size_t position = 0; // Current parsing position in the input string.
    
    // Validate array start: Expect '*' as the first character for a RESP array.
    if (input[position] != '*')
        return tokens; // Not a valid RESP array.
    ++position; // Advance past '*'.

    // Find the end of the number of elements (CRLF).
    size_t crlf = input.find("\r\n", position);
    if (crlf == std::string::npos)
        return tokens; // Malformed: no CRLF after number of elements.

    try
    {
        // Extract and convert the number of elements in the RESP array.
        int numElements = std::stoi(input.substr(position, crlf - position));
        position = crlf + 2; // Advance past CRLF.

        // Iterate to parse each bulk string element in the array.
        for (int i = 0; i < numElements; ++i)
        {
            // Each element must start with '$'.
            if (position >= input.size() || input[position] != '$')
                break;
            ++position; // Advance past '$'.

            // Find the end of the bulk string length (CRLF).
            crlf = input.find("\r\n", position);
            if (crlf == std::string::npos)
                break;

            // Extract and convert the length of the current bulk string.
            int len = std::stoi(input.substr(position, crlf - position));
            position = crlf + 2; // Advance past CRLF.

            // Check if the declared length exceeds the remaining input string.
            if (position + len > input.size())
                break;
            
            // Extract the bulk string token.
            std::string token = input.substr(position, len);
            tokens.push_back(token);
            
            position += len + 2; // Advance past the token and its trailing CRLF.
        }
    }
    catch(const std::exception& e)
    {
        std::cerr << "RESP parsing error: " << e.what() << std::endl;
        tokens.clear(); // Clear any partially parsed tokens on error to indicate failure.
    }
    
    return tokens;
}