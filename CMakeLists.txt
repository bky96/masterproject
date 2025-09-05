cmake_minimum_required(VERSION 3.17)
project(masterproject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB EXT_LIB ext_lib/qtl/include/*.hpp)

# Add header files
file(GLOB HEADERS header/*.hpp)

# Add source files
file(GLOB SOURCES src/*.cpp)

add_executable(${PROJECT_NAME} ${SOURCES})

add_subdirectory(ext_lib/libpqxx build-pqxx)
# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE header)
target_include_directories(${PROJECT_NAME} PRIVATE ext_lib/qtl/include)
target_include_directories(${PROJECT_NAME} PRIVATE /usr/include/postgresql/14/server)
find_package(PostgreSQL REQUIRED)
if(PostgreSQL_FOUND)
    target_include_directories(${PROJECT_NAME} PRIVATE ${PostgreSQL_INCLUDE_DIRS})
    target_link_libraries(${PROJECT_NAME} PRIVATE ${PostgreSQL_LIBRARIES})
endif()

find_package(pylon REQUIRED)
if(pylon_FOUND)
    target_link_libraries(${PROJECT_NAME} PRIVATE pylon::pylon)
endif()

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE ${OpenCV_LIBS})



# Example: Link libraries if needed
target_link_libraries(${PROJECT_NAME} PRIVATE pqxx)