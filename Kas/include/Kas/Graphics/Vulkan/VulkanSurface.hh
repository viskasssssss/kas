#pragma once

#include "Kas/Graphics/Vulkan/VulkanInstance.hh"

#ifdef _WIN32
    #ifndef VK_USE_PLATFORM_WIN32_KHR
        #define VK_USE_PLATFORM_WIN32_KHR
    #endif
    #include <windows.h>
#endif

#include <vulkan/vulkan.h>

namespace kas::vulkan {
    
    class Surface {
    public:
        Surface(Instance& instance);
        ~Surface();

        VkSurfaceKHR raw() const { return m_surface; }

        static Scope<Surface> create(Instance& instance) {
            return create_scope<Surface>(instance);
        }
    private:
        VkSurfaceKHR m_surface;
        Instance& m_instance;
    };

}