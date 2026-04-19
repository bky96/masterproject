cmake_minimum_required(VERSION 3.17)
project(masterproject)

# Policies und Standards
cmake_policy(SET CMP0144 NEW)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOUIC ON)

# Qt finden
find_package(Qt6 COMPONENTS Core Gui Widgets Charts PrintSupport Concurrent REQUIRED)

# Externe Pfade
set(ONNXRUNTIME_DIR "${CMAKE_CURRENT_SOURCE_DIR}/ext_lib/YOLOs-CPP/onnxruntime-linux-x64-1.16.3")
list(APPEND CMAKE_PREFIX_PATH "")

qt_standard_project_setup()

# Dateien sammeln
file(GLOB HEADERS header/*.hpp)
file(GLOB SOURCES src/*.cpp)
file(GLOB UI_FILES src/*.ui)

#file(GLOB QCP_SOURCES ext_lib/QCustomplot/*.cpp)
#file(GLOB QCP_HEADERS ext_lib/QCustomplot/*.h)

# Executable erstellen
qt_add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} ${UI_FILES}) #${QCP_SOURCES} ${QCP_HEADERS}

# Subprojekte
add_subdirectory(ext_lib/libpqxx build-pqxx)
add_subdirectory(ext_lib/YOLOs-CPP)

# Include-Verzeichnisse
target_include_directories(${PROJECT_NAME} PRIVATE
    #"${CMAKE_CURRENT_SOURCE_DIR}/ext_lib/QCustomplot"
    "${CMAKE_CURRENT_SOURCE_DIR}/ext_lib/YOLOs-CPP/include"
    "${ONNXRUNTIME_DIR}/include"
    ${CMAKE_SOURCE_DIR}/header
    ${CMAKE_BINARY_DIR}/masterproject_autogen/include  # Für UI-Header
)

# Abhängigkeiten finden und verlinken
# Paho MQTT C++ Client
find_package(PahoMqttCpp REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE PahoMqttCpp::paho-mqttpp3 PahoMqttCpp::paho-mqtt3as)

# PostgreSQL
find_package(PostgreSQL REQUIRED)
target_include_directories(${PROJECT_NAME} PRIVATE ${PostgreSQL_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE ${PostgreSQL_LIBRARIES})

# Pylon
find_package(pylon REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE pylon::pylon)

# OpenCV
find_package(OpenCV REQUIRED)
target_include_directories(${PROJECT_NAME} PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE ${OpenCV_LIBS})

# Qt und andere Bibliotheken
target_link_libraries(${PROJECT_NAME} PRIVATE
    pqxx
    Qt6::Widgets
    Qt6::Core
    Qt6::Gui
    Qt6::Charts
    Qt6::PrintSupport
    Qt6::Concurrent
    "${ONNXRUNTIME_DIR}/lib/libonnxruntime.so"
#    YOLO_INCLUDE_DIR  # YOLOs-CPP-Bibliothek (falls gebaut)
)