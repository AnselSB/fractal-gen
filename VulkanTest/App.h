#pragma once
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include <iostream>
#include <stdexcept>
#include <cstdlib>
#include <vector>
#include <optional>
#include "InputHandler.h"
struct QueueFamilyIndices {
    std::optional<uint32_t> graphicsFamily;
    std::optional<uint32_t> presentFamily;
    bool isComplete() {
        return graphicsFamily.has_value() && presentFamily.has_value();
    }
};

struct SwapChainSupportDetails {
    VkSurfaceCapabilitiesKHR capabilities;
    std::vector<VkSurfaceFormatKHR> formats;
    std::vector<VkPresentModeKHR> presentModes;
    
};


class App {
public:
    void run();

    std::vector<const char*> getRequiredExtensions();

    VkDevice device;
    bool isResized;

private:
    
    // members
    GLFWwindow* window;

    VkQueue graphicsQueue;

    VkQueue presentQueue;
    
    VkInstance instance;

    VkDebugUtilsMessengerEXT debugMessenger;

    VkSurfaceKHR surface;

    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;

    VkSwapchainKHR swapChain;

    std::vector<VkImage> swapChainImages;

    VkFormat swapChainImageFormat;

    VkExtent2D swapChainExtent;

    std::vector<VkImageView> swapChainImageViews;

    VkRenderPass renderPass;

    VkPipelineLayout pipelineLayout;

    VkPipeline graphicsPipeline;

    std::vector<VkFramebuffer> swapChainFrameBuffers;

    VkCommandPool commandPool;

    uint32_t currentFrame = 0;

    // make this to be a vector so we can have multiple buffers and sync objects for each frame that is written by the cpu
    std::vector<VkCommandBuffer>commandBuffers;

    std::vector<VkSemaphore> imageAvailableSemaphores;

    std::vector<VkSemaphore>renderFinishedSemaphores;

    std::vector<VkFence> inFlightFences;

    VkBuffer vertexBuffer;

    VkDeviceMemory vertexBufferMemory;

    void createBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties, VkBuffer &buffer, VkDeviceMemory &bufferMemory);



    // methods
    void initWindow();

    SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device);
    
    void initVulkan();

    void setupDebugMessenger();

    void createRenderPass();

    VkSurfaceFormatKHR chooseSwapFormat(const std::vector<VkSurfaceFormatKHR> &availableFormats);

    VkPresentModeKHR choosePresentMode(const std::vector<VkPresentModeKHR>& availableModes);

    VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR &capabilities);

    void createSwapChain();
    
    void mainLoop();

    void cleanup();

    void createInstance();

    void createSurface();

    bool checkValidationLayerSupport();

    void populateMessengerCreate(VkDebugUtilsMessengerCreateInfoEXT* createInfo);

    void pickPhysicalDevice();

    int getDeviceScore(VkPhysicalDevice device);

    void createLogicalDevice();

    QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device);

    void createImageViews(); 

    void createGraphicsPipeline();

    void createFrameBuffers();   

    void createCommandPool();

    void createVertexBuffer();

    void createCommandBuffers();

    void createSyncObjects();

    void readCommandBuffer(VkCommandBuffer commandBuffer, uint32_t imageIndex);

    void drawFrame();

    VkShaderModule createShaderModule(const std::vector<char> &code);

    void recreateSwapChain();

    void cleanupSwapChain();

    uint32_t findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);

    void copyBuffer(VkBuffer srcBuffer, VkBuffer destBuffer, VkDeviceSize size);
   
    
    // I will have to look over this another time, I am too tired
    static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
        VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
        VkDebugUtilsMessageTypeFlagsEXT messageType,
        const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
        void* pUserData) {

        std::cerr << "validation layer: " << pCallbackData->pMessage << std::endl;

        return VK_FALSE;

    }
};