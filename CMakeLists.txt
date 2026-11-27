cmake_minimum_required(VERSION 3.16)
project(CityTrafficNav CXX)
set(CMAKE_CXX_STANDARD 17)

find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)

file(GLOB_RECURSE SOURCES src/*.cpp)
add_executable(CityTrafficNav ${SOURCES})
target_include_directories(CityTrafficNav PRIVATE src)
target_link_libraries(CityTrafficNav sfml-graphics sfml-window sfml-system)
