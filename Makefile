# Makefile for Redis Emulator Project

# Compiler
CXX = g++

# Compiler flags
# -std=c++17: Use C++17 standard
# -Wall -pthread -MMD -MP -O2: Enable extensive warnings, link with pthreads, generate dependency files, optimize
# -I$(INCLUDE_DIR) -I$(GEN_PROTO_DIR): Add include paths for headers (both project and generated Protobuf)
# -g: Include debugging information (for use with debuggers like gdb)
CXXFLAGS = -std=c++17 -Wall -pthread -MMD -MP -I$(INCLUDE_DIR) -I$(GEN_PROTO_DIR) -g

# Linker flags
# -pthread: Link with the pthreads library (required for std::thread)
# -lprotobuf: Link with the Protobuf library (required for generated .pb.cc files)
LDFLAGS = -pthread -lprotobuf

# Directory Definitions
# Directory for main source files
SRC_DIR = src
# Directory for header files
INCLUDE_DIR = include
# Directory for compiled object files
BUILD_DIR = build
# Directory for Protobuf .proto definition files
PROTO_DIR = proto
# Directory for generated Protobuf C++ source/header files
GEN_PROTO_DIR = gen_proto

# Source Files
# Find all .cpp files recursively within the SRC_DIR and its subdirectories
SRCS_CPP := $(shell find $(SRC_DIR) -name "*.cpp")
# Combine all C++ source files with the generated Protobuf C++ source file
SRCS = $(SRCS_CPP) $(GEN_PROTO_DIR)/redis_rdb.pb.cc

# Object Files (all object files are placed directly in BUILD_DIR)
# Example: src/commands/LsetCommand.cpp -> build/LsetCommand.o
# Example: gen_proto/redis_rdb.pb.cc -> build/redis_rdb.pb.o
# `notdir`: Extracts just the filename from a full path (e.g., src/commands/file.cpp -> file.cpp)
# `filter`: Selects files ending with .cpp or .cc
# `patsubst`: Replaces the .cpp/.cc extension with .o and prefixes with BUILD_DIR/
OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(notdir $(filter %.cpp, $(SRCS))))
OBJS += $(patsubst %.cc,$(BUILD_DIR)/%.o,$(notdir $(filter %.cc, $(SRCS))))

# VPATH (Virtual Path)
# Specifies directories where 'make' should look for prerequisites that are not in the current directory
# or not explicitly specified with full paths. This is crucial for finding source files
# when object files are flattened into a single build directory.
VPATH := $(SRC_DIR) $(GEN_PROTO_DIR) $(PROTO_DIR) $(shell find $(SRC_DIR) -type d)

# Debugging information (optional)
# Prints the computed source, object, and virtual paths when make is run
$(info SRCS: $(SRCS))
$(info OBJS: $(OBJS))
$(info VPATH: $(VPATH))

# Target executable name
TARGET = redis_server

# Default target: builds the project
# Ensures build and generated proto directories exist, then generates protobuf files,
# and finally builds the main target executable. Explicitly listing protobuf files
# here ensures they are always checked and generated if needed.
all: $(BUILD_DIR) $(GEN_PROTO_DIR) $(GEN_PROTO_DIR)/redis_rdb.pb.cc $(GEN_PROTO_DIR)/redis_rdb.pb.h $(TARGET)

# Rule to create the build directory if it doesn't exist
# The '@' suppresses the command output in the terminal.
$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

# Rule to create the generated Protobuf directory if it doesn't exist
$(GEN_PROTO_DIR):
	@mkdir -p $(GEN_PROTO_DIR)

# Rule to generate Protobuf C++ files from the .proto definition file.
# The targets are the generated .cc and .h files.
# The prerequisite is the .proto file.
# The `| $(GEN_PROTO_DIR)` is an order-only prerequisite, ensuring the directory exists first.
# `protoc`: The Protobuf compiler command.
# `--proto_path`: Specifies the directory to search for .proto files.
# `--cpp_out`: Specifies the output directory for generated C++ files.
# `$(notdir $<)`: Extracts the filename (e.g., redis_rdb.proto) from the first prerequisite.
$(GEN_PROTO_DIR)/redis_rdb.pb.cc $(GEN_PROTO_DIR)/redis_rdb.pb.h: $(PROTO_DIR)/redis_rdb.proto | $(GEN_PROTO_DIR)
	@echo "Generating Protobuf files..."
	protoc --proto_path=$(PROTO_DIR) --cpp_out=$(GEN_PROTO_DIR)/ $(notdir $<)

# Generic rule for compiling any .cpp source file into an object file in BUILD_DIR.
# `$(BUILD_DIR)/%.o`: Target pattern (e.g., build/MyFile.o).
# `%.cpp`: Prerequisite pattern (e.g., MyFile.cpp). `make` uses VPATH to find it.
# `| $(BUILD_DIR)`: Order-only prerequisite, ensures BUILD_DIR exists before compilation.
# `$<`: The first prerequisite (the .cpp source file).
# `$@`: The target (the .o object file).
$(BUILD_DIR)/%.o: %.cpp | $(BUILD_DIR)
	@echo "Compiling $< to $@"
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Generic rule for compiling any generated .cc (Protobuf) source file into an object file in BUILD_DIR.
# Similar to the .cpp rule, but specifically for .cc files.
$(BUILD_DIR)/%.o: %.cc | $(BUILD_DIR)
	@echo "Compiling $< to $@"
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Rule to link all compiled object files into the final executable target.
# `$@`: The target (redis_server).
# `$(OBJS)`: All compiled object files.
# `$(LDFLAGS)`: Linker flags (e.g., -pthread, -lprotobuf).
$(TARGET): $(OBJS)
	@echo "Linking $(TARGET)..."
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Phony target: clean
# Removes all generated files, including object files, generated Protobuf files, and the final executable.
# Ensures a fresh build from scratch.
.PHONY: all clean rebuild run
clean:
	@echo "Cleaning build directory, generated proto files, and target..."
	rm -rf $(BUILD_DIR) $(GEN_PROTO_DIR) $(TARGET)

# Phony target: rebuild
# Cleans the project first, then performs a full build.
rebuild: clean all

# Phony target: run
# Builds the project (if necessary) and then executes the compiled program.
run: all
	./$(TARGET)