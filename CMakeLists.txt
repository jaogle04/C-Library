cmake_minimum_required(VERSION 3.10)

# Define project name and specify C as the language
project(c_lib LANGUAGES C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Enforce C11 standard without compiler-specific extensions
set(CMAKE_C_COMPILER gcc)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON) # set std=gnu11 -> gives GNU extensions required for MAP_ANONYMOUS

# Create the static library target (produces libmylib.a on Linux/macOS)
file(GLOB_RECURSE LIB_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")
add_library(clibfdr STATIC
    ${LIB_SOURCES} 
)

# Expose the include/ directory to both this library and anything that links to it
target_include_directories(clibfdr PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Optional: Enable strict compiler warnings
target_compile_options(clibfdr PRIVATE -Wall -Wextra -Wpedantic)
