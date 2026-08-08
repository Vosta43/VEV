# VEV API Reference

VEV (Vosta's Easy Vulkan) is a single-header C++20 wrapper that eliminates Vulkan boilerplate. Include `vev.h` in your project, add `#define VMA_IMPLEMENTATION` in exactly one `.cpp` file before the include, and link against `vulkan-1.lib` and VMA.

All functions and types live in the `vev` namespace.

## Error handling

Every Vulkan call that can fail goes through `VEV_CHECK`, which throws `std::runtime_error` with the file, line, and error code on failure. No function returns `VkResult` — either it succeeds or it throws.

## Core types

### InstanceConfig

```cpp
struct InstanceConfig {
    const char*              appName       = "VEV App";
    uint32_t                 appVersion    = VK_MAKE_VERSION(1, 0, 0);
    const char*              engineName    = "VEV";
    uint32_t                 engineVersion = VK_MAKE_VERSION(1, 0, 0);
    uint32_t                 apiVersion    = VK_API_VERSION_1_0;
    std::vector<const char*> extensions;
    std::vector<const char*> layers;
};
```

### LogicalDevice

```cpp
struct LogicalDevice {
    VkDevice device   = VK_NULL_HANDLE;
    VkQueue  graphics = VK_NULL_HANDLE;
    VkQueue  present  = VK_NULL_HANDLE;
};
```

### QueueFamilies

```cpp
struct QueueFamilies {
    uint32_t graphics = UINT32_MAX;
    uint32_t present  = UINT32_MAX;
    bool complete() const;
};
```

### Swapchain

```cpp
struct Swapchain {
    VkSwapchainKHR       handle = VK_NULL_HANDLE;
    VkFormat             format = VK_FORMAT_UNDEFINED;
    VkExtent2D           extect = { };
    std::vector<VkImage> images;
};
```

### DepthImage

```cpp
struct DepthImage {
    VkImage        image      = VK_NULL_HANDLE;
    VkImageView    imageView  = VK_NULL_HANDLE;
    VmaAllocation  allocation = VK_NULL_HANDLE;
};
```

### SyncObjects

```cpp
struct SyncObjects {
    VkSemaphore imageAvailable = VK_NULL_HANDLE;
    VkSemaphore renderFinished = VK_NULL_HANDLE;
    VkFence     inFlight       = VK_NULL_HANDLE;
};
```

### Pipeline

```cpp
struct Pipeline {
    VkPipelineLayout layout = VK_NULL_HANDLE;
    VkPipeline       handle = VK_NULL_HANDLE;
};
```

### Buffer

```cpp
struct Buffer {
    VkBuffer          handle     = VK_NULL_HANDLE;
    VmaAllocation     allocation = VK_NULL_HANDLE;
    VmaAllocationInfo allocInfo  = {};  // pMappedData is valid if buffer was created mapped
};
```

### VulkanContext

```cpp
struct VulkanContext {
    VkInstance                 instance;
    VkSurfaceKHR               surface;
    VkPhysicalDevice           physicalDevice;
    LogicalDevice              device;
    VmaAllocator               allocator;
    Swapchain                  swapchain;
    std::vector<VkImageView>   swapchainImageViews;
    DepthImage                 depthImage;
    VkRenderPass               renderPass;
    std::vector<VkFramebuffer> framebuffers;
    VkCommandPool              commandPool;
    VkCommandBuffer            commandBuffer;
    SyncObjects                sync;
    VkExtent2D                 extent;
};
```

Created by `lazyInit` — holds everything needed for rendering.

### VulkanContextConfig

```cpp
struct VulkanContextConfig {
    VkInstance       instance;
    VkSurfaceKHR     surface;
    uint32_t         width       = 800;
    uint32_t         height      = 600;
    bool             depth       = true;
    VkClearColorValue clearColor = { { 0.0f, 0.0f, 0.0f, 1.0f } };
};
```

## Config structs (create/destroy pairs)

Each `create*` function takes a flat config struct with sensible defaults. Every `VkHandle`-typed field defaults to `VK_NULL_HANDLE`. You only fill in what you need.

### ShaderModuleConfig

```cpp
struct ShaderModuleConfig { VkDevice device; const char* filepath; };
```

### RenderPassConfig

```cpp
struct RenderPassConfig {
    VkDevice      device      = VK_NULL_HANDLE;
    VkFormat      format      = VK_FORMAT_UNDEFINED;
    VkFormat      depthFormat = VK_FORMAT_UNDEFINED;
    VkImageLayout finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
};
```

### FramebufferConfig

```cpp
struct FramebufferConfig {
    VkDevice     device;
    VkRenderPass renderPass;
    VkImageView  imageView;
    VkImageView  depthImageView = VK_NULL_HANDLE;
    VkExtent2D   extent;
};
```

### PipelineConfig

```cpp
struct PipelineConfig {
    VkDevice                                       device      = VK_NULL_HANDLE;
    VkRenderPass                                   renderPass  = VK_NULL_HANDLE;
    VkShaderModule                                 vertShader  = VK_NULL_HANDLE;
    VkShaderModule                                 fragShader  = VK_NULL_HANDLE;
    VkExtent2D                                     extent      = {};
    bool                                           depthTest   = true;
    std::vector<VkVertexInputBindingDescription>   bindingDescs;
    std::vector<VkVertexInputAttributeDescription> attributeDescs;
    std::vector<VkDescriptorSetLayout>             setLayouts;
};
```

`createGraphicsPipeline` also has a convenience overload that takes file paths directly:

```cpp
Pipeline createGraphicsPipeline(device, renderPass, extent,
    "vert.spv", "frag.spv", depthTest, bindingDescs, attributeDescs, setLayouts);
```

This overload loads shaders from disk, creates the pipeline, and destroys the shader modules before returning.

### CommandPoolConfig

```cpp
struct CommandPoolConfig { VkDevice device; uint32_t queueFamily; };
```

### CommandBufferConfig

```cpp
struct CommandBufferConfig { VkDevice device; VkCommandPool commandPool; uint32_t count = 1; };
```

### SyncConfig

```cpp
struct SyncConfig { VkDevice device = VK_NULL_HANDLE; uint32_t maxFrames = 2; };
```

### DescriptorSetLayoutConfig

```cpp
struct DescriptorSetLayoutConfig {
    VkDevice                                  device = VK_NULL_HANDLE;
    std::vector<VkDescriptorSetLayoutBinding> bindings;
};
```

### DescriptorPoolConfig

```cpp
struct DescriptorPoolConfig {
    VkDevice                    device   = VK_NULL_HANDLE;
    uint32_t                    maxSets  = 1;
    std::vector<VkDescriptorPoolSize> poolSizes;
};
```

### DrawRecordConfig

```cpp
struct DrawRecordConfig {
    VkCommandBuffer              commandBuffer;
    VkRenderPass                 renderPass;
    VkFramebuffer                framebuffer;
    VkPipeline                   pipeline;
    VkPipelineLayout             pipelineLayout = VK_NULL_HANDLE;
    std::vector<VkDescriptorSet> descriptorSets;
    VkExtent2D                   extent;
    VkClearColorValue            clearColor     = { { 0.0f, 0.0f, 0.0f, 1.0f } };
    float                        clearDepth     = 1.0f;
    std::vector<VkBuffer>        vertexBuffers;
    std::vector<VkDeviceSize>    vertexOffsets;
    VkBuffer                     indexBuffer    = VK_NULL_HANDLE;
    uint32_t                     vertexCount    = 3;
    uint32_t                     indexCount     = 0;
};
```

Used internally by `recordDrawCommands`. You typically don't construct this directly — you use `PresentConfig` instead.

### PresentConfig

```cpp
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
    VkClearColorValue            clearColor     = { 0.0f, 0.0f, 0.0f, 1.0f };
    float                        clearDepth     = 1.0f;
    std::vector<VkBuffer>        vertexBuffers;
    std::vector<VkDeviceSize>    vertexOffsets;
    VkBuffer                     indexBuffer    = VK_NULL_HANDLE;
    uint32_t                     vertexCount    = 3;
    uint32_t                     indexCount     = 0;
};
```

## Function reference

### Instance & surface

**`VkInstance createInstance(const InstanceConfig& config = {})`**

Creates a Vulkan instance. Extensions and layers are taken from the config vectors.

**`VkPhysicalDevice pickPhysicalDevice(VkInstance instance)`**

Enumerates physical devices and prefers discrete GPUs. Falls back to the first available device if none found. Throws if no Vulkan-capable GPU exists.

**`QueueFamilies findQueueFamilies(VkPhysicalDevice device, VkSurfaceKHR surface)`**

Finds graphics and present queue families. May return the same family for both. Throws if either is missing.

**`template<typename F> VkSurfaceKHR createSurfaceFrom(VkInstance instance, F&& creator)`**

Generic surface factory. The `creator` callable receives `(VkInstance, VkSurfaceKHR*)` and returns `VkResult`. Example with GLFW:

```cpp
auto surface = vev::createSurfaceFrom(instance, [&](VkInstance inst, VkSurfaceKHR* out) {
    return glfwCreateWindowSurface(inst, window, nullptr, out);
});
```

### Device & swapchain

**`LogicalDevice createLogicalDevice(const LogicalDeviceConfig& config)`**

Creates a logical device with the requested queue families and extensions. Each unique queue family gets one queue. Handles the case where graphics and present share the same family.

**`SwapchainSupport querySwapchainSupport(VkPhysicalDevice device, VkSurfaceKHR surface)`**

Returns surface capabilities, supported formats, and present modes. Used internally by `createSwapchain`, but exposed if you need the data.

**`Swapchain createSwapchain(const SwapchainConfig& config)`**

Creates a swapchain with these defaults:
- Format: `VK_FORMAT_B8G8R8A8_UNORM` with `VK_COLORSPACE_SRGB_NONLINEAR_KHR` (falls back to first available)
- Present mode: `VK_PRESENT_MODE_FIFO_KHR` (always available per spec)
- Image count: `minImageCount + 1` (triple buffering), clamped to `maxImageCount`
- Sharing mode: `CONCURRENT` if graphics and present queues differ, `EXCLUSIVE` otherwise

### Images & views

**`VkImageView createImageView(const ImageViewConfig& config)`**

Creates a 2D image view with one mip level, one array layer, and identity component swizzle. Set `aspectFlags` to `VK_IMAGE_ASPECT_DEPTH_BIT` for depth images.

**`DepthImage createDepthImage(VmaAllocator allocator, VkDevice device, VkExtent2D extent, VkFormat format)`**

Allocates a depth image via VMA and creates its image view in one call. The image has `VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT` and optimal tiling.

**`VkFormat findDepthFormat(VkPhysicalDevice physicalDevice)`**

Tries `D32_SFLOAT`, `D32_SFLOAT_S8_UINT`, `D24_UNORM_S8_UINT` in order. Returns the first format that supports depth-stencil attachment. Throws if none found.

**`void destroyDepthImage(VmaAllocator allocator, VkDevice device, DepthImage& depth)`**

Destroys the image view and frees the VMA image allocation. Nulls out all handles.

### Render pass & framebuffers

**`VkRenderPass createRenderPass(const RenderPassConfig& config)`**

Creates a single-subpass render pass with one color attachment and an optional depth attachment. The subpass dependency handles the image layout transition from external to color/depth attachment.

**`VkFramebuffer createFramebuffer(const FramebufferConfig& config)`**

Creates a framebuffer with one color attachment. If `depthImageView` is not null, a depth attachment is added.

**`std::vector<VkImageView> createSwapchainImageViews(VkDevice device, const Swapchain& swapchain)`**

Creates one color image view per swapchain image. Convenience batch wrapper around `createImageView`.

### Shaders & pipelines

**`VkShaderModule createShaderModule(const ShaderModuleConfig& config)`**

Loads a SPIR-V binary from disk and creates a shader module. Throws if the file cannot be opened.

**`Pipeline createGraphicsPipeline(const PipelineConfig& config)`**

Creates a full graphics pipeline with:
- Vertex + fragment shader stages (`"main"` entry point)
- Dynamic viewport and scissor
- Back-face culling with clockwise front face (Vulkan Y-flip convention)
- `VK_COMPARE_OP_LESS` depth test (gated by `depthTest` flag)
- No blending (overwrite mode)
- Push constants disabled by default

**`Pipeline createGraphicsPipeline(VkDevice, VkRenderPass, VkExtent2D, const char* vertPath, const char* fragPath, ...)`**

File-path overload. Loads shaders from `.spv` files, creates the pipeline, and destroys the intermediate shader modules automatically.

**`void destroyPipeline(VkDevice device, Pipeline& pipeline)`**

Destroys both the pipeline handle and its layout. Nulls out both fields.

### Command buffers

**`VkCommandPool createCommandPool(const CommandPoolConfig& config)`**

Creates a command pool with `VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT` so individual command buffers can be reset.

**`std::vector<VkCommandBuffer> allocateCommandBuffers(const CommandBufferConfig& config)`**

Allocates `count` primary command buffers from the given pool.

### Synchronization

**`SyncObjects createSyncObjects(const SyncConfig& config)`**

Creates two semaphores (`imageAvailable`, `renderFinished`) and one fence (`inFlight`). The fence starts signaled so the first frame's wait does not deadlock.

**`void destroySyncObjects(VkDevice device, SyncObjects& sync)`**

Destroys both semaphores and the fence. Nulls out all handles.

### Drawing

**`void recordDrawCommands(const DrawRecordConfig& config)`**

Records a full draw into the provided command buffer: begin, begin render pass (clears color+depth), bind pipeline, bind descriptor sets if present, bind vertex buffers, set viewport/scissor, draw (indexed if `indexBuffer` is set), end render pass, end command buffer.

**`void drawFrame(const PresentConfig& config, const SyncObjects& sync, uint32_t* currentImageOut = nullptr)`**

Full-frame orchestration: waits for the previous frame's fence, acquires the next swapchain image, records draw commands, submits to the graphics queue with semaphore signaling, and presents. Optionally outputs the acquired image index.

**`void drawFrame(const VulkanContext& ctx, const PresentConfig& cfg, uint32_t* currentImageOut = nullptr)`**

Convenience overload that pulls `sync` from `ctx.sync`. Use with `lazyInit`.

### Memory & buffers

**`VmaAllocator createAllocator(const AllocatorConfig& config)`**

Creates a VMA allocator. Set `flags` to `VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT` if you need buffer device addresses.

**`Buffer createBuffer(VmaAllocator allocator, VkDeviceSize size, VkBufferUsageFlags usage, VmaMemoryUsage memoryUsage = VMA_MEMORY_USAGE_AUTO)`**

General-purpose buffer creation via VMA. Use `memoryUsage` to control the allocation strategy (e.g. `VMA_MEMORY_USAGE_AUTO_PREFER_HOST` for staging).

**`Buffer createUniformBuffer(VmaAllocator allocator, VkDeviceSize size)`**

Creates a `VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT` buffer with `VMA_ALLOCATION_CREATE_MAPPED_BIT` so `allocInfo.pMappedData` is always valid. Use with `copyToMapped` for per-frame updates.

**`void copyToMapped(Buffer& buffer, const void* data, size_t size)`**

Copies data into a persistently-mapped buffer via `memcpy`. Throws if the buffer was not created with `VMA_ALLOCATION_CREATE_MAPPED_BIT`.

**`void stagingUpload(VmaAllocator allocator, VkDevice device, VkBuffer dstBuffer, const void* data, size_t size, VkCommandBuffer cmdBuffer, VkQueue queue)`**

Uploads data to a device-local buffer using a staging buffer. Creates a temporary host-visible buffer, copies data into it, records a `vkCmdCopyBuffer` into the provided command buffer, submits with a fence, waits for completion, then destroys the staging buffer. The fence isolates this upload — it does not stall the entire queue.

**`void destroyBuffer(VmaAllocator allocator, Buffer& buffer)`**

Destroys the buffer via VMA and nulls out the handles.

### Descriptor sets

**`VkDescriptorSetLayout createDescriptorSetLayout(const DescriptorSetLayoutConfig& config)`**

Creates a descriptor set layout from a list of bindings.

**`VkDescriptorPool createDescriptorPool(const DescriptorPoolConfig& config)`**

Creates a descriptor pool with the given max set count and pool sizes.

**`std::vector<VkDescriptorSet> allocateDescriptorSets(VkDevice device, VkDescriptorPool pool, VkDescriptorSetLayout layout, uint32_t count = 1)`**

Allocates `count` descriptor sets from the pool, all sharing the same layout.

**`void updateDescriptorSetUBO(VkDevice device, VkDescriptorSet set, uint32_t binding, VkBuffer buffer, size_t size)`**

Updates a descriptor set binding with a uniform buffer descriptor. Assumes `VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER`.

**`void destroyDescriptorSetLayout(VkDevice device, VkDescriptorSetLayout layout)`**
**`void destroyDescriptorPool(VkDevice device, VkDescriptorPool pool)`**

### Context lifecycle

**`VulkanContext lazyInit(const VulkanContextConfig& config)`**

One-shot initialization of everything needed for rendering. In order:
1. Picks a physical device (prefers discrete GPU)
2. Finds queue families (graphics + present)
3. Creates logical device
4. Creates VMA allocator
5. Creates swapchain (FIFO, B8G8R8A8 SRGB, triple buffering)
6. Creates swapchain image views
7. Optionally creates depth image (D32 → D32S8 → D24S8)
8. Creates render pass (color + optional depth)
9. Creates framebuffers (one per swapchain image)
10. Creates command pool and one command buffer
11. Creates sync objects (2 semaphores + 1 fence)

Callers that need more control (e.g. custom surface format or present mode) should call the individual `create*` functions directly instead.

**`void destroyContext(VulkanContext& ctx)`**

Destroys everything in the context in the correct order: sync objects → command pool → framebuffers → render pass → image views → depth image → swapchain → allocator → device. Nulls `ctx.device.device` when done.

## Minimal example (GLFW)

```cpp
#define VMA_IMPLEMENTATION
#include "vev.h"
#include <GLFW/glfw3.h>

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    auto window = glfwCreateWindow(800, 600, "Vulkan", nullptr, nullptr);

    uint32_t extCount;
    const char** exts = glfwGetRequiredInstanceExtensions(&extCount);

    auto instance = vev::createInstance({
        .appName    = "My App",
        .extensions = { exts, exts + extCount },
    });

    auto surface = vev::createSurfaceFrom(instance, [&](VkInstance inst, VkSurfaceKHR* out) {
        return glfwCreateWindowSurface(inst, window, nullptr, out);
    });

    auto ctx = vev::lazyInit({ instance, surface, 800, 600, false });

    auto pipeline = vev::createGraphicsPipeline(
        ctx.device.device, ctx.renderPass, ctx.extent,
        "vert.spv", "frag.spv");

    vev::PresentConfig cfg;
    cfg.device         = ctx.device.device;
    cfg.swapchain      = ctx.swapchain.handle;
    cfg.presentQueue   = ctx.device.present;
    cfg.graphicsQueue  = ctx.device.graphics;
    cfg.commandBuffer  = ctx.commandBuffer;
    cfg.pipeline       = pipeline.handle;
    cfg.pipelineLayout = pipeline.layout;
    cfg.framebuffers   = ctx.framebuffers;
    cfg.renderPass     = ctx.renderPass;
    cfg.extent         = ctx.extent;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        vev::drawFrame(ctx, cfg);
    }

    vkDeviceWaitIdle(ctx.device.device);
    vev::destroyPipeline(ctx.device.device, pipeline);
    vev::destroyContext(ctx);
    vkDestroySurfaceKHR(instance, surface, nullptr);
    vkDestroyInstance(instance, nullptr);
    glfwDestroyWindow(window);
    glfwTerminate();
}
```
