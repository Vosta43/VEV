// VEV (Vosta's Easy Vulkan) — header-only wrapper to simplify Vulkan boilerplate.
// Version 1.1
// You can drop this header file directly into your Vulkan project,
// or modify it however you like.
// Note: this project requires VMA to work.

#pragma once

// Platform detection
#if defined(_WIN32)
    #define VEV_PLATFORM_WINDOWS
    #define WIN32_LEAN_AND_MEAN
    #define NOMINMAX
    #define VK_USE_PLATFORM_WIN32_KHR
    #include <windows.h>
#elif defined(__linux__)
    #define VEV_PLATFORM_LINUX
    #define VK_USE_PLATFORM_XLIB_KHR
#elif defined(__APPLE__)
    #define VEV_PLATFORM_MACOS
    #define VK_USE_PLATFORM_MACOS_MVK
#endif

#include <vulkan/vulkan.h>
#include <vk_mem_alloc.h>

#include <vector>
#include <string>
#include <stdexcept>
#include <cstdint>
#include <algorithm>
#include <fstream>

namespace vev {

// Error handling

[[noreturn]] inline void vk_throw(VkResult res, const char* expr, const char* file, int line) {
    std::string msg = std::string("Vulkan error ") + std::to_string(res)
                    + " at " + file + ":" + std::to_string(line)
                    + " => " + expr;
    throw std::runtime_error(msg);
}

#define VEV_CHECK(expr) do {                          \
    VkResult _vevRes = (expr);                         \
    if (_vevRes != VK_SUCCESS)                         \
        ::vev::vk_throw(_vevRes, #expr, __FILE__, __LINE__); \
} while (0)

// ============================================================================
// Structs
// ============================================================================

struct InstanceConfig {
    const char*              appName       = "VEV App";
    uint32_t                 appVersion    = VK_MAKE_VERSION(1, 0, 0);
    const char*              engineName    = "VEV";
    uint32_t                 engineVersion = VK_MAKE_VERSION(1, 0, 0);
    uint32_t                 apiVersion    = VK_API_VERSION_1_0;
    std::vector<const char*> extensions;
    std::vector<const char*> layers;
};

struct QueueFamilies {
    uint32_t graphics = UINT32_MAX;
    uint32_t present  = UINT32_MAX;

    bool complete() const {
        return graphics != UINT32_MAX && present != UINT32_MAX;
    }
};

struct LogicalDeviceConfig {
    VkPhysicalDevice          physicalDevice;
    QueueFamilies             queueFamilies;
    std::vector<const char*>  extensions = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };
    VkPhysicalDeviceFeatures  features   = { };
};

struct LogicalDevice {
    VkDevice device   = VK_NULL_HANDLE;
    VkQueue  graphics = VK_NULL_HANDLE;
    VkQueue  present  = VK_NULL_HANDLE;
};

struct SwapchainSupport {
    VkSurfaceCapabilitiesKHR        capabilities;
    std::vector<VkSurfaceFormatKHR> formats;
    std::vector<VkPresentModeKHR>   presentModes;
};

struct SwapchainConfig {
    VkPhysicalDevice physicalDevice;
    VkDevice         device;
    VkSurfaceKHR     surface;
    QueueFamilies    queueFamilies;
    uint32_t         desiredWidth  = 800;
    uint32_t         desiredHeight = 600;
    VkPresentModeKHR presentMode   = VK_PRESENT_MODE_FIFO_KHR;
};

struct Swapchain {
    VkSwapchainKHR       handle = VK_NULL_HANDLE;
    VkFormat             format = VK_FORMAT_UNDEFINED;
    VkExtent2D           extent = { };
    std::vector<VkImage> images;
};

struct ImageViewConfig {
    VkDevice           device      = VK_NULL_HANDLE;
    VkImage            image       = VK_NULL_HANDLE;
    VkFormat           format      = VK_FORMAT_UNDEFINED;
    VkImageAspectFlags aspectFlags = VK_IMAGE_ASPECT_COLOR_BIT;
};

struct DepthImage {
    VkImage        image      = VK_NULL_HANDLE;
    VkImageView    imageView  = VK_NULL_HANDLE;
    VmaAllocation  allocation = VK_NULL_HANDLE;
};

struct TextureImage {
    VkImage        image      = VK_NULL_HANDLE;
    VkImageView    imageView  = VK_NULL_HANDLE;
    VmaAllocation  allocation = VK_NULL_HANDLE;
    VkFormat       format     = VK_FORMAT_UNDEFINED;
    VkExtent2D     extent     = {};
};

struct SamplerConfig {
    VkDevice    device                = VK_NULL_HANDLE;
    VkFilter    magFilter             = VK_FILTER_LINEAR;
    VkFilter    minFilter            = VK_FILTER_LINEAR;
    VkSamplerAddressMode addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    VkSamplerAddressMode addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    uint32_t mipLevels                = 1;
    bool     anisotropy               = false;
};

struct RenderPassConfig {
    VkDevice      device      = VK_NULL_HANDLE;
    VkFormat      format      = VK_FORMAT_UNDEFINED;
    VkFormat      depthFormat = VK_FORMAT_UNDEFINED;
    VkImageLayout finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
};

struct FramebufferConfig {
    VkDevice     device         = VK_NULL_HANDLE;
    VkRenderPass renderPass     = VK_NULL_HANDLE;
    VkImageView  imageView      = VK_NULL_HANDLE;
    VkImageView  depthImageView = VK_NULL_HANDLE;
    VkExtent2D   extent     = {};
};

struct ShaderModuleConfig {
    VkDevice    device   = VK_NULL_HANDLE;
    const char* filepath = nullptr;
};

struct PipelineConfig {
    VkDevice                                       device     = VK_NULL_HANDLE;
    VkRenderPass                                   renderPass = VK_NULL_HANDLE;
    VkShaderModule                                 vertShader = VK_NULL_HANDLE;
    VkShaderModule                                 fragShader = VK_NULL_HANDLE;
    VkExtent2D                                     extent     = {};
    bool                                           depthTest  = true;

    std::vector<VkVertexInputBindingDescription>   bindingDescs;
    std::vector<VkVertexInputAttributeDescription> attributeDescs;
    std::vector<VkDescriptorSetLayout>             setLayouts;
    VkPushConstantRange                           pushConstantRange = {};
};

struct Pipeline {
    VkPipelineLayout layout = VK_NULL_HANDLE;
    VkPipeline       handle = VK_NULL_HANDLE;
};

struct CommandPoolConfig {
    VkDevice device      = VK_NULL_HANDLE;
    uint32_t queueFamily = 0;
};

struct CommandBufferConfig {
    VkDevice      device      = VK_NULL_HANDLE;
    VkCommandPool commandPool = VK_NULL_HANDLE;
    uint32_t      count       = 1;
};

struct DrawBatch {
    VkPipeline                   pipeline = VK_NULL_HANDLE;
    VkPipelineLayout             pipelineLayout = VK_NULL_HANDLE;
    std::vector<VkDescriptorSet> descriptorSets;
    std::vector<VkBuffer>        vertexBuffers;
    std::vector<VkDeviceSize>    vertexOffsets;
    VkBuffer                     indexBuffer = VK_NULL_HANDLE;
    uint32_t                     vertexCount = 0;
    uint32_t                     indexCount = 0;
    const void*                  pushData = nullptr;
    uint32_t                     pushSize = 0;
};

struct DrawRecordConfig {
    VkCommandBuffer              commandBuffer;
    VkRenderPass                 renderPass;
    VkFramebuffer                framebuffer;
    VkPipeline                   pipeline;
    VkPipelineLayout             pipelineLayout = VK_NULL_HANDLE;
    std::vector<VkDescriptorSet> descriptorSets;
    VkExtent2D                   extent;
    VkClearColorValue            clearColor = { { 0.0f, 0.0f, 0.0f, 1.0f } };
    float                        clearDepth = 1.0f;
    std::vector<VkBuffer>        vertexBuffers;
    std::vector<VkDeviceSize>    vertexOffsets;
    VkBuffer                     indexBuffer = VK_NULL_HANDLE;
    uint32_t                     vertexCount = 3;
    uint32_t                     indexCount  = 0;
    std::vector<DrawBatch>       batches;
    const void*                  pushData = nullptr;
    uint32_t                     pushSize = 0;

};

struct SyncObjects {
    VkSemaphore imageAvailable = VK_NULL_HANDLE;
    VkSemaphore renderFinished = VK_NULL_HANDLE;
    VkFence     inFlight       = VK_NULL_HANDLE;
};

struct SyncConfig {
    VkDevice device = VK_NULL_HANDLE;
    uint32_t maxFrames = 2;
};

struct PresentConfig {
    VkDevice                     device;
    VkSwapchainKHR               swapchain;
    VkQueue                      presentQueue;
    VkQueue                      graphicsQueue;
    VkCommandBuffer              commandBuffer;
    VkPipeline                   pipeline;
    VkPipelineLayout             pipelineLayout = VK_NULL_HANDLE;
    std::vector<VkDescriptorSet> descriptorSets;
    std::vector<VkFramebuffer>   framebuffers;
    VkRenderPass                 renderPass;
    VkExtent2D                   extent;
    VkClearColorValue            clearColor = { 0.0f, 0.0f, 0.0f, 1.0f };
    float                        clearDepth     = 1.0f;
    std::vector<VkBuffer>        vertexBuffers;
    std::vector<VkDeviceSize>    vertexOffsets;
    VkBuffer                     indexBuffer = VK_NULL_HANDLE;
    uint32_t                     vertexCount = 3;
    uint32_t                     indexCount  = 0;
    std::vector<DrawBatch>       batches;
    const void*                  pushData = nullptr;
    uint32_t                     pushSize = 0;
};

struct VulkanContextConfig {
    VkInstance       instance;
    VkSurfaceKHR     surface;
    uint32_t         width              = 800;
    uint32_t         height             = 600;
    bool             depth              = true;
    uint32_t         maxFramesInFlight  = 2;
    VkClearColorValue clearColor = { { 0.0f, 0.0f, 0.0f, 1.0f } };
};

struct VulkanCore {
    VkInstance       instance;
    VkSurfaceKHR     surface;
    VkPhysicalDevice physicalDevice;
    LogicalDevice    device;
    VmaAllocator     allocator;
};

struct VulkanWindow {
    Swapchain                  swapchain;
    std::vector<VkImageView>   swapchainImageViews;
    DepthImage                 depthImage;
    VkRenderPass               renderPass;
    std::vector<VkFramebuffer> framebuffers;
    VkExtent2D                 extent;
    bool                       hasDepth = true;
};

struct VulkanFrame {
    VkCommandPool                commandPool;
    std::vector<VkCommandBuffer> commandBuffers;
    std::vector<SyncObjects>     syncs;
    uint32_t                     maxFramesInFlight = 2;
    uint32_t                     currentFrame      = 0;
};

struct VulkanContext {
    VulkanCore   core;
    VulkanWindow window;
    VulkanFrame  frame;
};

struct AllocatorConfig {
    VkInstance       instance;
    VkPhysicalDevice physicalDevice;
    VkDevice         device;
    VkFlags          flags = 0;  // e.g. VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT
};

struct Buffer {
    VkBuffer          handle     = VK_NULL_HANDLE;
    VmaAllocation     allocation = VK_NULL_HANDLE;
    VmaAllocationInfo allocInfo  = {};  // size, offset, pMappedData filled after create
};

struct DescriptorSetLayoutConfig {
    VkDevice                                  device = VK_NULL_HANDLE;
    std::vector<VkDescriptorSetLayoutBinding> bindings;
};

struct DescriptorPoolConfig {
    VkDevice                          device = VK_NULL_HANDLE;
    uint32_t                          maxSets = 1;
    std::vector<VkDescriptorPoolSize> poolSizes;
};


// ============================================================================
// Functions
// ============================================================================

inline VkInstance createInstance(const InstanceConfig& config = {}) {
    VkApplicationInfo appInfo = {};
    appInfo.sType              = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName   = config.appName;
    appInfo.applicationVersion = config.appVersion;
    appInfo.pEngineName        = config.engineName;
    appInfo.engineVersion      = config.engineVersion;
    appInfo.apiVersion         = config.apiVersion;

    VkInstanceCreateInfo createInfo = {};
    createInfo.sType                   = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo        = &appInfo;
    createInfo.enabledExtensionCount   = static_cast<uint32_t>(config.extensions.size());
    createInfo.ppEnabledExtensionNames = config.extensions.data();
    createInfo.enabledLayerCount       = static_cast<uint32_t>(config.layers.size());
    createInfo.ppEnabledLayerNames     = config.layers.data();

    VkInstance instance = VK_NULL_HANDLE;
    VEV_CHECK(vkCreateInstance(&createInfo, nullptr, &instance));
    return instance;
}

inline VkPhysicalDevice pickPhysicalDevice(VkInstance instance) {
    uint32_t count = 0;
    vkEnumeratePhysicalDevices(instance, &count, nullptr);
    if (count == 0)
        throw std::runtime_error("No Vulkan-capable GPU found");

    std::vector<VkPhysicalDevice> devices(count);
    vkEnumeratePhysicalDevices(instance, &count, devices.data());

    for (auto& device : devices) {
        VkPhysicalDeviceProperties props;
        vkGetPhysicalDeviceProperties(device, &props);
        if (props.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
            return device;
    }
    return devices[0];
}

inline QueueFamilies findQueueFamilies(VkPhysicalDevice device, VkSurfaceKHR surface) {
    uint32_t count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(device, &count, nullptr);
    std::vector<VkQueueFamilyProperties> families(count);
    vkGetPhysicalDeviceQueueFamilyProperties(device, &count, families.data());

    QueueFamilies result;
    for (uint32_t i = 0; i < count; i++) {
        if (families[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)
            result.graphics = i;

        VkBool32 presentSupport = VK_FALSE;
        vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &presentSupport);
        if (presentSupport)
            result.present = i;

        if (result.complete())
            break;
    }

    if (result.graphics == UINT32_MAX)
        throw std::runtime_error("No graphics queue family found");
    if (result.present == UINT32_MAX)
        throw std::runtime_error("No present queue family found");

    return result;
}

inline VkFormat findDepthFormat(VkPhysicalDevice physicalDevice) {
    std::vector<VkFormat> candidates = {
        VK_FORMAT_D32_SFLOAT,
        VK_FORMAT_D32_SFLOAT_S8_UINT,
        VK_FORMAT_D24_UNORM_S8_UINT,
    };
    for (auto format : candidates) {
        VkFormatProperties props;
        vkGetPhysicalDeviceFormatProperties(physicalDevice, format, &props);
        if (props.optimalTilingFeatures & VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT)
            return format;
    }
    throw std::runtime_error("No supported depth format found");
}

inline LogicalDevice createLogicalDevice(const LogicalDeviceConfig& config) {
    float queuePriority = 1.0f;

    std::vector<uint32_t> uniqueFamilies = { config.queueFamilies.graphics };
    if (config.queueFamilies.present != config.queueFamilies.graphics)
        uniqueFamilies.push_back(config.queueFamilies.present);

    std::vector<VkDeviceQueueCreateInfo> queueInfos;
    for (auto family : uniqueFamilies) {
        VkDeviceQueueCreateInfo info = {};
        info.sType            = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        info.queueFamilyIndex = family;
        info.queueCount       = 1;
        info.pQueuePriorities = &queuePriority;
        queueInfos.push_back(info);
    }

    VkDeviceCreateInfo createInfo = { };
    createInfo.sType                   = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    createInfo.queueCreateInfoCount    = static_cast<uint32_t>(queueInfos.size());
    createInfo.pQueueCreateInfos       = queueInfos.data();
    createInfo.enabledExtensionCount   = static_cast<uint32_t>(config.extensions.size());
    createInfo.ppEnabledExtensionNames = config.extensions.data();
    createInfo.pEnabledFeatures        = &config.features;

    LogicalDevice result;
    VEV_CHECK(vkCreateDevice(config.physicalDevice, &createInfo, nullptr, &result.device));
    vkGetDeviceQueue(result.device, config.queueFamilies.graphics, 0, &result.graphics);
    vkGetDeviceQueue(result.device, config.queueFamilies.present,  0, &result.present);

    return result;
}

inline SwapchainSupport querySwapchainSupport(VkPhysicalDevice device, VkSurfaceKHR surface) {
    SwapchainSupport support;
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface, &support.capabilities);

    uint32_t count = 0;
    vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &count, nullptr);
    support.formats.resize(count);
    vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &count, support.formats.data());

    vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &count, nullptr);
    support.presentModes.resize(count);
    vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &count, support.presentModes.data());

    return support;
}

inline Swapchain createSwapchain(const SwapchainConfig& config) {
    SwapchainSupport support = querySwapchainSupport(config.physicalDevice, config.surface);

    VkSurfaceFormatKHR surfaceFormat = support.formats[0];
    for (auto& format : support.formats) {
        if (format.format == VK_FORMAT_B8G8R8A8_SRGB && format.colorSpace == VK_COLORSPACE_SRGB_NONLINEAR_KHR) {
            surfaceFormat = format;
            break;
        }
    }

    VkPresentModeKHR presentMode = config.presentMode;

    VkExtent2D extent = support.capabilities.currentExtent;
    if (extent.width == UINT32_MAX) {
        extent.width  = (std::max)(support.capabilities.minImageExtent.width,  (std::min)(config.desiredWidth,  support.capabilities.maxImageExtent.width));
        extent.height = (std::max)(support.capabilities.minImageExtent.height, (std::min)(config.desiredHeight, support.capabilities.maxImageExtent.height));
    }

    // +1 for triple buffering: keeps the GPU pipeline fed without stalling on vkAcquireNextImage.
    uint32_t imageCount = support.capabilities.minImageCount + 1;
    if (support.capabilities.maxImageCount > 0 && imageCount > support.capabilities.maxImageCount)
        imageCount = support.capabilities.maxImageCount;

    VkSwapchainCreateInfoKHR createInfo = {};
    createInfo.sType            = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    createInfo.surface          = config.surface;
    createInfo.minImageCount    = imageCount;
    createInfo.imageFormat      = surfaceFormat.format;
    createInfo.imageColorSpace  = surfaceFormat.colorSpace;
    createInfo.imageExtent      = extent;
    createInfo.imageArrayLayers = 1;
    createInfo.imageUsage       = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

    uint32_t families[] = { config.queueFamilies.graphics, config.queueFamilies.present };
    if (config.queueFamilies.graphics != config.queueFamilies.present) {
        createInfo.imageSharingMode      = VK_SHARING_MODE_CONCURRENT;
        createInfo.queueFamilyIndexCount = 2;
        createInfo.pQueueFamilyIndices   = families;
    } else {
        createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    }

    createInfo.preTransform   = support.capabilities.currentTransform;
    createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    createInfo.presentMode    = presentMode;
    createInfo.clipped        = VK_TRUE;
    createInfo.oldSwapchain   = VK_NULL_HANDLE;

    Swapchain result;
    result.format = surfaceFormat.format;
    result.extent = extent;
    VEV_CHECK(vkCreateSwapchainKHR(config.device, &createInfo, nullptr, &result.handle));

    uint32_t count = 0;
    vkGetSwapchainImagesKHR(config.device, result.handle, &count, nullptr);
    result.images.resize(count);
    vkGetSwapchainImagesKHR(config.device, result.handle, &count, result.images.data());

    return result;
}

inline VkImageView createImageView(const ImageViewConfig& config) {
    VkImageViewCreateInfo createInfo = {};
    createInfo.sType                           = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    createInfo.image                           = config.image;
    createInfo.viewType                        = VK_IMAGE_VIEW_TYPE_2D;
    createInfo.format                          = config.format;
    createInfo.components.r                    = VK_COMPONENT_SWIZZLE_IDENTITY;
    createInfo.components.g                    = VK_COMPONENT_SWIZZLE_IDENTITY;
    createInfo.components.b                    = VK_COMPONENT_SWIZZLE_IDENTITY;
    createInfo.components.a                    = VK_COMPONENT_SWIZZLE_IDENTITY;
    createInfo.subresourceRange.aspectMask     = config.aspectFlags;
    createInfo.subresourceRange.baseMipLevel   = 0;
    createInfo.subresourceRange.levelCount     = 1;
    createInfo.subresourceRange.baseArrayLayer = 0;
    createInfo.subresourceRange.layerCount     = 1;

    VkImageView imageView = VK_NULL_HANDLE;
    VEV_CHECK(vkCreateImageView(config.device, &createInfo, nullptr, &imageView));
    return imageView;
}

inline DepthImage createDepthImage(VmaAllocator allocator, VkDevice device, VkExtent2D extent, VkFormat format) {
    VkImageCreateInfo imageInfo = {};
    imageInfo.sType       = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    imageInfo.imageType   = VK_IMAGE_TYPE_2D;
    imageInfo.format      = format;
    imageInfo.extent      = { extent.width, extent.height, 1 };
    imageInfo.mipLevels   = 1;
    imageInfo.arrayLayers = 1;
    imageInfo.samples     = VK_SAMPLE_COUNT_1_BIT;
    imageInfo.tiling      = VK_IMAGE_TILING_OPTIMAL;
    imageInfo.usage       = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;

    VmaAllocationCreateInfo allocInfo = {};
    allocInfo.usage = VMA_MEMORY_USAGE_AUTO;

    DepthImage result;
    VkResult res = vmaCreateImage(allocator, &imageInfo, &allocInfo, &result.image, &result.allocation, nullptr);
    if (res != VK_SUCCESS)
        throw std::runtime_error("Failed to create depth image via VMA");
            result.imageView = createImageView({
                .device = device,
                .image = result.image,
                .format = format,
                .aspectFlags = VK_IMAGE_ASPECT_DEPTH_BIT,
            });
    return result;
}

inline void destroyDepthImage(VmaAllocator allocator, VkDevice device, DepthImage& depth) {
    vkDestroyImageView(device, depth.imageView, nullptr);
    vmaDestroyImage(allocator, depth.image, depth.allocation);
    depth.image = VK_NULL_HANDLE;
    depth.imageView = VK_NULL_HANDLE;
    depth.allocation = VK_NULL_HANDLE;
}

inline std::vector<VkImageView> createSwapchainImageViews(VkDevice device, const Swapchain& swapchain) {
    std::vector<VkImageView> views(swapchain.images.size());
    for (size_t i = 0; i < swapchain.images.size(); i++) {
        views[i] = createImageView({
            .device      = device,
            .image       = swapchain.images[i],
            .format      = swapchain.format,
            .aspectFlags = VK_IMAGE_ASPECT_COLOR_BIT,
        });
    }
    return views;
}

inline VkRenderPass createRenderPass(const RenderPassConfig& config) {
    bool hasDepth = config.depthFormat != VK_FORMAT_UNDEFINED;

    std::vector<VkAttachmentDescription> attachments;

    VkAttachmentDescription colorAttachment = {};
    colorAttachment.format         = config.format;
    colorAttachment.samples        = VK_SAMPLE_COUNT_1_BIT;
    colorAttachment.loadOp         = VK_ATTACHMENT_LOAD_OP_CLEAR;
    colorAttachment.storeOp        = VK_ATTACHMENT_STORE_OP_STORE;
    colorAttachment.stencilLoadOp  = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    colorAttachment.initialLayout  = VK_IMAGE_LAYOUT_UNDEFINED;
    colorAttachment.finalLayout    = config.finalLayout;
    attachments.push_back(colorAttachment);

    VkAttachmentDescription depthAttachment = {};
    if (hasDepth) {
        depthAttachment.format = config.depthFormat;
        depthAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
        depthAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        depthAttachment.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        depthAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        depthAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        depthAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        depthAttachment.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        attachments.push_back(depthAttachment);
    }

    VkAttachmentReference colorRef = {};
    colorRef.attachment = 0;
    colorRef.layout     = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkAttachmentReference depthRef = {};
    depthRef.attachment = 1;
    depthRef.layout     = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

    VkSubpassDescription subpass = {};
    subpass.pipelineBindPoint       = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount    = 1;
    subpass.pColorAttachments       = &colorRef;
    subpass.pDepthStencilAttachment = hasDepth ? &depthRef : nullptr;

    VkSubpassDependency dependency = {};
    dependency.srcSubpass    = VK_SUBPASS_EXTERNAL;
    dependency.dstSubpass    = 0;
    dependency.srcStageMask  = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT
                             | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
    dependency.srcAccessMask = 0;
    dependency.dstStageMask  = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT
                             | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
    dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT
                             | (hasDepth ? VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT : 0u);

    VkRenderPassCreateInfo createInfo = {};
    createInfo.sType           = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    createInfo.attachmentCount = static_cast<uint32_t>(attachments.size());
    createInfo.pAttachments    = attachments.data();
    createInfo.subpassCount    = 1;
    createInfo.pSubpasses      = &subpass;
    createInfo.dependencyCount = 1;
    createInfo.pDependencies   = &dependency;

    VkRenderPass renderPass = VK_NULL_HANDLE;
    VEV_CHECK(vkCreateRenderPass(config.device, &createInfo, nullptr, &renderPass));
    return renderPass;
}

inline VkFramebuffer createFramebuffer(const FramebufferConfig& config) {
    bool hasDepth = config.depthImageView != VK_NULL_HANDLE;
    std::vector<VkImageView> attachments = { config.imageView };
    if (hasDepth) attachments.push_back(config.depthImageView);

    VkFramebufferCreateInfo createInfo = {};
    createInfo.sType           = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    createInfo.renderPass      = config.renderPass;
    createInfo.attachmentCount = static_cast<uint32_t>(attachments.size());
    createInfo.pAttachments    = attachments.data();
    createInfo.width           = config.extent.width;
    createInfo.height          = config.extent.height;
    createInfo.layers          = 1;

    VkFramebuffer framebuffer = VK_NULL_HANDLE;
    VEV_CHECK(vkCreateFramebuffer(config.device, &createInfo, nullptr, &framebuffer));
    return framebuffer;
}

inline VkShaderModule createShaderModule(const ShaderModuleConfig& config) {
    std::ifstream file(config.filepath, std::ios::ate | std::ios::binary);
    if (!file.is_open())
        throw std::runtime_error(std::string("Failed to open shader: ") + config.filepath);

    size_t fileSize = file.tellg();
    std::vector<uint32_t> code(fileSize / sizeof(uint32_t));
    file.seekg(0);
    file.read(reinterpret_cast<char*>(code.data()), fileSize);
    file.close();

    VkShaderModuleCreateInfo createInfo = {};
    createInfo.sType    = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    createInfo.codeSize = code.size() * sizeof(uint32_t);
    createInfo.pCode    = code.data();

    VkShaderModule shaderModule = VK_NULL_HANDLE;
    VEV_CHECK(vkCreateShaderModule(config.device, &createInfo, nullptr, &shaderModule));
    return shaderModule;
}

inline Pipeline createGraphicsPipeline(const PipelineConfig& config) {
    VkPipelineShaderStageCreateInfo vertStage = {};
    vertStage.sType  = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    vertStage.stage  = VK_SHADER_STAGE_VERTEX_BIT;
    vertStage.module = config.vertShader;
    vertStage.pName  = "main";

    VkPipelineShaderStageCreateInfo fragStage = {};
    fragStage.sType  = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    fragStage.stage  = VK_SHADER_STAGE_FRAGMENT_BIT;
    fragStage.module = config.fragShader;
    fragStage.pName  = "main";

    VkPipelineShaderStageCreateInfo stages[] = { vertStage, fragStage };

    VkPipelineVertexInputStateCreateInfo vertexInput = {};
    vertexInput.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    vertexInput.vertexBindingDescriptionCount   = static_cast<uint32_t>(config.bindingDescs.size());
    vertexInput.pVertexBindingDescriptions      = config.bindingDescs.data();
    vertexInput.vertexAttributeDescriptionCount = static_cast<uint32_t>(config.attributeDescs.size());
    vertexInput.pVertexAttributeDescriptions    = config.attributeDescs.data();

    VkPipelineInputAssemblyStateCreateInfo inputAssembly = {};
    inputAssembly.sType                  = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    inputAssembly.topology               = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    inputAssembly.primitiveRestartEnable = VK_FALSE;

    VkViewport viewport = {};
    viewport.x        = 0.0f;
    viewport.y        = 0.0f;
    viewport.width    = static_cast<float>(config.extent.width);
    viewport.height   = static_cast<float>(config.extent.height);
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;

    VkRect2D scissor = {};
    scissor.offset = { 0, 0 };
    scissor.extent = config.extent;

    VkPipelineViewportStateCreateInfo viewportState = {};
    viewportState.sType         = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewportState.viewportCount = 1;
    viewportState.pViewports    = &viewport;
    viewportState.scissorCount  = 1;
    viewportState.pScissors     = &scissor;

    VkPipelineRasterizationStateCreateInfo rasterizer = {};
    rasterizer.sType                   = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rasterizer.depthClampEnable        = VK_FALSE;
    rasterizer.rasterizerDiscardEnable = VK_FALSE;
    rasterizer.polygonMode             = VK_POLYGON_MODE_FILL;
    rasterizer.lineWidth               = 1.0f;
    rasterizer.cullMode                = VK_CULL_MODE_BACK_BIT;
    // Vulkan's Y is flipped after viewport transform, so CW here = CCW in screen space.
    rasterizer.frontFace               = VK_FRONT_FACE_CLOCKWISE;
    rasterizer.depthBiasEnable         = VK_FALSE;

    VkPipelineMultisampleStateCreateInfo multisampling = {};
    multisampling.sType                = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisampling.sampleShadingEnable  = VK_FALSE;
    multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

    VkPipelineColorBlendAttachmentState colorBlendAttachment = {};
    colorBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT
                                        | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    colorBlendAttachment.blendEnable    = VK_FALSE;

    VkPipelineDepthStencilStateCreateInfo depthStencil = {};
    depthStencil.sType                 = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    depthStencil.depthTestEnable       = config.depthTest ? VK_TRUE : VK_FALSE;
    depthStencil.depthWriteEnable      = config.depthTest ? VK_TRUE : VK_FALSE;
    depthStencil.depthCompareOp        = VK_COMPARE_OP_LESS;
    depthStencil.depthBoundsTestEnable = VK_FALSE;
    depthStencil.stencilTestEnable     = VK_FALSE;
    depthStencil.minDepthBounds        = 0.0f;
    depthStencil.maxDepthBounds        = 1.0f;

    VkPipelineColorBlendStateCreateInfo colorBlend = {};
    colorBlend.sType           = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    colorBlend.logicOpEnable   = VK_FALSE;
    colorBlend.attachmentCount = 1;
    colorBlend.pAttachments    = &colorBlendAttachment;

    std::vector<VkDynamicState> dynamicStates = {
        VK_DYNAMIC_STATE_VIEWPORT,
        VK_DYNAMIC_STATE_SCISSOR,
    };
    VkPipelineDynamicStateCreateInfo dynamicState = {};
    dynamicState.sType             = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    dynamicState.dynamicStateCount = static_cast<uint32_t>(dynamicStates.size());
    dynamicState.pDynamicStates    = dynamicStates.data();

    VkPipelineLayoutCreateInfo layoutInfo = {};
    layoutInfo.sType                  = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layoutInfo.setLayoutCount         = static_cast<uint32_t>(config.setLayouts.size());
    layoutInfo.pSetLayouts            = config.setLayouts.data();
    layoutInfo.pushConstantRangeCount = config.pushConstantRange.size > 0 ? 1u : 0u;
    layoutInfo.pPushConstantRanges    = config.pushConstantRange.size > 0 ? &config.pushConstantRange : nullptr;

    Pipeline result;
    VEV_CHECK(vkCreatePipelineLayout(config.device, &layoutInfo, nullptr, &result.layout));

    VkGraphicsPipelineCreateInfo createInfo = {};
    createInfo.sType               = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    createInfo.stageCount          = 2;
    createInfo.pStages             = stages;
    createInfo.pVertexInputState   = &vertexInput;
    createInfo.pInputAssemblyState = &inputAssembly;
    createInfo.pViewportState      = &viewportState;
    createInfo.pRasterizationState = &rasterizer;
    createInfo.pMultisampleState   = &multisampling;
    createInfo.pColorBlendState    = &colorBlend;
    createInfo.pDepthStencilState = &depthStencil;
    createInfo.pDynamicState       = &dynamicState;
    createInfo.layout              = result.layout;
    createInfo.renderPass          = config.renderPass;
    createInfo.subpass             = 0;

    VEV_CHECK(vkCreateGraphicsPipelines(config.device, VK_NULL_HANDLE, 1, &createInfo, nullptr, &result.handle));
    return result;
}

inline Pipeline createGraphicsPipeline(
    VkDevice device, VkRenderPass renderPass, VkExtent2D extent,
    const char* vertPath, const char* fragPath,
    bool depthTest = true,
    std::vector<VkVertexInputBindingDescription>   bindingDescs   = {},
    std::vector<VkVertexInputAttributeDescription> attributeDescs = {},
    std::vector<VkDescriptorSetLayout>             setLayouts     = {},
    VkPushConstantRange                           pushConstant   = {})
{
    auto vert = createShaderModule({ device, vertPath });
    auto frag = createShaderModule({ device, fragPath });
    auto pipeline = createGraphicsPipeline({
        .device            = device,
        .renderPass        = renderPass,
        .vertShader        = vert,
        .fragShader        = frag,
        .extent            = extent,
        .depthTest         = depthTest,
        .bindingDescs      = std::move(bindingDescs),
        .attributeDescs    = std::move(attributeDescs),
        .setLayouts        = std::move(setLayouts),
        .pushConstantRange = pushConstant,
    });
    vkDestroyShaderModule(device, vert, nullptr);
    vkDestroyShaderModule(device, frag, nullptr);
    return pipeline;
}

inline VkCommandPool createCommandPool(const CommandPoolConfig& config) {
    VkCommandPoolCreateInfo createInfo = {};
    createInfo.sType            = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    createInfo.flags            = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    createInfo.queueFamilyIndex = config.queueFamily;

    VkCommandPool commandPool = VK_NULL_HANDLE;
    VEV_CHECK(vkCreateCommandPool(config.device, &createInfo, nullptr, &commandPool));
    return commandPool;
}

inline std::vector<VkCommandBuffer> allocateCommandBuffers(const CommandBufferConfig& config) {
    VkCommandBufferAllocateInfo allocInfo = {};
    allocInfo.sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.commandPool        = config.commandPool;
    allocInfo.level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandBufferCount = config.count;

    std::vector<VkCommandBuffer> commandBuffers(config.count);
    VEV_CHECK(vkAllocateCommandBuffers(config.device, &allocInfo, commandBuffers.data()));
    return commandBuffers;
}

inline SyncObjects createSyncObjects(const SyncConfig& config) {
    VkSemaphoreCreateInfo semaphoreInfo = {};
    semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

    VkFenceCreateInfo fenceInfo = {};
    fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT; // start signaled so first frame doesn't deadlock on vkWaitForFences

    SyncObjects result;
    VEV_CHECK(vkCreateSemaphore(config.device, &semaphoreInfo, nullptr, &result.imageAvailable));
    VEV_CHECK(vkCreateSemaphore(config.device, &semaphoreInfo, nullptr, &result.renderFinished));
    VEV_CHECK(vkCreateFence(config.device, &fenceInfo, nullptr, &result.inFlight));
    return result;
}

inline void recordDrawCommands(const DrawRecordConfig& config) {
    VkCommandBufferBeginInfo beginInfo = {};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

    VkClearValue clearValues[2] = {}; // assumes 2 attachments (color + depth); harmless but technically UB when depth is disabled
    clearValues[0].color        = config.clearColor;
    clearValues[1].depthStencil = { config.clearDepth, 0 };

    VkRenderPassBeginInfo renderPassInfo = {};
    renderPassInfo.sType             = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    renderPassInfo.renderPass        = config.renderPass;
    renderPassInfo.framebuffer       = config.framebuffer;
    renderPassInfo.renderArea.offset = { 0, 0 };
    renderPassInfo.renderArea.extent = config.extent;
    renderPassInfo.clearValueCount   = 2;
    renderPassInfo.pClearValues      = clearValues;

    VkViewport viewport = {};
    viewport.x        = 0.0f;
    viewport.y        = 0.0f;
    viewport.width    = static_cast<float>(config.extent.width);
    viewport.height   = static_cast<float>(config.extent.height);
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;

    VkRect2D scissor = {};
    scissor.extent = config.extent;

    vkBeginCommandBuffer(config.commandBuffer, &beginInfo);
    vkCmdBeginRenderPass(config.commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
    vkCmdSetViewport(config.commandBuffer, 0, 1, &viewport);
    vkCmdSetScissor(config.commandBuffer, 0, 1, &scissor);

    const DrawBatch* batchPtr;
    uint32_t         batchCount;
    DrawBatch        single; // synthesized from legacy fields when batches is empty
    if (!config.batches.empty()) {
        batchPtr   = config.batches.data();
        batchCount = static_cast<uint32_t>(config.batches.size());
    } else {
        single.pipeline       = config.pipeline;
        single.pipelineLayout = config.pipelineLayout;
        single.descriptorSets = config.descriptorSets;
        single.vertexBuffers  = config.vertexBuffers;
        single.vertexOffsets  = config.vertexOffsets;
        single.indexBuffer    = config.indexBuffer;
        single.vertexCount    = config.vertexCount;
        single.indexCount     = config.indexCount;
        single.pushData       = config.pushData;
        single.pushSize       = config.pushSize;
        batchPtr   = &single;
        batchCount = 1;
    }
    for (uint32_t i = 0; i < batchCount; i++) {
        auto& b = batchPtr[i];
        vkCmdBindPipeline(config.commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, b.pipeline);

        if (b.pushSize > 0)
            vkCmdPushConstants(config.commandBuffer, b.pipelineLayout,
                VK_SHADER_STAGE_VERTEX_BIT, 0, b.pushSize, b.pushData);

        if (!b.descriptorSets.empty())
            vkCmdBindDescriptorSets(config.commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS,
                b.pipelineLayout, 0,
                static_cast<uint32_t>(b.descriptorSets.size()), b.descriptorSets.data(), 0, nullptr);

        if (!b.vertexBuffers.empty())
            vkCmdBindVertexBuffers(config.commandBuffer, 0,
                static_cast<uint32_t>(b.vertexBuffers.size()),
                b.vertexBuffers.data(), b.vertexOffsets.data());

        if (b.indexBuffer != VK_NULL_HANDLE) {
            vkCmdBindIndexBuffer(config.commandBuffer, b.indexBuffer, 0, VK_INDEX_TYPE_UINT32);
            vkCmdDrawIndexed(config.commandBuffer, b.indexCount, 1, 0, 0, 0);
        } else {
            vkCmdDraw(config.commandBuffer, b.vertexCount, 1, 0, 0);
        }
    }

    vkCmdEndRenderPass(config.commandBuffer);
    vkEndCommandBuffer(config.commandBuffer);
}

inline void drawFrame(PresentConfig& config, const std::vector<SyncObjects>& syncs, uint32_t& frameCounter, uint32_t maxFramesInFlight, uint32_t* currentImageOut = nullptr) {
    uint32_t fi = frameCounter % maxFramesInFlight;
    auto& sync = syncs[fi];

    vkWaitForFences(config.device, 1, &sync.inFlight, VK_TRUE, UINT64_MAX);
    vkResetFences(config.device, 1, &sync.inFlight);

    uint32_t imageIndex = 0;
    vkAcquireNextImageKHR(config.device, config.swapchain, UINT64_MAX, sync.imageAvailable, VK_NULL_HANDLE, &imageIndex);
    vkResetCommandBuffer(config.commandBuffer, 0);
    recordDrawCommands({
        .commandBuffer  = config.commandBuffer,
        .renderPass     = config.renderPass,
        .framebuffer    = config.framebuffers[imageIndex],
        .pipeline       = config.pipeline,
        .pipelineLayout = config.pipelineLayout,
        .descriptorSets = config.descriptorSets,
        .extent         = config.extent,
        .clearColor     = config.clearColor,
        .clearDepth     = config.clearDepth,
        .vertexBuffers  = config.vertexBuffers,
        .vertexOffsets  = config.vertexOffsets,
        .indexBuffer    = config.indexBuffer,
        .vertexCount    = config.vertexCount,
        .indexCount     = config.indexCount,
        .batches        = config.batches,
        .pushData       = config.pushData,
        .pushSize       = config.pushSize
    });

    VkSemaphore waitSemaphores[]   = { sync.imageAvailable };
    VkPipelineStageFlags waitStage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;

    VkSubmitInfo submitInfo = {};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.waitSemaphoreCount = 1;
    submitInfo.pWaitSemaphores = waitSemaphores;
    submitInfo.pWaitDstStageMask = &waitStage;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &config.commandBuffer;
    submitInfo.signalSemaphoreCount = 1;
    submitInfo.pSignalSemaphores = &sync.renderFinished;

    VEV_CHECK(vkQueueSubmit(config.graphicsQueue, 1, &submitInfo, sync.inFlight));

    VkPresentInfoKHR presentInfo = {};
    presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    presentInfo.waitSemaphoreCount = 1;
    presentInfo.pWaitSemaphores = &sync.renderFinished;
    presentInfo.swapchainCount = 1;
    presentInfo.pSwapchains = &config.swapchain;
    presentInfo.pImageIndices = &imageIndex;

    vkQueuePresentKHR(config.presentQueue, &presentInfo);
    if (currentImageOut) *currentImageOut = imageIndex;

    frameCounter++;
}

inline void drawFrame(PresentConfig& config, const SyncObjects& sync, uint32_t* currentImageOut = nullptr) {
    std::vector<SyncObjects> s = { sync };
    uint32_t c = 0;

    drawFrame(config, s, c, 1, currentImageOut);
}

inline void drawFrame(VulkanContext& ctx, PresentConfig& config, uint32_t* currentImageOut = nullptr) {
    config.commandBuffer = ctx.frame.commandBuffers[ctx.frame.currentFrame % ctx.frame.maxFramesInFlight];
    drawFrame(config, ctx.frame.syncs, ctx.frame.currentFrame, ctx.frame.maxFramesInFlight, currentImageOut);
}


// Usage:
//   auto surface = vev::createSurfaceFrom(instance, [&](VkInstance inst, VkSurfaceKHR* out) {
//       return glfwCreateWindowSurface(inst, window, nullptr, out);
//   });
template<typename F>
VkSurfaceKHR createSurfaceFrom(VkInstance instance, F&& creator) {
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    VEV_CHECK(creator(instance, &surface));
    return surface;
}

inline VmaAllocator createAllocator(const AllocatorConfig& config) {
    VmaAllocatorCreateInfo createInfo = {};
    createInfo.instance = config.instance;
    createInfo.physicalDevice = config.physicalDevice;
    createInfo.device = config.device;
    createInfo.vulkanApiVersion = VK_API_VERSION_1_0;
    createInfo.flags = config.flags;
    VmaAllocator allocator = VK_NULL_HANDLE;
    if (vmaCreateAllocator(&createInfo, &allocator) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create VMA allocator");
    }
    return allocator;
}

inline Buffer createBuffer(VmaAllocator allocator, VkDeviceSize size, VkBufferUsageFlags usage, VmaMemoryUsage memoryUsage = VMA_MEMORY_USAGE_AUTO, VmaAllocationCreateFlags flags = 0) {
    VkBufferCreateInfo bufferInfo = {};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size = size;
    bufferInfo.usage = usage;

    VmaAllocationCreateInfo allocInfo = {};
    allocInfo.usage = memoryUsage;
    allocInfo.flags = flags;

    Buffer result;
    VkResult res = vmaCreateBuffer(allocator,&bufferInfo,&allocInfo,&result.handle,&result.allocation,&result.allocInfo);

    if (res != VK_SUCCESS)
        throw std::runtime_error("Failed to create buffer via VMA");
    return result;
}

inline void destroyBuffer(VmaAllocator allocator, Buffer& buffer) {
    vmaDestroyBuffer(allocator, buffer.handle, buffer.allocation);
    buffer.handle = VK_NULL_HANDLE;
    buffer.allocation = VK_NULL_HANDLE;
}

inline void copyToMapped(Buffer& buffer, const void* data, size_t size) {
    if (!buffer.allocInfo.pMappedData) {
        throw std::runtime_error("Buffer is not persistently mapped");
    }
    memcpy(buffer.allocInfo.pMappedData, data, size);
}

inline void stagingUpload(VmaAllocator allocator, VkDevice device, VkBuffer dstBuffer, const void* data, size_t size, VkCommandBuffer cmdBuffer, VkQueue queue) {
    // HOST_ACCESS_SEQUENTIAL_WRITE is required by VMA when MAPPED_BIT is used with AUTO memory.
    auto staging = createBuffer(allocator, size, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VMA_MEMORY_USAGE_AUTO_PREFER_HOST, VMA_ALLOCATION_CREATE_MAPPED_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT);
    copyToMapped(staging,data,size);

    VkCommandBufferBeginInfo beginInfo = {};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

    VkBufferCopy copyRegion = {};
    copyRegion.size = size;

    vkBeginCommandBuffer(cmdBuffer,&beginInfo);
    vkCmdCopyBuffer(cmdBuffer,staging.handle,dstBuffer,1,&copyRegion);
    vkEndCommandBuffer(cmdBuffer);

    VkFenceCreateInfo fenceInfo = {};
    fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    VkFence fence;
    vkCreateFence(device, &fenceInfo, nullptr, &fence);

    VkSubmitInfo submitInfo = {};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &cmdBuffer;

    vkQueueSubmit(queue, 1, &submitInfo, fence);
    vkWaitForFences(device, 1, &fence, VK_TRUE, UINT64_MAX);
    vkDestroyFence(device, fence, nullptr);
    destroyBuffer(allocator,staging);
}

inline VkDescriptorSetLayout createDescriptorSetLayout(const DescriptorSetLayoutConfig& config) {
    VkDescriptorSetLayoutCreateInfo createInfo = {};
    createInfo.sType        = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    createInfo.bindingCount = static_cast<uint32_t>(config.bindings.size());
    createInfo.pBindings = config.bindings.data();

    VkDescriptorSetLayout layout = VK_NULL_HANDLE;
    VEV_CHECK(vkCreateDescriptorSetLayout(config.device, &createInfo, nullptr, &layout));

    return layout;
}

inline VkDescriptorPool createDescriptorPool(const DescriptorPoolConfig& config) {
    VkDescriptorPoolCreateInfo createInfo = {};
    createInfo.sType    = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    createInfo.maxSets = config.maxSets;
    createInfo.poolSizeCount = static_cast<uint32_t>(config.poolSizes.size());
    createInfo.pPoolSizes = config.poolSizes.data();

    VkDescriptorPool pool = VK_NULL_HANDLE;
    VEV_CHECK(vkCreateDescriptorPool(config.device, &createInfo, nullptr, &pool));
    return pool;
}

inline std::vector<VkDescriptorSet> allocateDescriptorSets(VkDevice device, VkDescriptorPool pool, VkDescriptorSetLayout layout, uint32_t count = 1) {
    std::vector<VkDescriptorSetLayout> layouts(count, layout);
    VkDescriptorSetAllocateInfo allocInfo = {};
    allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    allocInfo.descriptorPool = pool;
    allocInfo.descriptorSetCount = count;
    allocInfo.pSetLayouts = layouts.data();
    std::vector<VkDescriptorSet> sets(count);

    VEV_CHECK(vkAllocateDescriptorSets(device, &allocInfo, sets.data()));
    return sets;
}

// Bind the actual buffer address.
inline void updateDescriptorSetUBO(VkDevice device,VkDescriptorSet set,uint32_t binding,VkBuffer buffer,size_t size) {
    VkDescriptorBufferInfo bufferInfo = {};
    bufferInfo.buffer = buffer;
    bufferInfo.offset = 0;
    bufferInfo.range = size;

    VkWriteDescriptorSet write = {};
    write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    write.dstSet = set;
    write.dstBinding = binding;
    write.dstArrayElement = 0;
    write.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    write.descriptorCount = 1;
    write.pBufferInfo = &bufferInfo;

    vkUpdateDescriptorSets(device, 1, &write, 0, nullptr);
}

inline Buffer createUniformBuffer(VmaAllocator allocator, VkDeviceSize size) {
    VkBufferCreateInfo bufferInfo = {};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size = size;
    bufferInfo.usage = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
    
    VmaAllocationCreateInfo allocInfo = {};
    allocInfo.usage = VMA_MEMORY_USAGE_AUTO;
    allocInfo.flags = VMA_ALLOCATION_CREATE_MAPPED_BIT; // TODO: add HOST_ACCESS_SEQUENTIAL_WRITE when using VMA_MEMORY_USAGE_AUTO
    
    Buffer result;
    VkResult res = vmaCreateBuffer(allocator, &bufferInfo, &allocInfo, &result.handle, &result.allocation, &result.allocInfo);
    if (res != VK_SUCCESS)
        throw std::runtime_error("Failed to create uniform buffer via VMA");

    return result;
}

// Explicitly declare VkImage layout changes
inline void transitionImageLayout(VkCommandBuffer cmd,VkImage image, VkImageLayout oldLayout, VkImageLayout newLayout, VkAccessFlags srcAccess, VkAccessFlags dstAccess, VkPipelineStageFlags srcStage, VkPipelineStageFlags dstStage, uint32_t mipLevels = 1) {
    VkImageMemoryBarrier barrier = {};
    barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    barrier.oldLayout = oldLayout;
    barrier.newLayout = newLayout;
    barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.image = image;
    barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    barrier.subresourceRange.baseMipLevel = 0;
    barrier.subresourceRange.levelCount = mipLevels;
    barrier.subresourceRange.baseArrayLayer = 0;
    barrier.subresourceRange.layerCount = 1;
    barrier.srcAccessMask = srcAccess;
    barrier.dstAccessMask = dstAccess;

    vkCmdPipelineBarrier(cmd,srcStage,dstStage,0,0,nullptr, 0, nullptr,1,&barrier);
}

// Copy staging buffer data to GPU
inline void copyBufferToImage(VkCommandBuffer cmd, VkBuffer srcBuffer, VkImage dstImage, uint32_t width, uint32_t height) {
    VkBufferImageCopy region = {};
    region.bufferOffset      = 0;
    region.bufferRowLength = 0;
    region.bufferImageHeight = 0;
    region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    region.imageSubresource.mipLevel = 0;
    region.imageSubresource.baseArrayLayer = 0;
    region.imageSubresource.layerCount = 1;
    region.imageOffset = { 0, 0, 0 };
    region.imageExtent = { width, height, 1 };

    vkCmdCopyBufferToImage(cmd, srcBuffer, dstImage, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);
}

inline VkSampler createSampler(const SamplerConfig& config) {
    VkSamplerCreateInfo samplerInfo = {};
    samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    samplerInfo.magFilter = config.magFilter; 
    samplerInfo.minFilter = config.minFilter;
    samplerInfo.addressModeU = config.addressModeU;
    samplerInfo.addressModeV = config.addressModeV;
    samplerInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    samplerInfo.anisotropyEnable = config.anisotropy ? VK_TRUE : VK_FALSE;
    samplerInfo.maxAnisotropy = config.anisotropy ? 16.0f : 1.0f;
    samplerInfo.borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK;
    samplerInfo.unnormalizedCoordinates = VK_FALSE;
    samplerInfo.compareEnable = VK_FALSE;
    samplerInfo.compareOp = VK_COMPARE_OP_ALWAYS;
    samplerInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
    samplerInfo.minLod = 0.0f;
    samplerInfo.maxLod = static_cast<float>(config.mipLevels);

    VkSampler sampler = VK_NULL_HANDLE;
    VEV_CHECK(vkCreateSampler(config.device, &samplerInfo,
        nullptr, &sampler));
    return sampler;
}

inline void updateDescriptorSetImage(VkDevice device, VkDescriptorSet set, uint32_t binding, VkSampler sampler, VkImageView imageView, VkImageLayout imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL) {
    VkDescriptorImageInfo imageInfo = {};
    imageInfo.sampler     = sampler;
    imageInfo.imageView   = imageView;
    imageInfo.imageLayout = imageLayout;

    VkWriteDescriptorSet write = {};
    write.sType           = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    write.dstSet          = set;
    write.dstBinding      = binding;
    write.dstArrayElement = 0;
    write.descriptorType  = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    write.descriptorCount = 1;
    write.pImageInfo      = &imageInfo;

    vkUpdateDescriptorSets(device, 1, &write, 0, nullptr);
}

// Create texture image one time.
// 2D Image.
inline TextureImage createTextureImage(VmaAllocator allocator,VkDevice device,VkCommandBuffer cmd,VkQueue queue,const void* pixels,VkDeviceSize dataSize,uint32_t width,uint32_t height,VkFormat format = VK_FORMAT_R8G8B8A8_SRGB) {
    auto staging = createBuffer(allocator, dataSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VMA_MEMORY_USAGE_AUTO, VMA_ALLOCATION_CREATE_MAPPED_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT);
    copyToMapped(staging,pixels,dataSize);

    VkImageCreateInfo imageInfo = {};
    imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    imageInfo.imageType = VK_IMAGE_TYPE_2D;
    imageInfo.format = format;
    imageInfo.extent = { width, height, 1 };
    imageInfo.mipLevels = 1; // TODO: Support Mipmap
    imageInfo.arrayLayers = 1;
    imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    imageInfo.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

    VmaAllocationCreateInfo allocInfo = {};
    allocInfo.usage = VMA_MEMORY_USAGE_AUTO;

    TextureImage result;
    result.format = format;
    result.extent = { width, height };
    VkResult res = vmaCreateImage(allocator, &imageInfo, &allocInfo, &result.image, &result.allocation, nullptr);
    if (res != VK_SUCCESS)
        throw std::runtime_error("Failed to create texture image via VMA");

    // Recording command: Layout transition and copy.
    VkCommandBufferBeginInfo beginInfo = {};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    vkBeginCommandBuffer(cmd, &beginInfo);

    // Transition from [UNDEFINED] to [TRANSFER_DST]
    transitionImageLayout(
        cmd, result.image,
        VK_IMAGE_LAYOUT_UNDEFINED,         
        VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
        0,     
        VK_ACCESS_TRANSFER_WRITE_BIT,
        VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, 
        VK_PIPELINE_STAGE_TRANSFER_BIT);

    copyBufferToImage(cmd, staging.handle, result.image, width, height);

    // Transition from [TRANSFER_DST] to [SHADER_READ_ONLY]
    transitionImageLayout(
        cmd, result.image,
        VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,    
        VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, 
        VK_ACCESS_TRANSFER_WRITE_BIT,            
        VK_ACCESS_SHADER_READ_BIT,             
        VK_PIPELINE_STAGE_TRANSFER_BIT,         
        VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT); 

    vkEndCommandBuffer(cmd);

    VkFenceCreateInfo fenceInfo = {};
    fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    VkFence fence;
    vkCreateFence(device, &fenceInfo, nullptr, &fence); // Temp fence
    
    VkSubmitInfo submitInfo = {};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &cmd;

    vkQueueSubmit(queue, 1, &submitInfo, fence);
    vkWaitForFences(device, 1, &fence, VK_TRUE, UINT64_MAX);
    vkDestroyFence(device, fence, nullptr);
    destroyBuffer(allocator, staging);

    result.imageView = createImageView({
          .device = device,
          .image = result.image,
          .format = format,
          .aspectFlags = VK_IMAGE_ASPECT_COLOR_BIT,
    });

    return result;
}

inline void destroySampler(VkDevice device, VkSampler& sampler) {
    vkDestroySampler(device, sampler, nullptr);
    sampler = VK_NULL_HANDLE;
}

inline void destroyTextureImage(VmaAllocator allocator, VkDevice device, TextureImage& tex) {
    vkDestroyImageView(device, tex.imageView, nullptr);
    vmaDestroyImage(allocator, tex.image, tex.allocation);
    tex.image      = VK_NULL_HANDLE;
    tex.imageView  = VK_NULL_HANDLE;
    tex.allocation = VK_NULL_HANDLE;
}


inline VulkanContext lazyInit(const VulkanContextConfig& config) {
    VulkanContext ctx;
    ctx.core.instance       = config.instance;
    ctx.core.surface        = config.surface;
    ctx.core.physicalDevice = pickPhysicalDevice(config.instance);

    auto qf   = findQueueFamilies(ctx.core.physicalDevice, config.surface);
    ctx.core.device = createLogicalDevice({ ctx.core.physicalDevice, qf });

    ctx.core.allocator = createAllocator({ config.instance, ctx.core.physicalDevice, ctx.core.device.device });

    ctx.window.swapchain = createSwapchain({
        .physicalDevice = ctx.core.physicalDevice,
        .device         = ctx.core.device.device,
        .surface        = config.surface,
        .queueFamilies  = qf,
        .desiredWidth   = config.width,
        .desiredHeight  = config.height,
    });
    ctx.window.extent = ctx.window.swapchain.extent;

    ctx.window.swapchainImageViews = createSwapchainImageViews(ctx.core.device.device, ctx.window.swapchain);

    VkFormat depthFormat = VK_FORMAT_UNDEFINED;
    ctx.window.hasDepth = config.depth;
    if (config.depth) {
        depthFormat       = findDepthFormat(ctx.core.physicalDevice);
        ctx.window.depthImage = createDepthImage(ctx.core.allocator, ctx.core.device.device, ctx.window.extent, depthFormat);
    }

    ctx.window.renderPass = createRenderPass({
        .device      = ctx.core.device.device,
        .format      = ctx.window.swapchain.format,
        .depthFormat = depthFormat,
    });

    for (auto& view : ctx.window.swapchainImageViews) {
        ctx.window.framebuffers.push_back(createFramebuffer({
            .device         = ctx.core.device.device,
            .renderPass     = ctx.window.renderPass,
            .imageView      = view,
            .depthImageView = config.depth ? ctx.window.depthImage.imageView : VK_NULL_HANDLE,
            .extent         = ctx.window.extent,
        }));
    }

    ctx.frame.commandPool      = createCommandPool({ ctx.core.device.device, qf.graphics });
    ctx.frame.maxFramesInFlight = config.maxFramesInFlight;
    ctx.frame.commandBuffers    = allocateCommandBuffers({ ctx.core.device.device, ctx.frame.commandPool, ctx.frame.maxFramesInFlight });
    for (uint32_t i = 0; i < ctx.frame.maxFramesInFlight; i++)
        ctx.frame.syncs.push_back(createSyncObjects({ ctx.core.device.device }));

    return ctx;
}

inline void destroyPipeline(VkDevice device, Pipeline& pipeline) {
    vkDestroyPipeline(device, pipeline.handle, nullptr);
    vkDestroyPipelineLayout(device, pipeline.layout, nullptr);
    pipeline.handle = VK_NULL_HANDLE;
    pipeline.layout = VK_NULL_HANDLE;
}

inline void destroyDescriptorSetLayout(VkDevice device, VkDescriptorSetLayout layout) {
    vkDestroyDescriptorSetLayout(device, layout, nullptr);
}

inline void destroyDescriptorPool(VkDevice device, VkDescriptorPool pool) {
    vkDestroyDescriptorPool(device, pool, nullptr);
}

inline void destroySyncObjects(VkDevice device, SyncObjects& sync) {
    vkDestroySemaphore(device, sync.renderFinished, nullptr);
    vkDestroySemaphore(device, sync.imageAvailable, nullptr);
    vkDestroyFence(device, sync.inFlight, nullptr);
    sync.renderFinished = VK_NULL_HANDLE;
    sync.imageAvailable = VK_NULL_HANDLE;
    sync.inFlight       = VK_NULL_HANDLE;
}

inline void destroyContext(VulkanContext& ctx) {
    for (auto& s : ctx.frame.syncs) destroySyncObjects(ctx.core.device.device, s);
    ctx.frame.syncs.clear();
    vkDestroyCommandPool(ctx.core.device.device, ctx.frame.commandPool, nullptr);
    for (auto fb : ctx.window.framebuffers) vkDestroyFramebuffer(ctx.core.device.device, fb, nullptr);
    vkDestroyRenderPass(ctx.core.device.device, ctx.window.renderPass, nullptr);
    for (auto iv : ctx.window.swapchainImageViews) vkDestroyImageView(ctx.core.device.device, iv, nullptr);
    if (ctx.window.depthImage.imageView) destroyDepthImage(ctx.core.allocator, ctx.core.device.device, ctx.window.depthImage);
    vkDestroySwapchainKHR(ctx.core.device.device, ctx.window.swapchain.handle, nullptr);
    vmaDestroyAllocator(ctx.core.allocator);
    vkDestroyDevice(ctx.core.device.device, nullptr);
    ctx.core.device.device = VK_NULL_HANDLE;
}


inline void onResize(VulkanContext& ctx, uint32_t newWidth, uint32_t newHeight) {
    if (newWidth == 0 || newHeight == 0) return;

    vkDeviceWaitIdle(ctx.core.device.device);

    for (auto fb : ctx.window.framebuffers) vkDestroyFramebuffer(ctx.core.device.device, fb, nullptr);
    ctx.window.framebuffers.clear();
    vkDestroyRenderPass(ctx.core.device.device, ctx.window.renderPass, nullptr);
    for (auto iv : ctx.window.swapchainImageViews) vkDestroyImageView(ctx.core.device.device, iv, nullptr);
    ctx.window.swapchainImageViews.clear();
    if (ctx.window.hasDepth)
        destroyDepthImage(ctx.core.allocator, ctx.core.device.device, ctx.window.depthImage);
    vkDestroySwapchainKHR(ctx.core.device.device, ctx.window.swapchain.handle, nullptr);

    auto qf = findQueueFamilies(ctx.core.physicalDevice, ctx.core.surface);
    ctx.window.swapchain = createSwapchain({
        .physicalDevice = ctx.core.physicalDevice,
        .device         = ctx.core.device.device,
        .surface        = ctx.core.surface,
        .queueFamilies  = qf,
        .desiredWidth   = newWidth,
        .desiredHeight  = newHeight,
    });
    ctx.window.extent = ctx.window.swapchain.extent;

    ctx.window.swapchainImageViews = createSwapchainImageViews(ctx.core.device.device, ctx.window.swapchain);

    VkFormat depthFormat = VK_FORMAT_UNDEFINED;
    if (ctx.window.hasDepth) {
        depthFormat          = findDepthFormat(ctx.core.physicalDevice);
        ctx.window.depthImage = createDepthImage(ctx.core.allocator, ctx.core.device.device, ctx.window.extent, depthFormat);
    }

    ctx.window.renderPass = createRenderPass({
        .device      = ctx.core.device.device,
        .format      = ctx.window.swapchain.format,
        .depthFormat = depthFormat,
    });

    for (auto& view : ctx.window.swapchainImageViews) {
        ctx.window.framebuffers.push_back(createFramebuffer({
            .device         = ctx.core.device.device,
            .renderPass     = ctx.window.renderPass,
            .imageView      = view,
            .depthImageView = ctx.window.hasDepth ? ctx.window.depthImage.imageView : VK_NULL_HANDLE,
            .extent         = ctx.window.extent,
        }));
    }
}

} // namespace vev
