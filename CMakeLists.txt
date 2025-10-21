# Set the minimum required version of CMake
cmake_minimum_required(VERSION 3.10)

# Define the project name and specify C++ as the language
project(WebSocketServer CXX)

# Set the C++ standard to C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set the policy to use the modern Boost find-package mechanism
# This resolves the CMP0167 warning.
cmake_policy(SET CMP0167 NEW)

# Find the Boost libraries. Asio is the networking library used by websocketpp.
# We also need system for error codes and thread for multi-threading support.
find_package(Boost 1.65.0 REQUIRED COMPONENTS system thread)

# Find the websocketpp library
find_package(websocketpp REQUIRED)

# Add the executable target from our source file
add_executable(websocket_server server.cpp)

# Link the necessary libraries to our executable.
# This includes websocketpp and the required Boost components.
target_link_libraries(websocket_server PRIVATE
    websocketpp::websocketpp
    Boost::system
    Boost::thread
)
