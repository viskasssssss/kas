#include "kpch.hh"

// not sure what these macros do, but they're required for nvrhi to work properly
#define VULKAN_HPP_DISPATCH_LOADER_DYNAMIC 1
#include <vulkan/vulkan.hpp>

VULKAN_HPP_DEFAULT_DISPATCH_LOADER_DYNAMIC_STORAGE
//

#include "Kas/Graphics/Vulkan/VulkanDevice.hh"
#include "Kas/Graphics/Vulkan/VulkanUtils.hh"

#include "Kas/Graphics/NVRHI/NVRHISys.hh"

#include <nvrhi/vulkan.h>
#include <map>
#include <set>

namespace kas::vulkan {

    namespace utils {

        static int rate_device_suitability(VkPhysicalDevice device, Surface& surface) {
            VkPhysicalDeviceProperties device_properties;
            VkPhysicalDeviceFeatures device_features;
            vkGetPhysicalDeviceProperties(device, &device_properties);
            vkGetPhysicalDeviceFeatures(device, &device_features);

            QueueFamilyIndices indices = find_queue_families(device, surface);

            bool extensions_supported = check_device_extension_support(device);

            bool swap_chain_adequate = false;
            if (extensions_supported) {
                SwapChainSupportDetails swap_chain_support = utils::query_swap_chain_support(device, surface);
                swap_chain_adequate = !swap_chain_support.formats.empty() && !swap_chain_support.present_modes.empty();
            }

            if (!device_features.geometryShader ||
                !indices.is_complete() ||
                !extensions_supported ||
                !swap_chain_adequate)
            {
                return 0;
            }

            int score = 0;

            if (device_properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
                score += 1000;
            }

            score += device_properties.limits.maxImageDimension2D;

            KAS_CORE_TRACE("(Vulkan) Device \"{}\" | Score {}", device_properties.deviceName, score);

            return score;
        }
    }

    Device::Device(VkPhysicalDevice physical_device, Surface& surface, Instance& instance) {
        utils::QueueFamilyIndices indices = utils::find_queue_families(physical_device, surface);
        kas::nvrhi::NvrhiMessageCallback message_callback;

        std::vector<VkDeviceQueueCreateInfo> queue_create_infos;
        std::set<uint32_t> unique_queue_families = {
            indices.graphics_family.value(),
            indices.present_family.value()
        };

        float queue_priority = 1.0f;
        for (uint32_t queue_family : unique_queue_families) {
            VkDeviceQueueCreateInfo queue_create_info{};
            queue_create_info.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            queue_create_info.queueFamilyIndex = queue_family;
            queue_create_info.queueCount = 1;
            queue_create_info.pQueuePriorities = &queue_priority;
            queue_create_infos.push_back(queue_create_info);
        }

        VkPhysicalDeviceVulkan11Features features11{};
        features11.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES;
        features11.shaderDrawParameters = VK_TRUE;

        VkPhysicalDeviceVulkan12Features features12{};
        features12.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;
        features12.timelineSemaphore = VK_TRUE;
        features12.pNext = &features11;

        VkPhysicalDeviceVulkan13Features features13{};
        features13.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;
        features13.dynamicRendering = VK_TRUE;
        features13.synchronization2 = VK_TRUE;
        features13.pNext = &features12;

        VkDeviceCreateInfo create_info{};
        create_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        create_info.pNext = &features13;
        create_info.queueCreateInfoCount = static_cast<uint32_t>(queue_create_infos.size());
        create_info.pQueueCreateInfos = queue_create_infos.data();

        create_info.enabledExtensionCount = static_cast<uint32_t>(utils::device_extensions.size());
        create_info.ppEnabledExtensionNames = utils::device_extensions.data();

        if (utils::enable_validation_layers) {
            create_info.enabledLayerCount = static_cast<uint32_t>(utils::validation_layers.size());
            create_info.ppEnabledLayerNames = utils::validation_layers.data();
        } else {
            create_info.enabledLayerCount = 0;
        }

        if (vkCreateDevice(physical_device, &create_info, nullptr, &m_device) != VK_SUCCESS) {
            KAS_CORE_ASSERT(false, "(Vulkan) Logical device creation failed");
        }

        vkGetDeviceQueue(m_device, indices.graphics_family.value(), 0, &m_graphics_queue);
        vkGetDeviceQueue(m_device, indices.present_family.value(), 0, &m_present_queue);

        VULKAN_HPP_DEFAULT_DISPATCHER.init(vkGetInstanceProcAddr);
        VULKAN_HPP_DEFAULT_DISPATCHER.init(vk::Instance(instance.raw()));
        VULKAN_HPP_DEFAULT_DISPATCHER.init(vk::Device(m_device));

        // create nvrhi device
        ::nvrhi::vulkan::DeviceDesc device_desc;
        device_desc.errorCB = &message_callback;
        device_desc.instance = instance.raw();
        device_desc.physicalDevice = physical_device;
        device_desc.device = m_device;
        device_desc.graphicsQueue = m_graphics_queue;
        device_desc.graphicsQueueIndex = indices.graphics_family.value();
        device_desc.deviceExtensions = const_cast<const char**>(utils::device_extensions.data());
        device_desc.numDeviceExtensions = utils::device_extensions.size();

        m_nvrhi_device = ::nvrhi::vulkan::createDevice(device_desc);
    }

    Device::~Device() {
        vkDeviceWaitIdle(m_device);

        m_nvrhi_device.Reset();

        vkDestroyDevice(m_device, nullptr);
    }

    VkPhysicalDevice choose_physical_device(Instance& instance, Surface& surface) {
        VkPhysicalDevice physical_device = VK_NULL_HANDLE;
        VkInstance raw_instance = instance.raw();
        if (raw_instance == nullptr) {
            KAS_CORE_ASSERT(false, "(Vulkan) Instance is null");
            return nullptr;
        }

        uint32_t device_count = 0;
        vkEnumeratePhysicalDevices(raw_instance, &device_count, nullptr);

        if (device_count == 0) {
            KAS_CORE_ASSERT("(Vulkan) Failed to find GPUs with Vulkan support");
            return nullptr;
        }

        std::vector<VkPhysicalDevice> devices(device_count);
        vkEnumeratePhysicalDevices(raw_instance, &device_count, devices.data());

        std::multimap<int, VkPhysicalDevice> candidates;

        for (const auto& device : devices) {
            int score = utils::rate_device_suitability(device, surface);
            candidates.insert(std::make_pair(score, device));
        }

        if (candidates.rbegin()->first > 0) {
            physical_device = candidates.rbegin()->second;
        } else {
            KAS_CORE_ASSERT("(Vulkan) Failed to find a suitable GPU");
            return nullptr;
        }

        VkPhysicalDeviceProperties device_properties{};
        vkGetPhysicalDeviceProperties(physical_device, &device_properties);

        KAS_CORE_TRACE("(Vulkan) Selected physical device: \"{}\"", device_properties.deviceName);

        return physical_device;
    }
}
