cmake_minimum_required(VERSION 3.20)
project(SnowBros LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wno-unused-parameter)
endif()

find_package(SFML 3 COMPONENTS Graphics Window Audio System REQUIRED)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_executable(SnowBros ${SOURCES})
target_include_directories(SnowBros PRIVATE src)
target_link_libraries(SnowBros PRIVATE
    SFML::Graphics SFML::Window SFML::Audio SFML::System)
