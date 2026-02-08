cmake_minimum_required(VERSION 3.16)

project(FurnitureManagement VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Sql)

# Enable automoc, autorcc, autouic
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Source files
set(SOURCES
    main.cpp
    mainwindow.cpp
    furnituredialog.cpp
    dialogs.cpp
)

set(HEADERS
    mainwindow.h
    furnituredialog.h
    suplierdialogs.h
)

# Create executable
add_executable(${PROJECT_NAME}
    ${SOURCES}
    ${HEADERS}
    materialdialog.h
    logindialog.h
    orderdialog.h
)

# Link Qt libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Sql
)

# Copy database file to build directory
configure_file(${CMAKE_SOURCE_DIR}/furniture.db ${CMAKE_BINARY_DIR}/furniture.db COPYONLY)

# Install
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)
