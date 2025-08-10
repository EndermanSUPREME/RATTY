cmake_minimum_required(VERSION 3.28)
project(ratty)

if (WIN32)
    # target Windows 64-Bit when compiling
    set(CMAKE_SYSTEM_NAME Windows)
    set(CMAKE_SYSTEM_PROCESSOR x86_64)
    set(CMAKE_CXX_COMPILER x86_64-w64-mingw32-g++)
elseif(UNIX)
    # target Unix when compiling
    set(CMAKE_CXX_COMPILER g++)
endif()

# set std enforcement and compiler flags
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "-Wno-reorder -Wunused-variable -Wunused-parameter -Wnarrowing -Werror=narrowing -Wno-error=all")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# when looking for includes on compile we want
# to search folders we store hpp files
include_directories(
    src/ratgen/hpp
    src/handler/hpp
    src/utilities/hpp
    src/server/hpp
    external
    )

# Add the source directory with its own CMakeLists.txt
add_subdirectory(test)
add_subdirectory(src/ratgen)

# Download the CLI11 parser into directory named "external".
set(CMAKE_EXTERNAL_SOURCE_DIR ${CMAKE_SOURCE_DIR}/external) # Creates folder if doesn't exists.
# Name of file is needed since content of file itself are being downloaded.
file(DOWNLOAD https://github.com/CLIUtils/CLI11/releases/download/v2.3.2/CLI11.hpp ${CMAKE_EXTERNAL_SOURCE_DIR}/CLI11.hpp)