#include "SDL3/SDL_video.h"
#include "kpch.hh"
#include "Kas/Graphics/Vulkan/VulkanSurface.hh"

#include "Kas/Core/Application.hh"

#if defined(KAS_PLATFORM_LINUX)
#include <SDL3/SDL_vulkan.h>

#endif

namespace kas::vulkan {

    Surface::Surface(Instance& instance)
        : m_instance(instance) {
        #if defined(_WIN32)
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
        #elif defined(KAS_PLATFORM_LINUX)
            SDL_Window* window = static_cast<SDL_Window*>(Application::get().get_window().get_native_handle());
            if (!SDL_Vulkan_CreateSurface(window, instance.raw(), NULL, &m_surface)) {
                KAS_CORE_ASSERT(false, "(Vulkan) SDL3 surface creation failed: {}", SDL_GetError());
                return;
            }
        #endif
    }

    Surface::~Surface() {
        vkDestroySurfaceKHR(m_instance.raw(), m_surface, nullptr);
    }
}
