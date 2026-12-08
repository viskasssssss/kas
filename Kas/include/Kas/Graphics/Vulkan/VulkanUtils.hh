#pragma once

#include "Kas/Core/Defines.hh"

#include "Kas/Graphics/Vulkan/VulkanSurface.hh"

#include <vulkan/vulkan.h>
#include <nvrhi/vulkan.h>
#include <map>
#include <set>

namespace kas::vulkan::utils {
    struct SwapChainSupportDetails {
        VkSurfaceCapabilitiesKHR capabilities;
        std::vector<VkSurfaceFormatKHR> formats;
        std::vector<VkPresentModeKHR> present_modes;
    };

    struct QueueFamilyIndices {
        std::optional<uint32_t> graphics_family;
        std::optional<uint32_t> present_family;

        inline bool is_complete() {
            return graphics_family.has_value() && present_family.has_value();
        }
    };

    const std::vector<const char*> validation_layers = {
        "VK_LAYER_KHRONOS_validation"
    };

    const std::vector<const char*> device_extensions = {
        VK_KHR_SWAPCHAIN_EXTENSION_NAME
    };

    #ifdef KAS_DEBUG
        const bool enable_validation_layers = true;
    #else
        const bool enable_validation_layers = false;
    #endif

    ::nvrhi::Format convert_vk_format_to_nvrhi(VkFormat format);

    VKAPI_ATTR VkBool32 VKAPI_CALL debug_callback(
        VkDebugUtilsMessageSeverityFlagBitsEXT message_severity,
        VkDebugUtilsMessageTypeFlagsEXT message_type,
        const VkDebugUtilsMessengerCallbackDataEXT* p_callback_data,
        void* p_user_data
    );

    VkResult create_debug_utils_messenger_ext(
        VkInstance instance, 
        const VkDebugUtilsMessengerCreateInfoEXT* p_create_info, 
        const VkAllocationCallbacks* p_allocator, 
        VkDebugUtilsMessengerEXT* p_debug_messenger
    );

    void destroy_debug_utils_messenger_ext(
        VkInstance instance, 
        VkDebugUtilsMessengerEXT debug_messenger, 
        const VkAllocationCallbacks* p_allocator
    );

    void populate_debug_messenger_create_info(VkDebugUtilsMessengerCreateInfoEXT& create_info);

    bool check_validation_layer_support();

    std::vector<const char*> get_required_extensions();
    bool check_device_extension_support(VkPhysicalDevice device);

    SwapChainSupportDetails query_swap_chain_support(VkPhysicalDevice device, Surface& surface);

    QueueFamilyIndices find_queue_families(VkPhysicalDevice device, Surface& surface);

}