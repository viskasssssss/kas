#include "kpch.hh"
#include "Kas/Graphics/Vulkan/VulkanSwapChain.hh"
#include "Kas/Graphics/Vulkan/VulkanUtils.hh"

#include "Kas/Core/Application.hh"

#include <vulkan/vulkan.h>

namespace kas::vulkan {
    namespace utils {
        VkSurfaceFormatKHR choose_swap_surface_format(const std::vector<VkSurfaceFormatKHR>& available_formats) {
            for (const auto& available_format : available_formats) {
                if (available_format.format == VK_FORMAT_B8G8R8A8_SRGB && 
                    available_format.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR
                ) {
                    return available_format;
                }
            }

            return available_formats[0];
        }

        VkPresentModeKHR choose_swap_present_mode(const std::vector<VkPresentModeKHR>& available_present_modes) {
            for (const auto& available_present_mode : available_present_modes) {
                if (available_present_mode == VK_PRESENT_MODE_MAILBOX_KHR) {
                    return available_present_mode;
                }
            }

            return VK_PRESENT_MODE_FIFO_KHR;
        }

        VkExtent2D choose_swap_extent(const VkSurfaceCapabilitiesKHR& capabilities) {
            if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max()) {
                return capabilities.currentExtent;
            }

            VkExtent2D actual_extent = { 1280, 720 }; // fallback

            #ifdef _WIN32
                HWND hwnd = static_cast<HWND>(Application::get().get_window().get_native_handle());
                RECT area{};
                if (GetClientRect(hwnd, &area)) {
                    actual_extent = {
                        static_cast<uint32_t>(area.right),
                        static_cast<uint32_t>(area.bottom)
                    };
                } else {
                    KAS_CORE_ASSERT(false, "(Vulkan) Can't choose swap chain extent");
                }
            #else
                #error Unsupported platform
            #endif

            actual_extent.width = std::clamp(actual_extent.width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
            actual_extent.height = std::clamp(actual_extent.height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height);

            return actual_extent;
        }
    }

    SwapChain::SwapChain(VkPhysicalDevice physical_device, Device& device, Surface& surface)
        : m_device(device) {
        utils::SwapChainSupportDetails swap_chain_support = utils::query_swap_chain_support(physical_device, surface);

        VkSurfaceFormatKHR surface_format = utils::choose_swap_surface_format(swap_chain_support.formats);
        VkPresentModeKHR present_mode = utils::choose_swap_present_mode(swap_chain_support.present_modes);
        VkExtent2D extent = utils::choose_swap_extent(swap_chain_support.capabilities);

        uint32_t image_count = swap_chain_support.capabilities.minImageCount + 1;

        if (swap_chain_support.capabilities.maxImageCount > 0 && image_count > swap_chain_support.capabilities.maxImageCount) {
            image_count = swap_chain_support.capabilities.maxImageCount;
        }

        VkSwapchainCreateInfoKHR create_info{};
        create_info.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        create_info.surface = surface.raw();
        create_info.minImageCount = image_count;
        create_info.imageFormat = surface_format.format;
        create_info.imageColorSpace = surface_format.colorSpace;
        create_info.imageExtent = extent;
        create_info.imageArrayLayers = 1;

        const auto supported =
            swap_chain_support.capabilities.supportedUsageFlags;

        create_info.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

        if (supported & VK_IMAGE_USAGE_TRANSFER_DST_BIT)
        {
            create_info.imageUsage |= VK_IMAGE_USAGE_TRANSFER_DST_BIT;
        }

        if (supported & VK_IMAGE_USAGE_TRANSFER_SRC_BIT)
        {
            create_info.imageUsage |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
        }

        utils::QueueFamilyIndices indices = utils::find_queue_families(physical_device, surface);
        uint32_t queueFamilyIndices[] = {indices.graphics_family.value(), indices.present_family.value()};

        if (indices.graphics_family != indices.present_family) {
            create_info.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
            create_info.queueFamilyIndexCount = 2;
            create_info.pQueueFamilyIndices = queueFamilyIndices;
        } else {
            create_info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
            create_info.queueFamilyIndexCount = 0;
            create_info.pQueueFamilyIndices = nullptr;
        }

        create_info.preTransform = swap_chain_support.capabilities.currentTransform;
        create_info.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
        create_info.presentMode = present_mode;
        create_info.clipped = VK_TRUE;

        create_info.oldSwapchain = VK_NULL_HANDLE;

        if (vkCreateSwapchainKHR(device.raw(), &create_info, nullptr, &m_swap_chain) != VK_SUCCESS) {
            KAS_CORE_ASSERT("(Vulkan) Swap chain creation failed");
            return;
        }

        vkGetSwapchainImagesKHR(device.raw(), m_swap_chain, &image_count, nullptr);
        m_swap_chain_images.resize(image_count);
        vkGetSwapchainImagesKHR(device.raw(), m_swap_chain, &image_count, m_swap_chain_images.data());

        m_swap_chain_image_format = surface_format.format;
        m_swap_chain_extent = extent;

        // create semaphores
        VkSemaphoreCreateInfo semaphore_info{};
        semaphore_info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

        m_render_finished_semaphores.resize(image_count);

        for (auto& semaphore : m_render_finished_semaphores)
        {
            if (vkCreateSemaphore(
                m_device.raw(),
                &semaphore_info,
                nullptr,
                &semaphore
            ) != VK_SUCCESS)
            {
                KAS_CORE_ASSERT(false, "Render finished semaphore creation failed");
                return;
            }
        }

        // convert m_swap_chain_images into nvrhi formats
        for (size_t i = 0; i < m_swap_chain_images.size(); ++i) {
            nvrhi::TextureDesc texDesc;
            texDesc.width = m_swap_chain_extent.width;
            texDesc.height = m_swap_chain_extent.height;
            texDesc.arraySize = 1;
            texDesc.mipLevels = 1;
            texDesc.format = utils::convert_vk_format_to_nvrhi(surface_format.format);
            texDesc.debugName = "SwapchainImage";
            texDesc.isRenderTarget = true;
            texDesc.initialState = nvrhi::ResourceStates::Present;
            texDesc.keepInitialState = true;

            nvrhi::TextureHandle tex = m_device.nvrhi()->createHandleForNativeTexture(
                nvrhi::ObjectTypes::VK_Image,
                nvrhi::Object(m_swap_chain_images[i]),
                texDesc
            );
            m_swap_chain_textures.push_back(tex);

            nvrhi::FramebufferDesc fbDesc;
            fbDesc.addColorAttachment(tex);
            m_swap_chain_framebuffers.push_back(m_device.nvrhi()->createFramebuffer(fbDesc));
        }
    }

    SwapChain::~SwapChain()
    {
        vkDeviceWaitIdle(m_device.raw());

        m_swap_chain_framebuffers.clear();

        m_swap_chain_textures.clear();

        m_device.nvrhi()->runGarbageCollection();

        for (VkSemaphore semaphore : m_render_finished_semaphores)
        {
            if (semaphore != VK_NULL_HANDLE)
            {
                vkDestroySemaphore(
                    m_device.raw(),
                    semaphore,
                    nullptr
                );
            }
        }

        if (m_swap_chain != VK_NULL_HANDLE)
        {
            vkDestroySwapchainKHR(
                m_device.raw(),
                m_swap_chain,
                nullptr
            );
        }
    }
}