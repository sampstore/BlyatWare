#pragma once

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
