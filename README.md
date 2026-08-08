# VEV — Vosta's Easy Vulkan

A single-header C++20 wrapper that eliminates Vulkan boilerplate.

**Include `vev.h`, link `vulkan-1.lib`, and you're done.** All functions throw on failure — no `VkResult` checks, no verbose struct wiring, no copy-paste patterns.

## Requirements

- **C++20** or later
- **Vulkan SDK** (headers + `vulkan-1.lib`)
- A **C++20 compiler** (MSVC 2022+, Clang 17+, GCC 13+)

## Quick start

```cpp
#define VMA_IMPLEMENTATION
#include "vev.h"

int main() {
    auto instance = vev::createInstance();
    // ...
    vkDestroyInstance(instance, nullptr);
}
```

## Integration

1. Copy `vev.h` and the `thirdparty/` directory into your project
2. Add `thirdparty/Vulkan/include` and `thirdparty/VMA` to your include paths
3. Link against `vulkan-1.lib` and `thirdparty/Vulkan/lib/vulkan-1.lib`
4. In **exactly one** `.cpp` file, `#define VMA_IMPLEMENTATION` before including `vev.h`

## Example (GLFW)

See [API.md](API.md) for a complete working example with windowing, swapchain creation, and frame rendering.

## API overview

| Module | What it covers |
|--------|---------------|
| Instance & Surface | `createInstance`, `pickPhysicalDevice`, `findQueueFamilies`, `createSurfaceFrom` |
| Device & Swapchain | `createLogicalDevice`, `createSwapchain`, `querySwapchainSupport` |
| Images & Views | `createImageView`, `createDepthImage`, `findDepthFormat` |
| Render Pass | `createRenderPass`, `createFramebuffer`, `createSwapchainImageViews` |
| Shaders & Pipelines | `createShaderModule`, `createGraphicsPipeline` (with SPIR-V file-path overload) |
| Command Buffers | `createCommandPool`, `allocateCommandBuffers` |
| Synchronization | `createSyncObjects` (semaphores + fence) |
| Drawing | `recordDrawCommands`, `drawFrame` (full-frame orchestration) |
| Buffers & Memory | VMA-backed: `createBuffer`, `createUniformBuffer`, `stagingUpload`, `copyToMapped` |
| Descriptor Sets | `createDescriptorSetLayout`, `createDescriptorPool`, `allocateDescriptorSets`, `updateDescriptorSetUBO` |
| Context | `lazyInit` one-shot setup, `destroyContext` teardown |

Every `create*` function takes a flat config struct. Every handle field defaults to `VK_NULL_HANDLE` — fill in only what you need. See [API.md](API.md) for the full reference.

## License

VEV itself is licensed under **0BSD**. See [LICENSE.txt](LICENSE.txt).

Third-party libraries under `thirdparty/` use their own licenses:
- **VMA** (Vulkan Memory Allocator) — MIT, see `thirdparty/VMA/LICENSE.txt`
