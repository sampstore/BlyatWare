#pragma once

#include <vulkan/vulkan.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

namespace BlyatWare {

class VulkanInstance {
public:
    bool Initialize(GLFWwindow* window);
    void Shutdown();

    VkInstance GetInstance() const { return instance; }
    VkPhysicalDevice GetPhysicalDevice() const { return physicalDevice; }
    VkDevice GetDevice() const { return device; }
    VkSurfaceKHR GetSurface() const { return surface; }

    VkQueue GetGraphicsQueue() const { return graphicsQueue; }
    VkQueue GetPresentQueue() const { return presentQueue; }

    uint32_t GetGraphicsQueueFamily() const {
        return queueIndices.graphicsFamily;
    }

    uint32_t GetPresentQueueFamily() const {
        return queueIndices.presentFamily;
    }

private:
    struct QueueFamilyIndices {
        uint32_t graphicsFamily = UINT32_MAX;
        uint32_t presentFamily = UINT32_MAX;

        bool IsComplete() const {
            return graphicsFamily != UINT32_MAX &&
                   presentFamily != UINT32_MAX;
        }
    };

    bool CreateInstance();
    bool CreateSurface(GLFWwindow* window);
    bool PickPhysicalDevice();
    bool CreateLogicalDevice();

    QueueFamilyIndices FindQueueFamilies(
        VkPhysicalDevice candidate
    );

    bool CheckDeviceExtensionSupport(
        VkPhysicalDevice candidate
    );

    bool CheckSwapchainSupport(
        VkPhysicalDevice candidate
    );

private:
    VkInstance instance = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;

    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;

    VkQueue graphicsQueue = VK_NULL_HANDLE;
    VkQueue presentQueue = VK_NULL_HANDLE;

    QueueFamilyIndices queueIndices;
};

}
