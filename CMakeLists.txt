cmake_minimum_required(VERSION 3.16)
project(CConvert LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find wxWidgets (add more components like net, xml, html, etc. if needed)
find_package(wxWidgets REQUIRED COMPONENTS core base)
include(${wxWidgets_USE_FILE})

# Collect every source and header in the root directory
file(GLOB SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
)

# WIN32 makes it a GUI app on Windows (no console window);
# MACOSX_BUNDLE makes it a proper .app on macOS. Both are ignored elsewhere.
add_executable(${PROJECT_NAME} WIN32 MACOSX_BUNDLE ${SOURCES})

target_link_libraries(${PROJECT_NAME} PRIVATE ${wxWidgets_LIBRARIES})

# `make run` builds the app if needed, then launches it
add_custom_target(run
    COMMAND $<TARGET_FILE:${PROJECT_NAME}>
    DEPENDS ${PROJECT_NAME}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    USES_TERMINAL
    COMMENT "Running ${PROJECT_NAME}"
)
