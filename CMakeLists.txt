cmake_minimum_required(VERSION 3.20)
project(DataMonitor CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(nlohmann_json)

add_executable(DataMonitor
    src/main.cpp
    src/RawJsonViewer.cpp
)

target_include_directories(DataMonitor PRIVATE src)
target_link_libraries(DataMonitor PRIVATE nlohmann_json::nlohmann_json)

if(MSVC)
    target_compile_options(DataMonitor PRIVATE /utf-8)
endif()
