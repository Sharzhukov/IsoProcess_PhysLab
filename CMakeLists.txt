cmake_minimum_required(VERSION 3.25)

project(IsoProcessLab
    VERSION 0.1.0
    DESCRIPTION "Simulator isoprocess for C++17 & GUI RayLib, for Physics lab."
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ISOPROCESS_BUILD_GUI "Build the Raylib desktop application" ON)
include(CTest)

add_library(isoprocess_model STATIC isoprocess.cpp)
target_include_directories(isoprocess_model PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

if(ISOPROCESS_BUILD_GUI)
    include(FetchContent)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(raylib)

    add_executable(isoprocess_lab main.cpp)
    target_link_libraries(isoprocess_lab PRIVATE isoprocess_model raylib)

    if(APPLE)
        target_link_libraries(isoprocess_lab PRIVATE "-framework IOKit" "-framework Cocoa" "-framework OpenGL")
    endif()
endif()

if(BUILD_TESTING)
    add_executable(isoprocess_model_test isoprocess_test.cpp)
    target_link_libraries(isoprocess_model_test PRIVATE isoprocess_model)
    add_test(NAME isoprocess_model COMMAND isoprocess_model_test)
endif()
