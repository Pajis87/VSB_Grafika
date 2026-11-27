cmake_minimum_required(VERSION 3.20)
project(VSB_Grafika LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

file(GLOB PROJECT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/CustomObjects/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/CustomObjects/*.h"

    "${CMAKE_CURRENT_SOURCE_DIR}/Src/Managers/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/Managers/*.h"

    "${CMAKE_CURRENT_SOURCE_DIR}/Src/Materials/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/Materials/*.h"

    "${CMAKE_CURRENT_SOURCE_DIR}/Src/Lights/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/Lights/*.h"

    "${CMAKE_CURRENT_SOURCE_DIR}/Src/Helpers/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/Helpers/*.h"

    "${CMAKE_CURRENT_SOURCE_DIR}/Src/Helpers/Transforms/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/Helpers/Transforms/*.h"

    "${CMAKE_CURRENT_SOURCE_DIR}/Src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/*.h"
)

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

# 3. Point CMake (and CLion's indexer) to your headers
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/Src
    ${CMAKE_CURRENT_SOURCE_DIR}/Src/CustomObjects
    ${CMAKE_CURRENT_SOURCE_DIR}/Src/Managers
    ${CMAKE_CURRENT_SOURCE_DIR}/Src/Materials
    ${CMAKE_CURRENT_SOURCE_DIR}/Src/Lights
    ${CMAKE_CURRENT_SOURCE_DIR}/Src/Helpers
    ${CMAKE_CURRENT_SOURCE_DIR}/Src/Helpers/Transforms
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/glad/include
)

# 4. Link libraries to your executable
target_link_libraries(${PROJECT_NAME} PRIVATE
    OpenGL::GL
    glfw
    glm::glm
)