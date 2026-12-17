cmake_minimum_required(VERSION 3.20)

project(BlyatWare VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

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

# Compile GLSL shaders to SPIR-V as part of the normal build.
find_program(
    GLSLC_EXECUTABLE
    NAMES glslc
    HINTS "$ENV{VULKAN_SDK}/Bin" "$ENV{VULKAN_SDK}/bin"
    REQUIRED
)

set(BLYATWARE_SHADER_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Shaders")
set(BLYATWARE_SHADER_BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}/shaders")

set(BLYATWARE_SHADER_SOURCES
    "${BLYATWARE_SHADER_SOURCE_DIR}/basic.vert"
    "${BLYATWARE_SHADER_SOURCE_DIR}/basic.frag"
)

set(BLYATWARE_SHADER_BINARIES)

foreach(SHADER ${BLYATWARE_SHADER_SOURCES})
    get_filename_component(SHADER_NAME "${SHADER}" NAME)
    set(SHADER_OUTPUT "${BLYATWARE_SHADER_BINARY_DIR}/${SHADER_NAME}.spv")

    add_custom_command(
        OUTPUT "${SHADER_OUTPUT}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${BLYATWARE_SHADER_BINARY_DIR}"
        COMMAND "${GLSLC_EXECUTABLE}" "${SHADER}" -o "${SHADER_OUTPUT}"
        DEPENDS "${SHADER}"
        COMMENT "Compiling shader ${SHADER_NAME}"
        VERBATIM
    )

    list(APPEND BLYATWARE_SHADER_BINARIES "${SHADER_OUTPUT}")
endforeach()

add_custom_target(BlyatWareShaders ALL DEPENDS ${BLYATWARE_SHADER_BINARIES})

add_executable(BlyatWare
    Engine/main.cpp
    Engine/Core/Engine.cpp
    Engine/Core/Logger.cpp
    Engine/Graphics/Vulkan/VulkanInstance.cpp
)

add_dependencies(BlyatWare BlyatWareShaders)

target_include_directories(BlyatWare PRIVATE Engine)

target_compile_definitions(BlyatWare PRIVATE
    BLYATWARE_SHADER_DIR="${BLYATWARE_SHADER_BINARY_DIR}"
)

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
