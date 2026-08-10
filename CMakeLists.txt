cmake_minimum_required(VERSION 3.21)
project(CustomUtils VERSION 1.0.0)

add_library(${PROJECT_NAME} SHARED
    src/main.cpp
    src/menu.cpp
    src/features/gameplay.cpp
    src/features/physics.cpp
    src/features/visual.cpp
    src/features/repeat_clicks.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
)
