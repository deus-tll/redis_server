#!/bin/bash

# Define the server host and port
HOST="127.0.0.1"
PORT="6379"

# Function to send a command and print the response
send_command() {
    COMMAND="$1"
    echo ">>> Sending: $COMMAND"
    # Send the command and capture the response
    RESPONSE=$(echo -e "$COMMAND\r\n" | nc -N "$HOST" "$PORT")
    echo "<<< Received:"
    echo "$RESPONSE"
    echo "---"
}

echo "--- Starting Redis-like Server Command Test ---"
echo ""

# --- Common Commands ---
echo "### Common Commands Test ###"

send_command "FLUSHALL"
send_command "SET mykey \"Hello World\""
send_command "GET mykey"
send_command "TYPE mykey"
send_command "SET anotherkey \"Another String\""
send_command "KEYS"
send_command "DEL mykey"
send_command "GET mykey" # Should be (nil) now
send_command "KEYS"
send_command "PING"
send_command "ECHO \"This is a test message\""

echo "Setting key for EXPIRE and RENAME"
send_command "SET expkey \"temporary value\""
send_command "EXPIRE expkey 5" # Expire in 5 seconds
send_command "GET expkey"      # Should still be present
echo "Waiting 6 seconds for expkey to expire..."
sleep 6
send_command "GET expkey" # Should be (nil) now

send_command "SET oldname \"original value\""
send_command "RENAME oldname newname"
send_command "GET newname"
send_command "GET oldname" # Should be (nil) now

# Test RENAME with non-existent key (should return error)
echo "Testing RENAME with non-existent key"
send_command "RENAME non_existent_key new_key_2"

# Test RENAME with wrong type (should be caught by CommandHandler as WRONGTYPE)
send_command "LPUSH mylist_for_rename_test \"item\""
send_command "RENAME mylist_for_rename_test my_new_list_name" # This should succeed (RENAME works on any type)
send_command "TYPE my_new_list_name"
send_command "DEL my_new_list_name" # Clean up

echo ""

# --- String Commands ---
echo "### String Commands Test ###"

send_command "SET mystring \"My first string value\""
send_command "GET mystring"
send_command "SET mystring \"Updated string value\""
send_command "GET mystring"
send_command "TYPE mystring"
send_command "DEL mystring"
send_command "GET mystring" # Should be (nil)

# Test GET on a non-string type (should return WRONGTYPE error)
send_command "LPUSH non_string_key_for_get \"element\""
send_command "GET non_string_key_for_get" # Should be WRONGTYPE error
send_command "DEL non_string_key_for_get" # Clean up

echo ""

# --- List Commands ---
echo "### List Commands Test ###"

send_command "FLUSHALL" # Clear for list test
send_command "LPUSH mylist \"third\""
send_command "LPUSH mylist \"second\""
send_command "LPUSH mylist \"first\""
send_command "LLEN mylist"
send_command "LRANGE mylist 0 -1" # Correct command for LGET
send_command "RPUSH mylist \"fourth\""
send_command "LRANGE mylist 0 -1" # Correct command for LGET
send_command "LLEN mylist"

send_command "LPOP mylist"
send_command "LRANGE mylist 0 -1" # Correct command for LGET
send_command "RPOP mylist"
send_command "LRANGE mylist 0 -1" # Correct command for LGET
send_command "LLEN mylist"

echo "Testing LREM"
send_command "RPUSH anotherlist \"a\""
send_command "RPUSH anotherlist \"b\""
send_command "RPUSH anotherlist \"a\""
send_command "RPUSH anotherlist \"c\""
send_command "RPUSH anotherlist \"a\""
send_command "LRANGE anotherlist 0 -1"
send_command "LREM anotherlist 1 \"a\"" # Remove first 'a'
send_command "LRANGE anotherlist 0 -1"
send_command "LREM anotherlist -1 \"a\"" # Remove last 'a'
send_command "LRANGE anotherlist 0 -1"
send_command "LREM anotherlist 0 \"a\"" # Remove all 'a's
send_command "LRANGE anotherlist 0 -1" # Should now be "b", "c"

echo "Testing LINDEX and LSET"
send_command "FLUSHALL"
send_command "RPUSH indexlist \"zero\""
send_command "RPUSH indexlist \"one\""
send_command "RPUSH indexlist \"two\""
send_command "RPUSH indexlist \"three\""
send_command "LRANGE indexlist 0 -1"
send_command "LINDEX indexlist 0"
send_command "LINDEX indexlist 2"
send_command "LINDEX indexlist -1"
send_command "LINDEX indexlist -4" # Should be "zero"
send_command "LINDEX indexlist 10" # Out of bounds, should be (nil)
send_command "LINDEX indexlist -10" # Out of bounds, should be (nil)

send_command "LSET indexlist 1 \"new_one\""
send_command "LRANGE indexlist 0 -1"
send_command "LSET indexlist -1 \"last_one\""
send_command "LRANGE indexlist 0 -1"

# Test LSET with out of range index (should return INDEX_OUT_OF_RANGE_ERROR)
send_command "LSET indexlist 100 \"out_of_bounds\""

# Test LSET on a non-list key (should return WRONGTYPE error)
send_command "SET string_for_lset_test \"some string\""
send_command "LSET string_for_lset_test 0 \"attempt\"" # Should be WRONGTYPE error
send_command "DEL string_for_lset_test" # Clean up

echo ""

# --- Hash Commands ---
echo "### Hash Commands Test ###"

send_command "FLUSHALL" # Clear for hash test
send_command "HSET myhash field1 \"value1\""
send_command "HSET myhash field2 \"value2\""
send_command "HGET myhash field1"
send_command "HGET myhash field3" # Should be (nil)

send_command "HEXISTS myhash field1"
send_command "HEXISTS myhash field3"

send_command "HLEN myhash"
send_command "HGETALL myhash"
send_command "HKEYS myhash"
send_command "HVALS myhash"

echo "Testing HMSET"
send_command "HMSET anotherhash name \"John\" age \"30\" city \"New York\""
send_command "HGETALL anotherhash"
# Test HMSET with odd number of arguments (should return WRONG_NUMBER_OF_ARGUMENTS_ERROR)
send_command "HMSET oddhash field1 val1 field2"

send_command "HDEL myhash field1"
send_command "HGET myhash field1" # Should be (nil)
send_command "HLEN myhash"
send_command "HDEL myhash field2" # Last field, should delete the key
send_command "TYPE myhash"         # Should be "none" now

# Test HSET on a non-hash key (should return WRONGTYPE error)
send_command "LPUSH list_for_hset_test \"item\""
send_command "HSET list_for_hset_test newfield \"newvalue\"" # Should be WRONGTYPE error
send_command "DEL list_for_hset_test" # Clean up

# Test HGETALL on a non-hash key (should return WRONGTYPE error)
send_command "SET string_for_hgetall_test \"some string\""
send_command "HGETALL string_for_hgetall_test" # Should be WRONGTYPE error
send_command "DEL string_for_hgetall_test" # Clean up


echo ""
echo "--- All tests completed ---"