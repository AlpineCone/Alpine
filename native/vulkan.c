// Written by tools/vulkan.py. A change here is lost when it runs again.

#include "../source/graphics/vulkan.h"

static PFN_vkAcquireNextImageKHR vkAcquireNextImageKHR_;
VKAPI_ATTR VkResult VKAPI_CALL vkAcquireNextImageKHR(VkDevice device, VkSwapchainKHR swapchain, uint64_t timeout, VkSemaphore semaphore, VkFence fence, uint32_t* pImageIndex)
{
    return vkAcquireNextImageKHR_(device, swapchain, timeout, semaphore, fence, pImageIndex);
}

static PFN_vkAllocateCommandBuffers vkAllocateCommandBuffers_;
VKAPI_ATTR VkResult VKAPI_CALL vkAllocateCommandBuffers(VkDevice device, const VkCommandBufferAllocateInfo* pAllocateInfo, VkCommandBuffer* pCommandBuffers)
{
    return vkAllocateCommandBuffers_(device, pAllocateInfo, pCommandBuffers);
}

static PFN_vkAllocateDescriptorSets vkAllocateDescriptorSets_;
VKAPI_ATTR VkResult VKAPI_CALL vkAllocateDescriptorSets(VkDevice device, const VkDescriptorSetAllocateInfo* pAllocateInfo, VkDescriptorSet* pDescriptorSets)
{
    return vkAllocateDescriptorSets_(device, pAllocateInfo, pDescriptorSets);
}

static PFN_vkAllocateMemory vkAllocateMemory_;
VKAPI_ATTR VkResult VKAPI_CALL vkAllocateMemory(VkDevice device, const VkMemoryAllocateInfo* pAllocateInfo, const VkAllocationCallbacks* pAllocator, VkDeviceMemory* pMemory)
{
    return vkAllocateMemory_(device, pAllocateInfo, pAllocator, pMemory);
}

static PFN_vkBeginCommandBuffer vkBeginCommandBuffer_;
VKAPI_ATTR VkResult VKAPI_CALL vkBeginCommandBuffer(VkCommandBuffer commandBuffer, const VkCommandBufferBeginInfo* pBeginInfo)
{
    return vkBeginCommandBuffer_(commandBuffer, pBeginInfo);
}

static PFN_vkBindBufferMemory vkBindBufferMemory_;
VKAPI_ATTR VkResult VKAPI_CALL vkBindBufferMemory(VkDevice device, VkBuffer buffer, VkDeviceMemory memory, VkDeviceSize memoryOffset)
{
    return vkBindBufferMemory_(device, buffer, memory, memoryOffset);
}

static PFN_vkBindImageMemory vkBindImageMemory_;
VKAPI_ATTR VkResult VKAPI_CALL vkBindImageMemory(VkDevice device, VkImage image, VkDeviceMemory memory, VkDeviceSize memoryOffset)
{
    return vkBindImageMemory_(device, image, memory, memoryOffset);
}

static PFN_vkCmdBeginRenderPass vkCmdBeginRenderPass_;
VKAPI_ATTR void VKAPI_CALL vkCmdBeginRenderPass(VkCommandBuffer commandBuffer, const VkRenderPassBeginInfo* pRenderPassBegin, VkSubpassContents contents)
{
    vkCmdBeginRenderPass_(commandBuffer, pRenderPassBegin, contents);
}

static PFN_vkCmdBindDescriptorSets vkCmdBindDescriptorSets_;
VKAPI_ATTR void VKAPI_CALL vkCmdBindDescriptorSets(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t firstSet, uint32_t descriptorSetCount, const VkDescriptorSet* pDescriptorSets, uint32_t dynamicOffsetCount, const uint32_t* pDynamicOffsets)
{
    vkCmdBindDescriptorSets_(commandBuffer, pipelineBindPoint, layout, firstSet, descriptorSetCount, pDescriptorSets, dynamicOffsetCount, pDynamicOffsets);
}

static PFN_vkCmdBindPipeline vkCmdBindPipeline_;
VKAPI_ATTR void VKAPI_CALL vkCmdBindPipeline(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipeline pipeline)
{
    vkCmdBindPipeline_(commandBuffer, pipelineBindPoint, pipeline);
}

static PFN_vkCmdCopyBufferToImage vkCmdCopyBufferToImage_;
VKAPI_ATTR void VKAPI_CALL vkCmdCopyBufferToImage(VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkBufferImageCopy* pRegions)
{
    vkCmdCopyBufferToImage_(commandBuffer, srcBuffer, dstImage, dstImageLayout, regionCount, pRegions);
}

static PFN_vkCmdCopyImageToBuffer vkCmdCopyImageToBuffer_;
VKAPI_ATTR void VKAPI_CALL vkCmdCopyImageToBuffer(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkBuffer dstBuffer, uint32_t regionCount, const VkBufferImageCopy* pRegions)
{
    vkCmdCopyImageToBuffer_(commandBuffer, srcImage, srcImageLayout, dstBuffer, regionCount, pRegions);
}

static PFN_vkCmdDraw vkCmdDraw_;
VKAPI_ATTR void VKAPI_CALL vkCmdDraw(VkCommandBuffer commandBuffer, uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance)
{
    vkCmdDraw_(commandBuffer, vertexCount, instanceCount, firstVertex, firstInstance);
}

static PFN_vkCmdEndRenderPass vkCmdEndRenderPass_;
VKAPI_ATTR void VKAPI_CALL vkCmdEndRenderPass(VkCommandBuffer commandBuffer)
{
    vkCmdEndRenderPass_(commandBuffer);
}

static PFN_vkCmdPipelineBarrier vkCmdPipelineBarrier_;
VKAPI_ATTR void VKAPI_CALL vkCmdPipelineBarrier(VkCommandBuffer commandBuffer, VkPipelineStageFlags srcStageMask, VkPipelineStageFlags dstStageMask, VkDependencyFlags dependencyFlags, uint32_t memoryBarrierCount, const VkMemoryBarrier* pMemoryBarriers, uint32_t bufferMemoryBarrierCount, const VkBufferMemoryBarrier* pBufferMemoryBarriers, uint32_t imageMemoryBarrierCount, const VkImageMemoryBarrier* pImageMemoryBarriers)
{
    vkCmdPipelineBarrier_(commandBuffer, srcStageMask, dstStageMask, dependencyFlags, memoryBarrierCount, pMemoryBarriers, bufferMemoryBarrierCount, pBufferMemoryBarriers, imageMemoryBarrierCount, pImageMemoryBarriers);
}

static PFN_vkCmdSetScissor vkCmdSetScissor_;
VKAPI_ATTR void VKAPI_CALL vkCmdSetScissor(VkCommandBuffer commandBuffer, uint32_t firstScissor, uint32_t scissorCount, const VkRect2D* pScissors)
{
    vkCmdSetScissor_(commandBuffer, firstScissor, scissorCount, pScissors);
}

static PFN_vkCmdSetViewport vkCmdSetViewport_;
VKAPI_ATTR void VKAPI_CALL vkCmdSetViewport(VkCommandBuffer commandBuffer, uint32_t firstViewport, uint32_t viewportCount, const VkViewport* pViewports)
{
    vkCmdSetViewport_(commandBuffer, firstViewport, viewportCount, pViewports);
}

static PFN_vkCreateBuffer vkCreateBuffer_;
VKAPI_ATTR VkResult VKAPI_CALL vkCreateBuffer(VkDevice device, const VkBufferCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkBuffer* pBuffer)
{
    return vkCreateBuffer_(device, pCreateInfo, pAllocator, pBuffer);
}

static PFN_vkCreateCommandPool vkCreateCommandPool_;
VKAPI_ATTR VkResult VKAPI_CALL vkCreateCommandPool(VkDevice device, const VkCommandPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkCommandPool* pCommandPool)
{
    return vkCreateCommandPool_(device, pCreateInfo, pAllocator, pCommandPool);
}

static PFN_vkCreateDescriptorPool vkCreateDescriptorPool_;
VKAPI_ATTR VkResult VKAPI_CALL vkCreateDescriptorPool(VkDevice device, const VkDescriptorPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorPool* pDescriptorPool)
{
    return vkCreateDescriptorPool_(device, pCreateInfo, pAllocator, pDescriptorPool);
}

static PFN_vkCreateDescriptorSetLayout vkCreateDescriptorSetLayout_;
VKAPI_ATTR VkResult VKAPI_CALL vkCreateDescriptorSetLayout(VkDevice device, const VkDescriptorSetLayoutCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorSetLayout* pSetLayout)
{
    return vkCreateDescriptorSetLayout_(device, pCreateInfo, pAllocator, pSetLayout);
}

static PFN_vkCreateDevice vkCreateDevice_;
VKAPI_ATTR VkResult VKAPI_CALL vkCreateDevice(VkPhysicalDevice physicalDevice, const VkDeviceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDevice* pDevice)
{
    return vkCreateDevice_(physicalDevice, pCreateInfo, pAllocator, pDevice);
}

static PFN_vkCreateFence vkCreateFence_;
VKAPI_ATTR VkResult VKAPI_CALL vkCreateFence(VkDevice device, const VkFenceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkFence* pFence)
{
    return vkCreateFence_(device, pCreateInfo, pAllocator, pFence);
}

static PFN_vkCreateFramebuffer vkCreateFramebuffer_;
VKAPI_ATTR VkResult VKAPI_CALL vkCreateFramebuffer(VkDevice device, const VkFramebufferCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkFramebuffer* pFramebuffer)
{
    return vkCreateFramebuffer_(device, pCreateInfo, pAllocator, pFramebuffer);
}

static PFN_vkCreateGraphicsPipelines vkCreateGraphicsPipelines_;
VKAPI_ATTR VkResult VKAPI_CALL vkCreateGraphicsPipelines(VkDevice device, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkGraphicsPipelineCreateInfo* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines)
{
    return vkCreateGraphicsPipelines_(device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
}

static PFN_vkCreateImage vkCreateImage_;
VKAPI_ATTR VkResult VKAPI_CALL vkCreateImage(VkDevice device, const VkImageCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkImage* pImage)
{
    return vkCreateImage_(device, pCreateInfo, pAllocator, pImage);
}

static PFN_vkCreateImageView vkCreateImageView_;
VKAPI_ATTR VkResult VKAPI_CALL vkCreateImageView(VkDevice device, const VkImageViewCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkImageView* pView)
{
    return vkCreateImageView_(device, pCreateInfo, pAllocator, pView);
}

static PFN_vkCreateInstance vkCreateInstance_;
VKAPI_ATTR VkResult VKAPI_CALL vkCreateInstance(const VkInstanceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkInstance* pInstance)
{
    return vkCreateInstance_(pCreateInfo, pAllocator, pInstance);
}

static PFN_vkCreatePipelineLayout vkCreatePipelineLayout_;
VKAPI_ATTR VkResult VKAPI_CALL vkCreatePipelineLayout(VkDevice device, const VkPipelineLayoutCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPipelineLayout* pPipelineLayout)
{
    return vkCreatePipelineLayout_(device, pCreateInfo, pAllocator, pPipelineLayout);
}

static PFN_vkCreateRenderPass vkCreateRenderPass_;
VKAPI_ATTR VkResult VKAPI_CALL vkCreateRenderPass(VkDevice device, const VkRenderPassCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkRenderPass* pRenderPass)
{
    return vkCreateRenderPass_(device, pCreateInfo, pAllocator, pRenderPass);
}

static PFN_vkCreateSampler vkCreateSampler_;
VKAPI_ATTR VkResult VKAPI_CALL vkCreateSampler(VkDevice device, const VkSamplerCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSampler* pSampler)
{
    return vkCreateSampler_(device, pCreateInfo, pAllocator, pSampler);
}

static PFN_vkCreateSemaphore vkCreateSemaphore_;
VKAPI_ATTR VkResult VKAPI_CALL vkCreateSemaphore(VkDevice device, const VkSemaphoreCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSemaphore* pSemaphore)
{
    return vkCreateSemaphore_(device, pCreateInfo, pAllocator, pSemaphore);
}

static PFN_vkCreateShaderModule vkCreateShaderModule_;
VKAPI_ATTR VkResult VKAPI_CALL vkCreateShaderModule(VkDevice device, const VkShaderModuleCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkShaderModule* pShaderModule)
{
    return vkCreateShaderModule_(device, pCreateInfo, pAllocator, pShaderModule);
}

static PFN_vkCreateSwapchainKHR vkCreateSwapchainKHR_;
VKAPI_ATTR VkResult VKAPI_CALL vkCreateSwapchainKHR(VkDevice device, const VkSwapchainCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSwapchainKHR* pSwapchain)
{
    return vkCreateSwapchainKHR_(device, pCreateInfo, pAllocator, pSwapchain);
}

static PFN_vkDestroyBuffer vkDestroyBuffer_;
VKAPI_ATTR void VKAPI_CALL vkDestroyBuffer(VkDevice device, VkBuffer buffer, const VkAllocationCallbacks* pAllocator)
{
    vkDestroyBuffer_(device, buffer, pAllocator);
}

static PFN_vkDestroyCommandPool vkDestroyCommandPool_;
VKAPI_ATTR void VKAPI_CALL vkDestroyCommandPool(VkDevice device, VkCommandPool commandPool, const VkAllocationCallbacks* pAllocator)
{
    vkDestroyCommandPool_(device, commandPool, pAllocator);
}

static PFN_vkDestroyDescriptorPool vkDestroyDescriptorPool_;
VKAPI_ATTR void VKAPI_CALL vkDestroyDescriptorPool(VkDevice device, VkDescriptorPool descriptorPool, const VkAllocationCallbacks* pAllocator)
{
    vkDestroyDescriptorPool_(device, descriptorPool, pAllocator);
}

static PFN_vkDestroyDescriptorSetLayout vkDestroyDescriptorSetLayout_;
VKAPI_ATTR void VKAPI_CALL vkDestroyDescriptorSetLayout(VkDevice device, VkDescriptorSetLayout descriptorSetLayout, const VkAllocationCallbacks* pAllocator)
{
    vkDestroyDescriptorSetLayout_(device, descriptorSetLayout, pAllocator);
}

static PFN_vkDestroyDevice vkDestroyDevice_;
VKAPI_ATTR void VKAPI_CALL vkDestroyDevice(VkDevice device, const VkAllocationCallbacks* pAllocator)
{
    vkDestroyDevice_(device, pAllocator);
}

static PFN_vkDestroyFence vkDestroyFence_;
VKAPI_ATTR void VKAPI_CALL vkDestroyFence(VkDevice device, VkFence fence, const VkAllocationCallbacks* pAllocator)
{
    vkDestroyFence_(device, fence, pAllocator);
}

static PFN_vkDestroyFramebuffer vkDestroyFramebuffer_;
VKAPI_ATTR void VKAPI_CALL vkDestroyFramebuffer(VkDevice device, VkFramebuffer framebuffer, const VkAllocationCallbacks* pAllocator)
{
    vkDestroyFramebuffer_(device, framebuffer, pAllocator);
}

static PFN_vkDestroyImage vkDestroyImage_;
VKAPI_ATTR void VKAPI_CALL vkDestroyImage(VkDevice device, VkImage image, const VkAllocationCallbacks* pAllocator)
{
    vkDestroyImage_(device, image, pAllocator);
}

static PFN_vkDestroyImageView vkDestroyImageView_;
VKAPI_ATTR void VKAPI_CALL vkDestroyImageView(VkDevice device, VkImageView imageView, const VkAllocationCallbacks* pAllocator)
{
    vkDestroyImageView_(device, imageView, pAllocator);
}

static PFN_vkDestroyInstance vkDestroyInstance_;
VKAPI_ATTR void VKAPI_CALL vkDestroyInstance(VkInstance instance, const VkAllocationCallbacks* pAllocator)
{
    vkDestroyInstance_(instance, pAllocator);
}

static PFN_vkDestroyPipeline vkDestroyPipeline_;
VKAPI_ATTR void VKAPI_CALL vkDestroyPipeline(VkDevice device, VkPipeline pipeline, const VkAllocationCallbacks* pAllocator)
{
    vkDestroyPipeline_(device, pipeline, pAllocator);
}

static PFN_vkDestroyPipelineLayout vkDestroyPipelineLayout_;
VKAPI_ATTR void VKAPI_CALL vkDestroyPipelineLayout(VkDevice device, VkPipelineLayout pipelineLayout, const VkAllocationCallbacks* pAllocator)
{
    vkDestroyPipelineLayout_(device, pipelineLayout, pAllocator);
}

static PFN_vkDestroyRenderPass vkDestroyRenderPass_;
VKAPI_ATTR void VKAPI_CALL vkDestroyRenderPass(VkDevice device, VkRenderPass renderPass, const VkAllocationCallbacks* pAllocator)
{
    vkDestroyRenderPass_(device, renderPass, pAllocator);
}

static PFN_vkDestroySampler vkDestroySampler_;
VKAPI_ATTR void VKAPI_CALL vkDestroySampler(VkDevice device, VkSampler sampler, const VkAllocationCallbacks* pAllocator)
{
    vkDestroySampler_(device, sampler, pAllocator);
}

static PFN_vkDestroySemaphore vkDestroySemaphore_;
VKAPI_ATTR void VKAPI_CALL vkDestroySemaphore(VkDevice device, VkSemaphore semaphore, const VkAllocationCallbacks* pAllocator)
{
    vkDestroySemaphore_(device, semaphore, pAllocator);
}

static PFN_vkDestroyShaderModule vkDestroyShaderModule_;
VKAPI_ATTR void VKAPI_CALL vkDestroyShaderModule(VkDevice device, VkShaderModule shaderModule, const VkAllocationCallbacks* pAllocator)
{
    vkDestroyShaderModule_(device, shaderModule, pAllocator);
}

static PFN_vkDestroySurfaceKHR vkDestroySurfaceKHR_;
VKAPI_ATTR void VKAPI_CALL vkDestroySurfaceKHR(VkInstance instance, VkSurfaceKHR surface, const VkAllocationCallbacks* pAllocator)
{
    vkDestroySurfaceKHR_(instance, surface, pAllocator);
}

static PFN_vkDestroySwapchainKHR vkDestroySwapchainKHR_;
VKAPI_ATTR void VKAPI_CALL vkDestroySwapchainKHR(VkDevice device, VkSwapchainKHR swapchain, const VkAllocationCallbacks* pAllocator)
{
    vkDestroySwapchainKHR_(device, swapchain, pAllocator);
}

static PFN_vkDeviceWaitIdle vkDeviceWaitIdle_;
VKAPI_ATTR VkResult VKAPI_CALL vkDeviceWaitIdle(VkDevice device)
{
    return vkDeviceWaitIdle_(device);
}

static PFN_vkEndCommandBuffer vkEndCommandBuffer_;
VKAPI_ATTR VkResult VKAPI_CALL vkEndCommandBuffer(VkCommandBuffer commandBuffer)
{
    return vkEndCommandBuffer_(commandBuffer);
}

static PFN_vkEnumeratePhysicalDevices vkEnumeratePhysicalDevices_;
VKAPI_ATTR VkResult VKAPI_CALL vkEnumeratePhysicalDevices(VkInstance instance, uint32_t* pPhysicalDeviceCount, VkPhysicalDevice* pPhysicalDevices)
{
    return vkEnumeratePhysicalDevices_(instance, pPhysicalDeviceCount, pPhysicalDevices);
}

static PFN_vkFreeCommandBuffers vkFreeCommandBuffers_;
VKAPI_ATTR void VKAPI_CALL vkFreeCommandBuffers(VkDevice device, VkCommandPool commandPool, uint32_t commandBufferCount, const VkCommandBuffer* pCommandBuffers)
{
    vkFreeCommandBuffers_(device, commandPool, commandBufferCount, pCommandBuffers);
}

static PFN_vkFreeMemory vkFreeMemory_;
VKAPI_ATTR void VKAPI_CALL vkFreeMemory(VkDevice device, VkDeviceMemory memory, const VkAllocationCallbacks* pAllocator)
{
    vkFreeMemory_(device, memory, pAllocator);
}

static PFN_vkGetBufferMemoryRequirements vkGetBufferMemoryRequirements_;
VKAPI_ATTR void VKAPI_CALL vkGetBufferMemoryRequirements(VkDevice device, VkBuffer buffer, VkMemoryRequirements* pMemoryRequirements)
{
    vkGetBufferMemoryRequirements_(device, buffer, pMemoryRequirements);
}

static PFN_vkGetDeviceQueue vkGetDeviceQueue_;
VKAPI_ATTR void VKAPI_CALL vkGetDeviceQueue(VkDevice device, uint32_t queueFamilyIndex, uint32_t queueIndex, VkQueue* pQueue)
{
    vkGetDeviceQueue_(device, queueFamilyIndex, queueIndex, pQueue);
}

static PFN_vkGetImageMemoryRequirements vkGetImageMemoryRequirements_;
VKAPI_ATTR void VKAPI_CALL vkGetImageMemoryRequirements(VkDevice device, VkImage image, VkMemoryRequirements* pMemoryRequirements)
{
    vkGetImageMemoryRequirements_(device, image, pMemoryRequirements);
}

static PFN_vkGetPhysicalDeviceFormatProperties vkGetPhysicalDeviceFormatProperties_;
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceFormatProperties(VkPhysicalDevice physicalDevice, VkFormat format, VkFormatProperties* pFormatProperties)
{
    vkGetPhysicalDeviceFormatProperties_(physicalDevice, format, pFormatProperties);
}

static PFN_vkGetPhysicalDeviceMemoryProperties vkGetPhysicalDeviceMemoryProperties_;
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceMemoryProperties(VkPhysicalDevice physicalDevice, VkPhysicalDeviceMemoryProperties* pMemoryProperties)
{
    vkGetPhysicalDeviceMemoryProperties_(physicalDevice, pMemoryProperties);
}

static PFN_vkGetPhysicalDeviceProperties vkGetPhysicalDeviceProperties_;
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceProperties(VkPhysicalDevice physicalDevice, VkPhysicalDeviceProperties* pProperties)
{
    vkGetPhysicalDeviceProperties_(physicalDevice, pProperties);
}

static PFN_vkGetPhysicalDeviceQueueFamilyProperties vkGetPhysicalDeviceQueueFamilyProperties_;
VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceQueueFamilyProperties(VkPhysicalDevice physicalDevice, uint32_t* pQueueFamilyPropertyCount, VkQueueFamilyProperties* pQueueFamilyProperties)
{
    vkGetPhysicalDeviceQueueFamilyProperties_(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties);
}

static PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR vkGetPhysicalDeviceSurfaceCapabilitiesKHR_;
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceCapabilitiesKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, VkSurfaceCapabilitiesKHR* pSurfaceCapabilities)
{
    return vkGetPhysicalDeviceSurfaceCapabilitiesKHR_(physicalDevice, surface, pSurfaceCapabilities);
}

static PFN_vkGetPhysicalDeviceSurfaceFormatsKHR vkGetPhysicalDeviceSurfaceFormatsKHR_;
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceFormatsKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, uint32_t* pSurfaceFormatCount, VkSurfaceFormatKHR* pSurfaceFormats)
{
    return vkGetPhysicalDeviceSurfaceFormatsKHR_(physicalDevice, surface, pSurfaceFormatCount, pSurfaceFormats);
}

static PFN_vkGetPhysicalDeviceSurfaceSupportKHR vkGetPhysicalDeviceSurfaceSupportKHR_;
VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceSupportKHR(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, VkSurfaceKHR surface, VkBool32* pSupported)
{
    return vkGetPhysicalDeviceSurfaceSupportKHR_(physicalDevice, queueFamilyIndex, surface, pSupported);
}

static PFN_vkGetSwapchainImagesKHR vkGetSwapchainImagesKHR_;
VKAPI_ATTR VkResult VKAPI_CALL vkGetSwapchainImagesKHR(VkDevice device, VkSwapchainKHR swapchain, uint32_t* pSwapchainImageCount, VkImage* pSwapchainImages)
{
    return vkGetSwapchainImagesKHR_(device, swapchain, pSwapchainImageCount, pSwapchainImages);
}

static PFN_vkMapMemory vkMapMemory_;
VKAPI_ATTR VkResult VKAPI_CALL vkMapMemory(VkDevice device, VkDeviceMemory memory, VkDeviceSize offset, VkDeviceSize size, VkMemoryMapFlags flags, void** ppData)
{
    return vkMapMemory_(device, memory, offset, size, flags, ppData);
}

static PFN_vkQueuePresentKHR vkQueuePresentKHR_;
VKAPI_ATTR VkResult VKAPI_CALL vkQueuePresentKHR(VkQueue queue, const VkPresentInfoKHR* pPresentInfo)
{
    return vkQueuePresentKHR_(queue, pPresentInfo);
}

static PFN_vkQueueSubmit vkQueueSubmit_;
VKAPI_ATTR VkResult VKAPI_CALL vkQueueSubmit(VkQueue queue, uint32_t submitCount, const VkSubmitInfo* pSubmits, VkFence fence)
{
    return vkQueueSubmit_(queue, submitCount, pSubmits, fence);
}

static PFN_vkQueueWaitIdle vkQueueWaitIdle_;
VKAPI_ATTR VkResult VKAPI_CALL vkQueueWaitIdle(VkQueue queue)
{
    return vkQueueWaitIdle_(queue);
}

static PFN_vkResetCommandPool vkResetCommandPool_;
VKAPI_ATTR VkResult VKAPI_CALL vkResetCommandPool(VkDevice device, VkCommandPool commandPool, VkCommandPoolResetFlags flags)
{
    return vkResetCommandPool_(device, commandPool, flags);
}

static PFN_vkResetDescriptorPool vkResetDescriptorPool_;
VKAPI_ATTR VkResult VKAPI_CALL vkResetDescriptorPool(VkDevice device, VkDescriptorPool descriptorPool, VkDescriptorPoolResetFlags flags)
{
    return vkResetDescriptorPool_(device, descriptorPool, flags);
}

static PFN_vkResetFences vkResetFences_;
VKAPI_ATTR VkResult VKAPI_CALL vkResetFences(VkDevice device, uint32_t fenceCount, const VkFence* pFences)
{
    return vkResetFences_(device, fenceCount, pFences);
}

static PFN_vkUpdateDescriptorSets vkUpdateDescriptorSets_;
VKAPI_ATTR void VKAPI_CALL vkUpdateDescriptorSets(VkDevice device, uint32_t descriptorWriteCount, const VkWriteDescriptorSet* pDescriptorWrites, uint32_t descriptorCopyCount, const VkCopyDescriptorSet* pDescriptorCopies)
{
    vkUpdateDescriptorSets_(device, descriptorWriteCount, pDescriptorWrites, descriptorCopyCount, pDescriptorCopies);
}

static PFN_vkWaitForFences vkWaitForFences_;
VKAPI_ATTR VkResult VKAPI_CALL vkWaitForFences(VkDevice device, uint32_t fenceCount, const VkFence* pFences, VkBool32 waitAll, uint64_t timeout)
{
    return vkWaitForFences_(device, fenceCount, pFences, waitAll, timeout);
}

static PFN_vkGetInstanceProcAddr find_;
static PFN_vkGetDeviceProcAddr findInDevice_;

void alpineFindVulkan(PFN_vkGetInstanceProcAddr find)
{
    find_ = find;
    vkCreateInstance_ = (PFN_vkCreateInstance)find(0, "vkCreateInstance");
}

void alpineUseInstance(VkInstance instance)
{
    findInDevice_ = (PFN_vkGetDeviceProcAddr)find_(instance, "vkGetDeviceProcAddr");
    vkCreateDevice_ = (PFN_vkCreateDevice)find_(instance, "vkCreateDevice");
    vkDestroyInstance_ = (PFN_vkDestroyInstance)find_(instance, "vkDestroyInstance");
    vkDestroySurfaceKHR_ = (PFN_vkDestroySurfaceKHR)find_(instance, "vkDestroySurfaceKHR");
    vkEnumeratePhysicalDevices_ = (PFN_vkEnumeratePhysicalDevices)find_(instance, "vkEnumeratePhysicalDevices");
    vkGetPhysicalDeviceFormatProperties_ = (PFN_vkGetPhysicalDeviceFormatProperties)find_(instance, "vkGetPhysicalDeviceFormatProperties");
    vkGetPhysicalDeviceMemoryProperties_ = (PFN_vkGetPhysicalDeviceMemoryProperties)find_(instance, "vkGetPhysicalDeviceMemoryProperties");
    vkGetPhysicalDeviceProperties_ = (PFN_vkGetPhysicalDeviceProperties)find_(instance, "vkGetPhysicalDeviceProperties");
    vkGetPhysicalDeviceQueueFamilyProperties_ = (PFN_vkGetPhysicalDeviceQueueFamilyProperties)find_(instance, "vkGetPhysicalDeviceQueueFamilyProperties");
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR_ = (PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR)find_(instance, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR");
    vkGetPhysicalDeviceSurfaceFormatsKHR_ = (PFN_vkGetPhysicalDeviceSurfaceFormatsKHR)find_(instance, "vkGetPhysicalDeviceSurfaceFormatsKHR");
    vkGetPhysicalDeviceSurfaceSupportKHR_ = (PFN_vkGetPhysicalDeviceSurfaceSupportKHR)find_(instance, "vkGetPhysicalDeviceSurfaceSupportKHR");
}

void alpineUseDevice(VkDevice device)
{
    vkAcquireNextImageKHR_ = (PFN_vkAcquireNextImageKHR)findInDevice_(device, "vkAcquireNextImageKHR");
    vkAllocateCommandBuffers_ = (PFN_vkAllocateCommandBuffers)findInDevice_(device, "vkAllocateCommandBuffers");
    vkAllocateDescriptorSets_ = (PFN_vkAllocateDescriptorSets)findInDevice_(device, "vkAllocateDescriptorSets");
    vkAllocateMemory_ = (PFN_vkAllocateMemory)findInDevice_(device, "vkAllocateMemory");
    vkBeginCommandBuffer_ = (PFN_vkBeginCommandBuffer)findInDevice_(device, "vkBeginCommandBuffer");
    vkBindBufferMemory_ = (PFN_vkBindBufferMemory)findInDevice_(device, "vkBindBufferMemory");
    vkBindImageMemory_ = (PFN_vkBindImageMemory)findInDevice_(device, "vkBindImageMemory");
    vkCmdBeginRenderPass_ = (PFN_vkCmdBeginRenderPass)findInDevice_(device, "vkCmdBeginRenderPass");
    vkCmdBindDescriptorSets_ = (PFN_vkCmdBindDescriptorSets)findInDevice_(device, "vkCmdBindDescriptorSets");
    vkCmdBindPipeline_ = (PFN_vkCmdBindPipeline)findInDevice_(device, "vkCmdBindPipeline");
    vkCmdCopyBufferToImage_ = (PFN_vkCmdCopyBufferToImage)findInDevice_(device, "vkCmdCopyBufferToImage");
    vkCmdCopyImageToBuffer_ = (PFN_vkCmdCopyImageToBuffer)findInDevice_(device, "vkCmdCopyImageToBuffer");
    vkCmdDraw_ = (PFN_vkCmdDraw)findInDevice_(device, "vkCmdDraw");
    vkCmdEndRenderPass_ = (PFN_vkCmdEndRenderPass)findInDevice_(device, "vkCmdEndRenderPass");
    vkCmdPipelineBarrier_ = (PFN_vkCmdPipelineBarrier)findInDevice_(device, "vkCmdPipelineBarrier");
    vkCmdSetScissor_ = (PFN_vkCmdSetScissor)findInDevice_(device, "vkCmdSetScissor");
    vkCmdSetViewport_ = (PFN_vkCmdSetViewport)findInDevice_(device, "vkCmdSetViewport");
    vkCreateBuffer_ = (PFN_vkCreateBuffer)findInDevice_(device, "vkCreateBuffer");
    vkCreateCommandPool_ = (PFN_vkCreateCommandPool)findInDevice_(device, "vkCreateCommandPool");
    vkCreateDescriptorPool_ = (PFN_vkCreateDescriptorPool)findInDevice_(device, "vkCreateDescriptorPool");
    vkCreateDescriptorSetLayout_ = (PFN_vkCreateDescriptorSetLayout)findInDevice_(device, "vkCreateDescriptorSetLayout");
    vkCreateFence_ = (PFN_vkCreateFence)findInDevice_(device, "vkCreateFence");
    vkCreateFramebuffer_ = (PFN_vkCreateFramebuffer)findInDevice_(device, "vkCreateFramebuffer");
    vkCreateGraphicsPipelines_ = (PFN_vkCreateGraphicsPipelines)findInDevice_(device, "vkCreateGraphicsPipelines");
    vkCreateImage_ = (PFN_vkCreateImage)findInDevice_(device, "vkCreateImage");
    vkCreateImageView_ = (PFN_vkCreateImageView)findInDevice_(device, "vkCreateImageView");
    vkCreatePipelineLayout_ = (PFN_vkCreatePipelineLayout)findInDevice_(device, "vkCreatePipelineLayout");
    vkCreateRenderPass_ = (PFN_vkCreateRenderPass)findInDevice_(device, "vkCreateRenderPass");
    vkCreateSampler_ = (PFN_vkCreateSampler)findInDevice_(device, "vkCreateSampler");
    vkCreateSemaphore_ = (PFN_vkCreateSemaphore)findInDevice_(device, "vkCreateSemaphore");
    vkCreateShaderModule_ = (PFN_vkCreateShaderModule)findInDevice_(device, "vkCreateShaderModule");
    vkCreateSwapchainKHR_ = (PFN_vkCreateSwapchainKHR)findInDevice_(device, "vkCreateSwapchainKHR");
    vkDestroyBuffer_ = (PFN_vkDestroyBuffer)findInDevice_(device, "vkDestroyBuffer");
    vkDestroyCommandPool_ = (PFN_vkDestroyCommandPool)findInDevice_(device, "vkDestroyCommandPool");
    vkDestroyDescriptorPool_ = (PFN_vkDestroyDescriptorPool)findInDevice_(device, "vkDestroyDescriptorPool");
    vkDestroyDescriptorSetLayout_ = (PFN_vkDestroyDescriptorSetLayout)findInDevice_(device, "vkDestroyDescriptorSetLayout");
    vkDestroyDevice_ = (PFN_vkDestroyDevice)findInDevice_(device, "vkDestroyDevice");
    vkDestroyFence_ = (PFN_vkDestroyFence)findInDevice_(device, "vkDestroyFence");
    vkDestroyFramebuffer_ = (PFN_vkDestroyFramebuffer)findInDevice_(device, "vkDestroyFramebuffer");
    vkDestroyImage_ = (PFN_vkDestroyImage)findInDevice_(device, "vkDestroyImage");
    vkDestroyImageView_ = (PFN_vkDestroyImageView)findInDevice_(device, "vkDestroyImageView");
    vkDestroyPipeline_ = (PFN_vkDestroyPipeline)findInDevice_(device, "vkDestroyPipeline");
    vkDestroyPipelineLayout_ = (PFN_vkDestroyPipelineLayout)findInDevice_(device, "vkDestroyPipelineLayout");
    vkDestroyRenderPass_ = (PFN_vkDestroyRenderPass)findInDevice_(device, "vkDestroyRenderPass");
    vkDestroySampler_ = (PFN_vkDestroySampler)findInDevice_(device, "vkDestroySampler");
    vkDestroySemaphore_ = (PFN_vkDestroySemaphore)findInDevice_(device, "vkDestroySemaphore");
    vkDestroyShaderModule_ = (PFN_vkDestroyShaderModule)findInDevice_(device, "vkDestroyShaderModule");
    vkDestroySwapchainKHR_ = (PFN_vkDestroySwapchainKHR)findInDevice_(device, "vkDestroySwapchainKHR");
    vkDeviceWaitIdle_ = (PFN_vkDeviceWaitIdle)findInDevice_(device, "vkDeviceWaitIdle");
    vkEndCommandBuffer_ = (PFN_vkEndCommandBuffer)findInDevice_(device, "vkEndCommandBuffer");
    vkFreeCommandBuffers_ = (PFN_vkFreeCommandBuffers)findInDevice_(device, "vkFreeCommandBuffers");
    vkFreeMemory_ = (PFN_vkFreeMemory)findInDevice_(device, "vkFreeMemory");
    vkGetBufferMemoryRequirements_ = (PFN_vkGetBufferMemoryRequirements)findInDevice_(device, "vkGetBufferMemoryRequirements");
    vkGetDeviceQueue_ = (PFN_vkGetDeviceQueue)findInDevice_(device, "vkGetDeviceQueue");
    vkGetImageMemoryRequirements_ = (PFN_vkGetImageMemoryRequirements)findInDevice_(device, "vkGetImageMemoryRequirements");
    vkGetSwapchainImagesKHR_ = (PFN_vkGetSwapchainImagesKHR)findInDevice_(device, "vkGetSwapchainImagesKHR");
    vkMapMemory_ = (PFN_vkMapMemory)findInDevice_(device, "vkMapMemory");
    vkQueuePresentKHR_ = (PFN_vkQueuePresentKHR)findInDevice_(device, "vkQueuePresentKHR");
    vkQueueSubmit_ = (PFN_vkQueueSubmit)findInDevice_(device, "vkQueueSubmit");
    vkQueueWaitIdle_ = (PFN_vkQueueWaitIdle)findInDevice_(device, "vkQueueWaitIdle");
    vkResetCommandPool_ = (PFN_vkResetCommandPool)findInDevice_(device, "vkResetCommandPool");
    vkResetDescriptorPool_ = (PFN_vkResetDescriptorPool)findInDevice_(device, "vkResetDescriptorPool");
    vkResetFences_ = (PFN_vkResetFences)findInDevice_(device, "vkResetFences");
    vkUpdateDescriptorSets_ = (PFN_vkUpdateDescriptorSets)findInDevice_(device, "vkUpdateDescriptorSets");
    vkWaitForFences_ = (PFN_vkWaitForFences)findInDevice_(device, "vkWaitForFences");
}
