cmake_minimum_required(VERSION 3.10)
project(Snake)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

include_directories(
    ${PROJECT_SOURCE_DIR}/src
)

file(GLOB SOURCES 
    "src/*.cpp"
)

add_executable(Snake ${SOURCES})
target_link_libraries(Snake PRIVATE raylib)