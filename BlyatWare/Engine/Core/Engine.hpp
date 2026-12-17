#pragma once

#include <GLFW/glfw3.h>

#include "../Graphics/Vulkan/VulkanInstance.hpp"

namespace BlyatWare {

class Engine {
public:
    bool Initialize();
    void Run();
    void Shutdown();

private:
    GLFWwindow* window = nullptr;
    VulkanInstance vulkan;

    bool running = false;
};

}
