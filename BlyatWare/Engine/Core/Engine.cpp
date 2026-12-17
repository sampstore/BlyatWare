#include "Engine.hpp"
#include "Logger.hpp"

namespace BlyatWare {

bool Engine::Initialize() {
    Logger::Info("Starting BlyatWare...");

    if (!glfwInit()) {
        Logger::Error("GLFW initialization failed!");
        return false;
    }

    if (!glfwVulkanSupported()) {
        Logger::Error("Vulkan is not supported!");
        glfwTerminate();
        return false;
    }

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

    window = glfwCreateWindow(
        1280,
        720,
        "BlyatWare Engine",
        nullptr,
        nullptr
    );

    if (!window) {
        Logger::Error("Window creation failed!");
        glfwTerminate();
        return false;
    }

    if (!vulkan.Initialize(window)) {
        Shutdown();
        return false;
    }

    running = true;

    Logger::Info("BlyatWare started successfully!");

    return true;
}

void Engine::Run() {
    while (running && !glfwWindowShouldClose(window)) {
        glfwPollEvents();
    }
}

void Engine::Shutdown() {
    Logger::Info("Shutting down BlyatWare...");

    vulkan.Shutdown();

    if (window) {
        glfwDestroyWindow(window);
        window = nullptr;
    }

    glfwTerminate();

    running = false;

    Logger::Info("BlyatWare stopped.");
}

}
