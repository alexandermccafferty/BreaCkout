cmake_minimum_required(VERSION 3.15)

# Name of your project
project(breakoutProject VERSION 1.0 LANGUAGES CXX)

# Enforce your C++17 standard requirements
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#locate sdl2 package
find_package(SDL2 REQUIRED)

# Bundle all your source files together into a single target executable
add_executable(Breakout 
    main.cpp
    entity.h
    EntityClass.cpp
    BrickClass.cpp
    gameObjects.h
)

# Link SDL2
target_include_directories(Breakout PRIVATE ${SDL2_INCLUDE_DIRS})
target_link_libraries(Breakout PRIVATE SDL2::SDL2main SDL2::SDL2)