/**
 * @file RedisRdbPersistenceManager.cpp
 * @brief Implements the RedisRdbPersistenceManager class, handling RDB persistence logic.
 *
 * This file contains the implementation for serializing the in-memory database
 * to a binary RDB file and deserializing it back, using Google Protobuf.
 */

#include "../../include/managers/RedisRdbPersistenceManager.h"
#include "../../include/values/RedisValue.h"

// Include the generated Protobuf header.
// It's crucial that Makefile's CXXFLAGS includes -I./gen_proto/
// so the compiler can find "redis_rdb.pb.h" directly.
#include "redis_rdb.pb.h"

#include <google/protobuf/io/zero_copy_stream_impl.h> // For Protobuf stream operations
#include <google/protobuf/message.h> // Base class for Protobuf messages (for SerializeToOstream/ParseFromIstream)

RedisRdbPersistenceManager::RedisRdbPersistenceManager(
    std::unordered_map<std::string, std::unique_ptr<IRedisValue>>& store_ref
) : store(store_ref) {}

bool RedisRdbPersistenceManager::dump(const std::string& filename)
{
    // Open the file in binary output mode, creating/truncating it if it exists.
    std::ofstream ofs(filename, std::ios::out | std::ios::binary | std::ios::trunc);

    if (!ofs.is_open())
    {
        std::cerr << "Error: Could not open file for dumping: " << filename << std::endl;
        return false;
    }

    // Create a top-level Protobuf message to hold the entire database.
    redis_rdb::RedisDatabaseStore rdb_store;

    // Iterate through all key-value pairs in the in-memory store.
    for (const auto& pair : store)
    {
        const std::string& key = pair.first;
        const auto& value_ptr = pair.second;

        // Skip expired keys during dump.
        if (value_ptr->isExpired())
            continue;
        
        // Add a new KeyValuePair message to the RdbStore.
        redis_rdb::KeyValuePair* entry = rdb_store.add_entries();
        entry->set_key(key);

        // Get a pointer to the nested RedisValue message to populate its data.
        redis_rdb::RedisValue* rdb_value = entry->mutable_value();

        // Populate the expiry timestamp. 0 indicates no expiry.
        uint64_t expiry_unix_timestamp = 0;
        if (value_ptr->expires_at.has_value())
        {
            auto duration_until_expiry = value_ptr->expires_at.value() - std::chrono::steady_clock::now();

            auto system_expiry_time = std::chrono::system_clock::now() + duration_until_expiry;

            expiry_unix_timestamp = std::chrono::duration_cast<std::chrono::seconds>(
                system_expiry_time.time_since_epoch()
            ).count();
        }
        rdb_value->set_expiry_unix_timestamp(expiry_unix_timestamp);

        // Determine the type of the RedisValue and populate the corresponding oneof field.
        if (auto* string_val = dynamic_cast<RedisStringValue*>(value_ptr.get()))
        {
            // If it's a string, set the 'string_value' field.
            rdb_value->mutable_string_value()->set_value(string_val->value);
        }
        else if (auto* list_val = dynamic_cast<RedisListValue*>(value_ptr.get()))
        {
            // If it's a list, add all elements to the 'list_value' field.
            for (const auto& item : list_val->value)
                rdb_value->mutable_list_value()->add_elements(item);
        }
        else if (auto* hash_val = dynamic_cast<RedisHashValue*>(value_ptr.get()))
        {
            // If it's a hash, populate the 'fields' map in 'hash_value'.
            for (const auto& field_val : hash_val->value)
                (*rdb_value->mutable_hash_value()->mutable_fields())[field_val.first] = field_val.second;
        }
        else
        {
            std::cerr << "Warning: Unknown value type encountered during dump for key: " << key << ". Skipping.\n";
            continue;
        }
    }

    // Serialize the entire RedisDatabaseStore message to the file.
    // Protobuf handles all binary representation, endianness, etc., automatically.
    if (!rdb_store.SerializeToOstream(&ofs))
    {
        std::cerr << "Error: Failed to serialize RDB data to file.\n";
        return false;
    }

    ofs.close();// Close the file stream.
    return true; // Return true on successful dump.
}

// Loads Redis database data from a binary file using Protobuf.
bool RedisRdbPersistenceManager::load(const std::string& filename)
{
    // Open the file in binary input mode.
    std::ifstream ifs(filename, std::ios::in | std::ios::binary);

    if (!ifs.is_open())
    {
        std::cerr << "Error: Could not open file for loading: " << filename << std::endl;
        return false;
    }

    // Create a top-level Protobuf message to parse the database into.
    redis_rdb::RedisDatabaseStore rdb_store;

    // Deserialize the entire RedisDatabaseStore message from the file.
    if (!rdb_store.ParseFromIstream(&ifs))
    {
        std::cerr << "Error: Failed to parse RDB data from file. File might be corrupted or not a valid Protobuf RDB." << std::endl;
        return false;
    }

    // Clear the current in-memory store before loading new data.
    store.clear();

    // Iterate through all key-value entries in the deserialized Protobuf message.
    for (const auto& entry : rdb_store.entries())
    {
        const std::string& key = entry.key();
        const redis_rdb::RedisValue& rdb_value = entry.value();

        std::unique_ptr<IRedisValue> val_ptr;

        // Determine the actual value type based on the 'oneof' field.
        switch (rdb_value.data_type_case())
        {
            case redis_rdb::RedisValue::kStringValue:
            {
                // If it's a string, create a RedisStringValue.
                val_ptr = std::make_unique<RedisStringValue>(rdb_value.string_value().value());
                break;
            }
            case redis_rdb::RedisValue::kListValue:
            {
                // If it's a list, create a RedisListValue and populate its elements.
                ListValue list_val;

                for (const auto& elem : rdb_value.list_value().elements())
                    list_val.push_back(elem);

                val_ptr = std::make_unique<RedisListValue>(list_val);
                break;
            }
            case redis_rdb::RedisValue::kHashValue:
            {
                // If it's a hash, create a RedisHashValue and populate its fields.
                HashValue hash_val;

                for (const auto& pair : rdb_value.hash_value().fields())
                    hash_val[pair.first] = pair.second;

                val_ptr = std::make_unique<RedisHashValue>(hash_val);
                break;
            }
            case redis_rdb::RedisValue::DATA_TYPE_NOT_SET:
            default:
            {
                // Log an error if the type is unknown or not set, and skip this entry.
                std::cerr << "Load error: Unknown or unset value type for key: " << key << ". Skipping.\n";
                continue;
            }
        }

        if (val_ptr)
        {
            // Restore the expiry timestamp for the loaded value.
            uint64_t expiry_unix_timestamp = rdb_value.expiry_unix_timestamp();

            if (expiry_unix_timestamp > 0)
            {
                std::chrono::system_clock::time_point system_expiry_time_point = 
                    std::chrono::time_point<std::chrono::system_clock>(std::chrono::seconds(expiry_unix_timestamp));

                auto remaining_duration_system = system_expiry_time_point - std::chrono::system_clock::now();

                val_ptr->expires_at = std::chrono::steady_clock::now() + remaining_duration_system;
            }
            else
                // No expiry if timestamp is 0.
                val_ptr->expires_at.reset();
            
            // Only add the key to the store if it's not expired at the time of loading.
            if(!val_ptr->isExpired())
                store[key] = std::move(val_ptr);
            else
                std::cerr << "Key '" << key << "' expired during load, skipping.\n";
        }
        else
            std::cerr << "Warning: Failed to create value object (nullptr) for key: " << key << ". Skipping." << std::endl;
    }

    ifs.close(); // Close the file stream.
    return true; // Return true on successful load.
}