#pragma once

#include "Kas/Graphics/Vulkan/VulkanSurface.hh"
#include "Kas/Graphics/Vulkan/VulkanDevice.hh"

#include <vector>
#include <vulkan/vulkan.h>
#include <nvrhi/vulkan.h>

namespace kas::vulkan {
    class SwapChain {
    public:
        SwapChain(const SwapChain&) = delete;
        SwapChain& operator=(const SwapChain&) = delete;

        SwapChain(SwapChain&&) = delete;
        SwapChain& operator=(SwapChain&&) = delete;

        SwapChain(
            VkPhysicalDevice physical_device,
            Device& device,
            Surface& surface,
            VkExtent2D requested_extent
        );
        ~SwapChain();

        VkExtent2D extent() const { return m_swap_chain_extent; }
        std::vector<::nvrhi::FramebufferHandle> get_framebuffers() const { return m_swap_chain_framebuffers; }
        VkSemaphore get_render_finished_semaphore(uint32_t image_index) const
        {
            return m_render_finished_semaphores.at(image_index);
        }

        VkSwapchainKHR raw() const { return m_swap_chain; }

        static Scope<SwapChain> create(
            VkPhysicalDevice physical_device,
            Device& device,
            Surface& surface,
            VkExtent2D requested_extent
        ) {
            return create_scope<SwapChain>(
                physical_device,
                device,
                surface,
                requested_extent
            );
        }
    private:
        VkSwapchainKHR m_swap_chain;
        std::vector<VkImage> m_swap_chain_images;
        VkFormat m_swap_chain_image_format;
        VkExtent2D m_swap_chain_extent;

        std::vector<VkSemaphore> m_render_finished_semaphores;
        Device& m_device;

        std::vector<::nvrhi::TextureHandle> m_swap_chain_textures;
        std::vector<::nvrhi::FramebufferHandle> m_swap_chain_framebuffers;
    };
}