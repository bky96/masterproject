cmake_minimum_required(VERSION 3.17)
project(masterproject)

cmake_policy(SET CMP0144 NEW)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Charts)

# Add header files
file(GLOB HEADERS header/*.hpp)
# Add source files
file(GLOB SOURCES src/*.cpp)
# Add UI files
file(GLOB UI_FILES src/*.ui)

qt_standard_project_setup()
qt_add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} ${UI_FILES})

add_subdirectory(ext_lib/libpqxx build-pqxx)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/header)
# Make sure generated UI headers (from UIC) are found during compile
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_BINARY_DIR}/masterproject_autogen/include)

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
target_include_directories(${PROJECT_NAME} PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE ${OpenCV_LIBS})


# Example: Link libraries if needed
target_link_libraries(${PROJECT_NAME} PRIVATE pqxx Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Gui Qt${QT_VERSION_MAJOR}::Charts)
