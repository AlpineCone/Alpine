// Vulkan, and the functions of native/vulkan.c that find it on the computer.
#include <vulkan/vulkan_core.h>

void alpineFindVulkan(PFN_vkGetInstanceProcAddr find);
void alpineUseInstance(VkInstance instance);
void alpineUseDevice(VkDevice device);
