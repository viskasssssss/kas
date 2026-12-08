#pragma once

#include "Kas/Core/Defines.hh"

#include "Kas/Graphics/Vulkan/VulkanSurface.hh"

#include <vulkan/vulkan.h>
#include <nvrhi/vulkan.h>
#include <nvrhi/utils.h>

namespace kas::vulkan {

    class Device {
    public:
        Device(VkPhysicalDevice physical_device, Surface& surface, Instance& instance);
        ~Device();

        ::nvrhi::vulkan::DeviceHandle nvrhi() const { return m_nvrhi_device; }
        VkDevice raw() const { return m_device; }

        VkQueue get_present_queue() const { return m_present_queue; }
        VkQueue get_graphics_queue() const { return m_graphics_queue; }

        static Scope<Device> create(VkPhysicalDevice physical_device, Surface& surface, Instance& instance) {
            return create_scope<Device>(physical_device, surface, instance);
        }
    private:
        VkDevice m_device;
        VkQueue m_graphics_queue;
        VkQueue m_present_queue;

        ::nvrhi::vulkan::DeviceHandle m_nvrhi_device;
    };

    VkPhysicalDevice choose_physical_device(Instance& instance, Surface& surface);
}
