cmake_minimum_required(VERSION 3.10)
project(GeminiChatbot)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Fetch nlohmann/json
include(FetchContent)
FetchContent_Declare(
  nlohmann_json
  URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.hpp
  DOWNLOAD_NO_EXTRACT TRUE
)
FetchContent_MakeAvailable(nlohmann_json)

# Find required packages
find_package(CURL REQUIRED)

# Create executable
add_executable(chatbot chatbot.cpp)

# Include directories
target_include_directories(chatbot PRIVATE ${nlohmann_json_SOURCE_DIR})

# Link libraries
target_link_libraries(chatbot PRIVATE CURL::libcurl)
