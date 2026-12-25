#pragma once
// Vulkan, and the functions of native/vulkan.c that find it on the computer.

// A browser has addresses of 32 bits and no Vulkan. This lets the code be checked there all the same.
#define VK_USE_64_BIT_PTR_DEFINES 1
#include <vulkan/vulkan_core.h>

void alpineFindVulkan(PFN_vkGetInstanceProcAddr find);
void alpineUseInstance(VkInstance instance);
void alpineUseDevice(VkDevice device);
