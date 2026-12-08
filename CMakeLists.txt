cmake_minimum_required(VERSION 3.16)
project(integration LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

find_package(OpenMP REQUIRED)

add_library(core STATIC
    src/grid.cpp
    src/legendere.cpp
    src/convergence.cpp
    src/extrema.cpp
    src/integration.cpp
    src/experiments.cpp
)

target_include_directories(core PUBLIC include)

add_executable(app src/main.cpp src/function.cpp src/io.cpp)
target_link_libraries(app PRIVATE core)

if(OpenMP_CXX_FOUND)
    target_link_libraries(core PUBLIC OpenMP::OpenMP_CXX)
endif()

target_compile_options(core PRIVATE -Wall -Wextra -Wpedantic)
target_compile_options(app PRIVATE -Wall -Wextra -Wpedantic)

target_compile_options(core PRIVATE $<$<NOT:$<CONFIG:Debug>>:-Werror>)
target_compile_options(app PRIVATE $<$<NOT:$<CONFIG:Debug>>:-Werror>)

target_compile_options(core PRIVATE $<$<CONFIG:Debug>:-fno-omit-frame-pointer>)
target_compile_options(app PRIVATE $<$<CONFIG:Debug>:-fno-omit-frame-pointer>)

target_compile_options(core PRIVATE $<$<CONFIG:Release>:-march=native>)
target_compile_options(app PRIVATE $<$<CONFIG:Release>:-march=native>)