cmake_minimum_required(VERSION 3.16)
project(masterproject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add header files
file(GLOB HEADERS header/*.hpp)

# Add source files
file(GLOB SOURCES src/*.cpp)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE header)

# Example: Link libraries if needed
# target_link_libraries(${PROJECT_NAME} PRIVATE some_library)