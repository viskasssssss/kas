#include "kpch.hh"
#include "Kas/Graphics/Vulkan/VulkanSurface.hh"

#include "Kas/Core/Application.hh"

namespace kas::vulkan {

    Surface::Surface(Instance& instance)
        : m_instance(instance) {
        #ifdef _WIN32
            HINSTANCE h_instance = GetModuleHandle(NULL);
            HWND hwnd = static_cast<HWND>(Application::get().get_window().get_native_handle());

            VkWin32SurfaceCreateInfoKHR surface_info{};
            surface_info.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
            surface_info.hwnd = hwnd;
            surface_info.hinstance = h_instance;

            if (vkCreateWin32SurfaceKHR(instance.raw(), &surface_info, nullptr, &m_surface) != VK_SUCCESS) {
                KAS_CORE_ASSERT(false, "(Vulkan) Win32 surface creation failed");
                return;
            }

        #endif
    }

    Surface::~Surface() {
        vkDestroySurfaceKHR(m_instance.raw(), m_surface, nullptr);
    }
}