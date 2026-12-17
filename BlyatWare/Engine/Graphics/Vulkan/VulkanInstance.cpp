#include "VulkanInstance.hpp"
#include "../../Core/Logger.hpp"

#include <vector>
#include <set>
#include <string>
#include <iostream>

namespace BlyatWare {

static const std::vector<const char*> deviceExtensions = {
    VK_KHR_SWAPCHAIN_EXTENSION_NAME
};

bool VulkanInstance::Initialize(GLFWwindow* window) {
    Logger::Info("Initializing Vulkan...");

    if (!CreateInstance())
        return false;

    if (!CreateSurface(window)) {
        Shutdown();
        return false;
    }

    if (!PickPhysicalDevice()) {
        Shutdown();
        return false;
    }

    if (!CreateLogicalDevice()) {
        Shutdown();
        return false;
    }

    Logger::Info("Vulkan device initialized!");

    return true;
}

bool VulkanInstance::CreateInstance() {
    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = "BlyatWare";
    appInfo.applicationVersion = VK_MAKE_VERSION(0, 1, 0);
    appInfo.pEngineName = "BlyatWare";
    appInfo.engineVersion = VK_MAKE_VERSION(0, 1, 0);
    appInfo.apiVersion = VK_API_VERSION_1_0;

    uint32_t extensionCount = 0;

    const char** extensions =
        glfwGetRequiredInstanceExtensions(&extensionCount);

    if (!extensions || extensionCount == 0) {
        Logger::Error("GLFW Vulkan extensions unavailable!");
        return false;
    }

    VkInstanceCreateInfo createInfo{};
    createInfo.sType =
        VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;

    createInfo.pApplicationInfo = &appInfo;
    createInfo.enabledExtensionCount = extensionCount;
    createInfo.ppEnabledExtensionNames = extensions;

    VkResult result = vkCreateInstance(
        &createInfo,
        nullptr,
        &instance
    );

    if (result != VK_SUCCESS) {
        Logger::Error("Vulkan instance creation failed!");
        return false;
    }

    Logger::Info("Vulkan instance created!");

    return true;
}

bool VulkanInstance::CreateSurface(GLFWwindow* window) {
    VkResult result = glfwCreateWindowSurface(
        instance,
        window,
        nullptr,
        &surface
    );

    if (result != VK_SUCCESS) {
        Logger::Error("Vulkan surface creation failed!");
        return false;
    }

    Logger::Info("Vulkan surface created!");

    return true;
}

VulkanInstance::QueueFamilyIndices
VulkanInstance::FindQueueFamilies(
    VkPhysicalDevice candidate
) {
    QueueFamilyIndices indices;

    uint32_t count = 0;

    vkGetPhysicalDeviceQueueFamilyProperties(
        candidate,
        &count,
        nullptr
    );

    std::vector<VkQueueFamilyProperties> families(count);

    vkGetPhysicalDeviceQueueFamilyProperties(
        candidate,
        &count,
        families.data()
    );

    for (uint32_t i = 0; i < count; ++i) {
        if (families[i].queueCount > 0 &&
            (families[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)) {
            indices.graphicsFamily = i;
        }

        VkBool32 presentSupport = VK_FALSE;

        vkGetPhysicalDeviceSurfaceSupportKHR(
            candidate,
            i,
            surface,
            &presentSupport
        );

        if (families[i].queueCount > 0 && presentSupport) {
            indices.presentFamily = i;
        }

        if (indices.IsComplete())
            break;
    }

    return indices;
}

bool VulkanInstance::CheckDeviceExtensionSupport(
    VkPhysicalDevice candidate
) {
    uint32_t count = 0;

    vkEnumerateDeviceExtensionProperties(
        candidate,
        nullptr,
        &count,
        nullptr
    );

    std::vector<VkExtensionProperties> available(count);

    vkEnumerateDeviceExtensionProperties(
        candidate,
        nullptr,
        &count,
        available.data()
    );

    for (const char* required : deviceExtensions) {
        bool found = false;

        for (const auto& extension : available) {
            if (std::string(extension.extensionName) == required) {
                found = true;
                break;
            }
        }

        if (!found)
            return false;
    }

    return true;
}

bool VulkanInstance::CheckSwapchainSupport(
    VkPhysicalDevice candidate
) {
    uint32_t formatCount = 0;
    uint32_t modeCount = 0;

    vkGetPhysicalDeviceSurfaceFormatsKHR(
        candidate,
        surface,
        &formatCount,
        nullptr
    );

    vkGetPhysicalDeviceSurfacePresentModesKHR(
        candidate,
        surface,
        &modeCount,
        nullptr
    );

    return formatCount > 0 && modeCount > 0;
}

bool VulkanInstance::PickPhysicalDevice() {
    uint32_t count = 0;

    vkEnumeratePhysicalDevices(
        instance,
        &count,
        nullptr
    );

    if (count == 0) {
        Logger::Error("No Vulkan GPU found!");
        return false;
    }

    std::vector<VkPhysicalDevice> devices(count);

    vkEnumeratePhysicalDevices(
        instance,
        &count,
        devices.data()
    );

    for (VkPhysicalDevice candidate : devices) {
        QueueFamilyIndices indices =
            FindQueueFamilies(candidate);

        if (!indices.IsComplete())
            continue;

        if (!CheckDeviceExtensionSupport(candidate))
            continue;

        if (!CheckSwapchainSupport(candidate))
            continue;

        physicalDevice = candidate;
        queueIndices = indices;

        VkPhysicalDeviceProperties properties{};

        vkGetPhysicalDeviceProperties(
            physicalDevice,
            &properties
        );

        Logger::Info(
            std::string("Selected GPU: ") +
            properties.deviceName
        );

        return true;
    }

    Logger::Error("No suitable Vulkan GPU found!");

    return false;
}

bool VulkanInstance::CreateLogicalDevice() {
    std::set<uint32_t> uniqueFamilies = {
        queueIndices.graphicsFamily,
        queueIndices.presentFamily
    };

    float priority = 1.0f;

    std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;

    for (uint32_t family : uniqueFamilies) {
        VkDeviceQueueCreateInfo queueInfo{};

        queueInfo.sType =
            VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;

        queueInfo.queueFamilyIndex = family;
        queueInfo.queueCount = 1;
        queueInfo.pQueuePriorities = &priority;

        queueCreateInfos.push_back(queueInfo);
    }

    VkPhysicalDeviceFeatures features{};

    VkDeviceCreateInfo createInfo{};

    createInfo.sType =
        VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;

    createInfo.queueCreateInfoCount =
        static_cast<uint32_t>(queueCreateInfos.size());

    createInfo.pQueueCreateInfos = queueCreateInfos.data();

    createInfo.pEnabledFeatures = &features;

    createInfo.enabledExtensionCount =
        static_cast<uint32_t>(deviceExtensions.size());

    createInfo.ppEnabledExtensionNames =
        deviceExtensions.data();

    VkResult result = vkCreateDevice(
        physicalDevice,
        &createInfo,
        nullptr,
        &device
    );

    if (result != VK_SUCCESS) {
        Logger::Error("Logical device creation failed!");
        return false;
    }

    vkGetDeviceQueue(
        device,
        queueIndices.graphicsFamily,
        0,
        &graphicsQueue
    );

    vkGetDeviceQueue(
        device,
        queueIndices.presentFamily,
        0,
        &presentQueue
    );

    Logger::Info("Logical device created!");
    Logger::Info("Graphics and Present queues ready!");

    return true;
}

void VulkanInstance::Shutdown() {
    if (device != VK_NULL_HANDLE) {
        vkDeviceWaitIdle(device);
        vkDestroyDevice(device, nullptr);
        device = VK_NULL_HANDLE;
    }

    graphicsQueue = VK_NULL_HANDLE;
    presentQueue = VK_NULL_HANDLE;

    if (surface != VK_NULL_HANDLE) {
        vkDestroySurfaceKHR(
            instance,
            surface,
            nullptr
        );

        surface = VK_NULL_HANDLE;
    }

    if (instance != VK_NULL_HANDLE) {
        vkDestroyInstance(instance, nullptr);
        instance = VK_NULL_HANDLE;
    }

    physicalDevice = VK_NULL_HANDLE;
}

}
