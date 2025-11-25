cmake_minimum_required(VERSION 3.10)

# Project name and version
project(SingletonPattern VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/main.cpp
)

# Header files (for IDE organization)
set(HEADERS
    include/Singleton.h
    include/Logger.h
    include/ConfigManager.h
)

# Create executable
add_executable(SingletonDemo ${SOURCES} ${HEADERS})

# Link pthread library for threading support (Linux/Unix)
if(UNIX)
    target_link_libraries(SingletonDemo pthread)
endif()

# Enable testing (optional)
option(BUILD_TESTS "Build test programs" OFF)

if(BUILD_TESTS)
    enable_testing()
    # Add test subdirectory here if you create tests
endif()

# Installation (optional)
install(TARGETS SingletonDemo
    RUNTIME DESTINATION bin
)

install(FILES ${HEADERS}
    DESTINATION include/singleton
)

# Print configuration
message(STATUS "C++ Standard: C++${CMAKE_CXX_STANDARD}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
