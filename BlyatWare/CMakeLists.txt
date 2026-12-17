cmake_minimum_required(VERSION 3.20)

project(BlyatWare VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
)

FetchContent_MakeAvailable(glfw)

find_package(Vulkan REQUIRED)

add_executable(BlyatWare
    Engine/main.cpp
    Engine/Core/Engine.cpp
    Engine/Core/Logger.cpp
    Engine/Graphics/Vulkan/VulkanInstance.cpp
)

target_include_directories(BlyatWare PRIVATE Engine)

target_link_libraries(BlyatWare PRIVATE
    glfw
    Vulkan::Vulkan
)

if(MSVC)
    target_compile_options(BlyatWare PRIVATE /W4)
else()
    target_compile_options(BlyatWare PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()
