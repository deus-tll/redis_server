

## 📖 Table of Contents
* [About the Project](#about-the-project)
  * [Why This Project](#why-this-project)
* [Prerequisites](#prerequisites)
* [Installation and Build](#installation-and-build)
* [Documentation Generation (Doxygen)](#documentation-generation)
* [Usage](#usage)
* [Technologies & Architectural Decisions](#technologies--architectural-decisions)
  * [Core Technologies](#core-technologies)
  * [Design Patterns & Concepts](#design-patterns--concepts)
  * [Concurrency & System Integration](#concurrency--system-integration)
  * [Future Considerations / Potential Enhancements](#future-considerations--potential-enhancements)
* [Repository Structure](#repository-structure)
* [Supported Redis Commands](#supported-redis-commands)
  * [Common Commands](#common-commands)
  * [String Commands](#string-commands)
  * [List Commands](#list-commands)
  * [Hash Commands](#hash-commands)
* [Developer](#developer)
* [License](#license)

---


<a id="about-the-project"></a>
## ℹ️ About the Project

This project is a simplified, lightweight Redis-compatible in-memory key-value store server designed to mimic a subset of Redis's functionalities. It aims to provide a clear and educational implementation of core Redis data types (Strings, Lists, Hashes) and commands using modern C++ principles. The server communicates using the Redis Serialization Protocol (RESP v2), allowing it to interact with standard Redis client (like **`redis-cli`**) or Network & System administration tool **`netcat`**. Key features include a multi-threaded architecture for concurrent client handling, background persistence to disk (RDB), and an efficient Time-to-Live (TTL) mechanism for key expiration. This project serves as a robust example of building a high-performance server application in C++.

<a id="why-this-project"></a>
### Why this project?
I created this project to deepen my understanding of how Redis works under the hood. I researched and implemented the key concepts from scratch. This was an exercise in systems thinking, low-level optimization, and real-world architecture design.

---

<a id="prerequisites"></a>
## ✔️ Prerequisites

Before building and running this project, ensure you have the following tools and libraries installed on your system:

* **Operating System:** This project is developed and tested on Linux/Unix-like systems.
    * **For Windows users:** It is highly recommended to use [Windows Subsystem for Linux (WSL)](https://docs.microsoft.com/en-us/windows/wsl/) to build and run this project, as it relies on POSIX-compliant system calls and build tools.
    You will need to install a Linux distribution within WSL (e.g., Ubuntu) and follow the Linux-specific installation steps.

* **C++ Compiler (`g++`):** A **GCC** C++17/C++20 compatible compiler. This project is configured to use `g++`.
    * **For Ubuntu/Debian:**
        ```bash
        sudo apt update
        sudo apt install build-essential g++
        ```
    * **For macOS (using Homebrew):**
        ```bash
        brew install gcc
        # You might need to set up symlinks or PATH for g++ to point to the Homebrew version.
        ```
* **Make:** A build automation tool.
    * Usually included with `build-essential` on Linux and Xcode Command Line Tools on macOS.
* **Protocol Buffers (Protobuf):** The `protoc` compiler and the C++ runtime libraries.
    * The `protoc` compiler is needed to generate C++ code from `.proto` files (e.g., `redis_rdb.proto`). The C++ runtime library is required to link against.
    * **For Ubuntu/Debian:**
        ```bash
        sudo apt install protobuf-compiler libprotobuf-dev
        ```
    * **For macOS (using Homebrew):**
        ```bash
        brew install protobuf
        ```

* **Redis (with `redis-cli`):** The official Redis client is the primary way to interact with this `redis_server`.
    * `redis-cli` allows you to send commands and receive responses in a user-friendly manner.
    * **For Ubuntu/Debian:**
        ```bash
        sudo apt install redis-server
        # This typically installs redis-cli as well.
        # You can then use it by simply running: redis-cli
        # Also beware of the potential problem you can encounter. After installing official
        # redis it might be configured to start redis-server by default at system startup,
        # potentially claiming default port 6379. You will need to disable official redis-server
        # or start redis_server(current project) with different port.
        ```
    * **For macOS (using Homebrew):**
        ```bash
        brew install redis
        ```
    * For other operating systems, refer to the official [Redis installation guide](https://redis.io/docs/getting-started/installation/).
* **Network Utilities (Optional, for advanced testing):** `netcat` (`nc`)
    * Used by the `test_commands.sh` script for basic, ad-hoc testing and direct low-level interaction with the server. `redis-cli` is generally preferred for interactive use.
    * **For Ubuntu/Debian:**
        ```bash
        sudo apt install netcat-traditional
        ```
    * **For macOS:** `netcat` is usually pre-installed.

---

<a id="installation-and-build"></a>
## 🏗️ Installation and Build

Follow these steps to build the `redis_server` on your system:

1.  **Clone the repository:**
    If you haven't already, clone the project repository to your local machine:
    ```bash
    git clone https://github.com/deus-tll/redis_server.git
    cd redis_server
    ```

2.  **Generate Protocol Buffer files:**
    The `Makefile` is configured to automatically generate the necessary C++ source and header files from `proto/redis_rdb.proto`. This step happens as part of the build process.

3.  **Build the project:**
    Navigate to the root directory of the project (where the `Makefile` is located) and run `make`:
    ```bash
    make
    ```
    This command will compile all source files and link them, creating the executable server binary, named `redis_server` in the project's root directory. You will need this name to run the application.

4.  **Clean the build (Optional):**
    To remove all compiled object files and the executable, you can run the `clean` target:
    ```bash
    make clean
    ```

---


<a id="documentation-generation"></a>
## 📚 Documentation Generation (Doxygen)

This project includes comprehensive code documentation generated using Doxygen. The documentation provides detailed information about classes, methods, interfaces, and the overall architecture of the Redis server implementation.

### Prerequisites for Documentation

Before generating the documentation, ensure you have Doxygen installed on your system:

* **For Ubuntu/Debian:**
    ```bash
    sudo apt update
    sudo apt install doxygen
    ```
    
* **For macOS (using Homebrew):**
    ```bash
    brew install doxygen
    ```

* **Optional - Graphviz (for enhanced diagrams):**
    If you want to generate class diagrams and dependency graphs, install Graphviz:
    
    * **For Ubuntu/Debian:**
        ```bash
        sudo apt install graphviz
        ```
    
    * **For macOS (using Homebrew):**
        ```bash
        brew install graphviz
        ```

### Generating Documentation

1. **Navigate to the project root directory** where the `Doxyfile` configuration is located.

2. **Generate the documentation:**
    ```bash
    doxygen Doxyfile
    ```
    
    This command will create a `docs/` directory containing the generated HTML documentation.

3. **Verify generation:**
    After successful generation, you should see output similar to:
    ```
    Generating documentation...
    Parsing files...
    Building class list...
    Generating docs...
    lookup cache used 234/65536 hits=1234 misses=234
    finished...
    ```

### Viewing the Documentation

#### Option 1: Local File Browser
Navigate to the generated documentation directory and open the main HTML file:
```bash
# Open the main documentation page in your default browser
xdg-open docs/html/index.html    # Linux
open docs/html/index.html        # macOS
```

#### Option 2: Local HTTP Server
For a better browsing experience, you can serve the documentation using a local HTTP server:

* **Using Python 3 (recommended):**
	```bash
	cd docs/html
	python3 -m http.server 8080
	```

* **Using Python 2 (if Python 3 is not available):**
	```bash
	cd docs/html
	python -m SimpleHTTPServer 8080
	```

After starting the server, open your web browser and navigate to:
```bash
http://localhost:8080
```

---

<a id="usage"></a>
## 🚀 Usage

This section guides you on how to run your `redis_server` and interact with it.

1.  **Run the `redis_server`:**
Open a terminal, navigate to the project's root directory, and execute the compiled binary. By default, the server will listen on port `6379`.
    ```bash
    ./redis_server
    ```
    * **Specify a different port:** You can launch the server on a different port by providing it as a command-line argument:
        ```bash
        ./redis_server <port_number>
        # Example: ./redis_server 6380
        ```
    * **Note:** If you encounter an "Address already in use" error (e.g., if an official Redis server is running), you should either stop the existing Redis server or start your `redis_server` on a different port as shown above.
        * To stop the official Redis server on Ubuntu/Debian: `sudo systemctl stop redis-server`

2.  **Configuration file:** 
The `redis_server` can load configuration settings from a file named `redis_config.conf`. By default, the server will look for this file in the same directory from which the executable is launched. If the file is not found or cannot be opened, the server will start with its internal default settings.

	**Example `redis_config.conf`:**

	```ini
	# Lines starting with '#' or ';' are treated as comments.
	# Whitespace around keys and values is trimmed.

	# Port number on which the server will listen for incoming connections.
	# Overrides the internal default of 6379.
	# Example: port = 6380
	port = 6379

	# The filename for the RDB (Redis Database Backup) persistence file.
	# This file will be used to load the database at startup and dump it periodically.
	# Overrides the internal default of "redis_dump.rdb".
	# Example: rdb_filename = my_custom_dump.rdb
	rdb_filename = redis_dump.rdb

	# The interval in seconds between automatic database dumps to the RDB file.
	# If set to 0, automatic dumping is disabled (manual dumps via shutdown still occur).
	# Overrides the internal default of 300 seconds (5 minutes).
	# Example: dump_interval_seconds = 60
	dump_interval_seconds = 300

	# The maximum number of pending connections the server can queue before refusing new connections.
	# Overrides the internal default of 128.
	# Example: max_listen_backlog = 512
	max_listen_backlog = 128

	# The interval in seconds between periodic scans to purge expired keys.
	# The default value is 15 seconds.
	# Example: purge_interval_seconds = 30
	purge_interval_seconds = 15
	```



3.  **Interact using `redis-cli`:**
Open a **new terminal window** (keep your server running in the first terminal). You can now use `redis-cli` to send commands to your server.
    ```bash
    redis-cli
    ```
    If your server is running on the default port `6379`, `redis-cli` will connect automatically. You can then start typing Redis commands:
    ```
    127.0.0.1:6379> PING
    PONG
    127.0.0.1:6379> SET mykey "Hello redis_server"
    OK
    127.0.0.1:6379> GET mykey
    "Hello redis_server"
    127.0.0.1:6379> FLUSHALL
    OK
    127.0.0.1:6379> GET mykey
    (nil)
    127.0.0.1:6379> quit
    ```
    * If your server is running on a non-default port (e.g., `6380`), specify it when connecting:
        ```bash
        redis-cli -p 6380
        ```

4.  **Run the automated test script:**
    The `test_commands.sh` script provides an automated way to test a wide range of supported commands. Ensure your `redis_server` is running before executing this script.
    ```bash
    ./test_commands.sh
    ```
    This script will send a sequence of commands to your server and print both the sent commands and the received responses, making it easy to verify functionality.

---



<a id="technologies--architectural-decisions"></a>
## 🛠️ Technologies & Architectural Decisions

This project is built with a focus on modularity, extensibility, and clarity, leveraging modern C++ features and established design patterns.

<a id="core-technologies"></a>
### Core Technologies

* **C++ (C++17/C++20):** The primary programming language, utilizing modern features for improved safety, performance, and readability (e.g., `std::unique_ptr`,  `std::chrono`).
* **Standard C++ Library (`<iostream>`, `<string>`, `<vector>`, `<unordered_map>`, `<thread>`, `<mutex>`, etc.):** Extensive use of the C++ Standard Library for fundamental data structures, algorithms, utilities, and concurrency primitives.
* **Sockets API (POSIX/Berkeley Sockets):** Used for fundamental network communication, enabling the server to listen for connections, send, and receive data over TCP. This provides direct control over the network layer for performance optimization.
* **`std::unordered_map`:** Extensively used for the in-memory key-value store, providing efficient average-case O(1) time complexity for key lookup, insertion, and deletion.
* **`std::vector` & `std::string`:** Employed as fundamental data structures for implementing Redis List and String types, respectively.
* **`std::chrono`:** Utilized for managing key expirations (TTL - Time To Live) and other time-sensitive operations, ensuring precise time tracking and key invalidation.
* **Protocol Buffers (via `proto/redis_rdb.proto`):** Used for defining the structure of data for persistence, specifically for RDB (Redis Database Backup) file format. This allows for a structured, language-agnostic, and efficient way to serialize and deserialize data to and from disk.
* **`netcat` (`nc`):** Employed in the `test_commands.sh` script for basic, ad-hoc testing and interaction with the server, demonstrating standard client-server communication.
* **Makefile:** The chosen build system for compiling the project, providing clear and explicit build rules.

	---

<a id="design-patterns--concepts"></a>
### Design Patterns & Concepts

* **Command Pattern:** This is a central architectural pattern. Each supported Redis command (e.g., `SET`, `GET`, `LPUSH`) is encapsulated as a separate class (e.g., `SetCommand`, `GetCommand`). These command classes implement a common `IRedisCommand` interface. This approach:
    * **Decouples sender from receiver:** `RedisCommandHandler` dispatches requests without knowing the specific command implementation.
    * **Simplifies extension:** Adding new commands involves creating a new class implementing `IRedisCommand` and registering it with the `CommandFactory`.
    * **Facilitates undo/redo (if implemented):** Although not currently implemented, the pattern lays the groundwork for such features.
* **Factory Method Pattern:** The `CommandFactory` is responsible for creating instances of `IRedisCommand` based on the incoming command name. This pattern centralizes the command object creation logic and allows for flexible registration of new commands.
* **Singleton Pattern:** Applied to certain core and non-core classes (e.g., `RedisDatabase`, `RedisServer`, `CommandFactory`) to ensure that only a single instance of these classes exists throughout the application lifecycle. This is particularly useful for managing global resources like the main database or for entities that logically should only exist as a single instance, such as the main server.
* **Strategy Pattern (Implicit):** The `IRedisValue` interface along with its concrete implementations (`RedisStringValue`, `RedisListValue`, `RedisHashValue`) forms an implicit strategy pattern. It allows the `RedisDatabase` to store multiple types of values in one storage and to operate on different types of values polymorphically, delegating type-specific operations (like `getType()`) to the concrete value objects themselves.
* **Manager/Service Layer(for DB):** The `managers/` directory contains classes (e.g., `RedisStringManager`, `RedisListManager`, `RedisHashManager`) that encapsulate the specific business logic for manipulating each Redis data type. It also has `RedisCommonKeyManager` for operations that apply to keys regardless of their value type and `RedisRdbPersistenceManager` for persistence operations. This separation of concerns improves maintainability and testability.
* **Data Structures:**
    * **Hash Table (`std::unordered_map`):** The core mechanism for the in-memory key-value store, enabling fast lookups.
    * **Dynamic Arrays (`std::vector`):** Used for implementing Redis Lists, providing efficient enough element access and manipulation from both ends. While efficient for `RPUSH` and `RPOP` (amortized O(1)), operations like `LPUSH` (inserting at the beginning) and `LPOP` (removing from the beginning) involve shifting all subsequent elements in memory, leading to **O(N) time complexity** for these specific operations, where N is the number of elements in the list. This contrasts with the O(1) complexity of these operations in a true doubly linked list implementation (as in actual Redis).
* **In-Memory Database:** The primary data store resides entirely in RAM, prioritizing high-speed data access. This design choice is fundamental to achieving high-performance characteristics typical of in-memory key-value stores.
* **Protocol Parsing (RESP):** The server includes a `RespParser` component responsible for parsing the Redis Serialization Protocol (RESP(v2 specifically)), allowing it to communicate with standard Redis clients.
* **Time-to-Live (TTL) Mechanism:** Keys can be set to expire after a specified duration, handled by the `EXPIRE` command and managed within the `IRedisValue` interface and database logic. Expired keys are automatically removed.

	---


<a id="concurrency--system-integration"></a>
### Concurrency & System Integration

* **Multi-threading (`std::thread`):** Utilized extensively for concurrent operations:
    * **Per-Client Threading Model:** Each incoming client connection is handled in its own dedicated `std::thread`. This allows the server to serve multiple clients simultaneously, improving responsiveness.
    * **Persistence:** A dedicated background thread handles saving the database state to disk (RDB persistence) without blocking the main server operations.
    * **Background Expiry Cleanup:** A separate thread is responsible for periodically scanning and removing expired keys, ensuring efficient memory management and accurate key state.
* **Mutual Exclusion (`std::mutex`):** Employed to protect shared data structures (like the main database hash map) from race conditions when accessed concurrently by multiple threads. This ensures data integrity and consistency by preventing simultaneous modifications.
* **Signal Handling (`signal.h`):** Integrated to gracefully manage system signals (e.g., `SIGINT` for Ctrl+C). A signal handler catches these signals, allowing the server to perform necessary cleanup operations (such as saving data to disk and joining threads) before shutting down, ensuring data integrity.

	---


<a id="future-considerations--potential-enhancements"></a>
### Future Considerations / Potential Enhancements

* **Thread Pool:** For very high concurrency, transitioning from a thread-per-client model to a managed thread pool could optimize resource utilization and reduce thread creation/destruction overhead.
* **Asynchronous I/O:** Implementing an asynchronous I/O model (e.g., using `epoll` on Linux, `kqueue` on macOS/BSD, or libraries like `Boost.Asio`) could further enhance scalability by avoiding blocking I/O calls and reducing the number of active threads required.
* **Pub/Sub:** Implementing a Publish/Subscribe mechanism would allow clients to subscribe to channels and receive messages, enabling real-time communication patterns.
* **Transactions:** Support for multi-command transactions (`MULTI`, `EXEC`, `DISCARD`) would allow atomic execution of command sequences.
* **More Granular Error Handling and System Resilience:** While core command errors (e.g., wrong type, argument count, unknown command) are handled, future work could involve providing even more granular and Redis-specific error messages for various edge cases (e.g., `-ERR syntax error` for malformed arguments within a correct command, or specialized errors for specific command failures). Additionally, robust handling of critical system-level errors (such as unrecoverable resource limitations, unexpected network issues, or persistence failures) would enhance overall server resilience beyond client-level command errors.
* **AOF Persistence:** Beyond RDB (Protocol Buffers), adding AOF (Append Only File) persistence would provide stronger data durability guarantees by logging all write operations.

	---

<a id="repository-structure"></a>
## 📁 Repository Structure

```
.
├── include/                    # Header files
│   ├── commands/               # Redis command definitions (e.g., GET, SET, etc.)
│   ├── exceptions/             # Custom exception definitions
│   ├── factories/              # Factory definitions
│   ├── interfaces/             # Interfaces for commands and values
│   ├── managers/               # Manager definitions for Redis database operations (hashes, lists, strings, and persistence)
│   ├── utils/                  # Utility definitions (status, argument specs, formatters, command names)
│   └── values/                 # Core value objects
│
├── proto/
│   └── redis_rdb.proto        # Protobuf definitions for Redis RDB handling
│
├── src/                       # C++ source files
│   ├── commands/              # Redis command implementations (e.g., GET, SET, etc.)
│   ├── factories/             # Factory implementations
│   ├── managers/              # Manager implementations for Redis database operations (hashes, lists, strings, and persistence)
│   ├── utils/                 # Utility implementations (status, argument specs, formatters, command names)
│   ├── main.cpp               # Entry point
│   ├── RedisCommandHandler.cpp
│   ├── RedisConfig.cpp
│   ├── RedisDatabase.cpp
│   ├── RedisServer.cpp
│   └── RespParser.cpp
│
├── LICENSE.md                 # Project license
├── Makefile                   # Build instructions
├── README.md                  # Project overview (this file)
└── test_commands.sh		   # Bash script for testing all commands
```

---

<a id="supported-redis-commands"></a>
# 📋 Supported Redis Commands

This project implements a selection of Redis commands, categorized by the data type they operate on. Below is a comprehensive list of all currently supported commands, along with a brief description of their functionality.

---


<a id="common-commands"></a>
## Common Commands

These commands operate on keys irrespective of their associated data type, or they perform server-wide management operations.

* **FLUSHALL**: Deletes all keys from the database, effectively clearing the entire dataset. (Note: This implementation currently supports a single logical database, unlike standard Redis which can have multiple.)
* **PING**: Returns `PONG`. This command is commonly used to verify the connectivity and responsiveness of the server.
* **ECHO `<message>`**: Returns the provided `message` back to the client.
* **KEYS**: Returns a list of all non-expired keys present in the database.
* **TYPE `<key>`**: Determines the data type of the value stored at `key`. Possible return values include "string", "list", "hash", or "none" if the key does not exist or is expired.
* **DEL `<key>`**: Deletes the specified `key` from the database. Returns `1` if the key was deleted, `0` otherwise.
* **UNLINK `<key>`**: This command is an asynchronous version of `DEL`. In this implementation, it behaves identically to **`DEL`**, serving as an alias.
* **EXPIRE `<key> <seconds>`**: Sets a timeout on `key` in seconds. After the timeout, the key will be automatically deleted. If `seconds` is `0` or a negative value, the key is deleted immediately. If the key already has an expiry, it is updated. Returns `1` if the timeout was set, `0` if `key` does not exist.
* **RENAME `<old_key> <new_key>`**: Renames `old_key` to `new_key`. If `new_key` already exists, it is overwritten. Returns `OK` on success, or an error if `old_key` does not exist or is expired. (Note: Renaming a key to itself returns `OK`).

	---


<a id="string-commands"></a>
## String Commands

These commands exclusively operate on Redis String values.

* **SET `<key> <value>`**: Sets the `key` to hold the string `value`. If `key` already holds a value of any type, it is overwritten.
* **GET `<key>`**: Retrieves the string value associated with `key`. If `key` does not exist or is expired, `(nil)` is returned. If `key` holds a value of a non-string type, an error is returned.

	---


<a id="list-commands"></a>
## List Commands

These commands operate on Redis List values, which are ordered collections of strings.

* **LLEN `<key>`**: Returns the number of elements in the list stored at `key`. Returns `0` if `key` does not exist or is expired. If `key` holds a non-list value, an error is returned.
* **LRANGE `<key> <start> <stop>`**: Returns the specified elements of the list stored at `key`. The offsets `start` and `stop` are zero-based, with `0` being the first element of the list, `1` being the next, and so on. These offsets can also be negative numbers indicating offsets from the end of the list, where `-1` is the last element of the list, `-2` the second to last, and so on. Returns an empty list if `key` does not exist or is expired. If `key` holds a non-list value, an error is returned.
* **LPUSH `<key> <value>`**: Inserts `value` at the head (left side) of the list stored at `key`. If `key` does not exist, a new list is created. If `key` holds a non-list value, an error is returned.
* **RPUSH `<key> <value>`**: Appends `value` at the tail (right side) of the list stored at `key`. If `key` does not exist, a new list is created. If `key` holds a non-list value, an error is returned.
* **LPOP `<key>`**: Removes and returns the first element of the list stored at `key`. Returns `(nil)` if the list is empty or `key` does not exist/is expired. If `key` holds a non-list value, an error is returned.
* **RPOP `<key>`**: Removes and returns the last element of the list stored at `key`. Returns `(nil)` if the list is empty or `key` does not exist/is expired. If `key` holds a non-list value, an error is returned.
* **LREM `<key> <count> <value>`**: Removes the first `count` occurrences of elements equal to `value` from the list.
    * If `count > 0`: Removes elements from head to tail.
    * If `count < 0`: Removes elements from tail to head (absolute value of `count`).
    * If `count = 0`: Removes all occurrences of `value`.
    Returns the number of removed elements. Returns `0` if `key` does not exist or is expired. If `key` holds a non-list value, an error is returned.
* **LINDEX `<key> <index>`**: Returns the element at the specified `index` in the list. `index` can be positive (0-based from the head) or negative (-1 for the last element, -2 for the second to last, etc.). Returns `(nil)` if `key` does not exist, is expired, or if `index` is out of range. If `key` holds a non-list value, an error is returned.
* **LSET `<key> <index> <value>`**: Sets the list element at `index` to `value`. Returns `OK` on success. An error is returned if `index` is out of range, `key` does not exist, is expired, or if `key` does not hold a list value.

	---


<a id="hash-commands"></a>
## Hash Commands

These commands operate on Redis Hash values, which store a mapping between string fields and string values.

* **HSET `<key> <field> <value>`**: Sets the string `value` of a hash `field` stored at `key`. Returns `1` if `field` is a new field in the hash, `0` if `field` already existed and the value was updated. If `key` holds a non-hash value, an error is returned.
* **HGET `<key> <field>`**: Retrieves the value associated with `field` in the hash stored at `key`. Returns `(nil)` if `key` does not exist, is expired, or if `field` does not exist. If `key` holds a non-hash value, an error is returned.
* **HEXISTS `<key> <field>`**: Determines whether a hash `field` exists within the hash stored at `key`. Returns `1` if the field exists, `0` otherwise. Returns `0` if `key` does not exist, is expired, or if `key` holds a non-hash value.
* **HDEL `<key> <field>`**: Deletes the specified `field` from the hash stored at `key`. Returns `1` if the field was deleted, `0` if it did not exist. If the hash becomes empty after deletion, the key is also removed. Returns `0` if `key` does not exist or is expired. If `key` holds a non-hash value, an error is returned.
* **HGETALL `<key>`**: Returns all fields and values of the hash stored at `key`. Returns an empty list if `key` does not exist or is expired. If `key` holds a non-hash value, an error is returned.
* **HKEYS `<key>`**: Returns all field names (keys) present in the hash stored at `key`. Returns an empty list if `key` does not exist or is expired. If `key` holds a non-hash value, an error is returned.
* **HVALS `<key>`**: Returns all values present in the hash stored at `key`. Returns an empty list if `key` does not exist or is expired. If `key` holds a non-hash value, an error is returned.
* **HLEN `<key>`**: Returns the number of fields (key-value pairs) contained in the hash stored at `key`. Returns `0` if `key` does not exist or is expired. If `key` holds a non-hash value, an error is returned.
* **HMSET `<key> <field1> <value1> [<field2> <value2> ...]`**: Sets multiple hash `field`-`value` pairs in the hash stored at `key`. This command is atomic. It requires an even number of field/value arguments (e.g., `HMSET myhash field1 val1 field2 val2`). If `key` holds a non-hash value, an error is returned. If `key` does not exist or is expired, a new hash is created.

	---

<a id="developer"></a>
# 👤 The Developer

**[Artem Miller]**

*Developed independently.*

---

<a id="license"></a>
# 📜 License

This project is licensed under the [MIT License](LICENSE.md).
