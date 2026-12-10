cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
project(hyou-gui)

option(HYOU_BUILD_EXAMPLES "Build examples" ON)

if (NOT CURRENT_CPM_VERSION)
    include(cmake/CPM.cmake)
endif()

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_library(${PROJECT_NAME} STATIC ${SOURCES})
target_include_directories(${PROJECT_NAME} PUBLIC "include")

if (HYOU_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()