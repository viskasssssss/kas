#pragma once

#include "Kas/Graphics/API.hh"
#include "Kas/Graphics/Shader.hh"
#include "Kas/Graphics/Vulkan/VulkanInstance.hh"
#include "Kas/Graphics/Vulkan/VulkanSurface.hh"
#include "Kas/Graphics/Vulkan/VulkanDevice.hh"
#include "Kas/Graphics/Vulkan/VulkanSwapChain.hh"

#include <array>

namespace kas {

    class VulkanCommandList;

	class VulkanGraphicsAPI : public GraphicsAPI
	{
    public:
        VulkanGraphicsAPI();
        ~VulkanGraphicsAPI();

		virtual void init() override;

		virtual Ref<Texture2D> create_texture_2d(const std::string& filepath) override;
		virtual Ref<UniformBuffer> create_uniform_buffer(uint32_t size) override;
        virtual Ref<VertexBuffer> create_vertex_buffer(uint64_t size) override;
		virtual Ref<VertexBuffer> create_vertex_buffer(float* vertices, uint64_t size) override;
		virtual Ref<IndexBuffer> create_index_buffer(uint32_t* indices, uint64_t count) override;
        virtual Ref<Shader> create_shader(const std::string& filepath, BufferLayout buffer_layout, BindingLayout binding_layout) override;

        virtual Ref<CommandList> get_command_list() const override;
		virtual void begin_render_pass() override;
		virtual void end_render_pass() override;

        virtual void resize(uint32_t width, uint32_t height) override;

        inline vulkan::Device& get_device() const { return *m_logical_device; }
        inline vulkan::SwapChain& get_swap_chain() const { return *m_swap_chain; }
        inline uint32_t get_image_index() const { return m_image_index; }
    private:
        bool recreate_swapchain();
    private:
        static constexpr uint32_t MAX_FRAMES_IN_FLIGHT = 2;

        struct FrameResources
        {
            VkSemaphore image_available_semaphore = VK_NULL_HANDLE;

            ::nvrhi::EventQueryHandle completion_query;

            bool in_flight = false;
        };

        std::array<FrameResources, MAX_FRAMES_IN_FLIGHT> m_frames{};

        uint32_t m_current_frame = 0;

        Scope<vulkan::Instance> m_instance = nullptr;
        Scope<vulkan::Surface> m_surface = nullptr;
        VkPhysicalDevice m_physical_device = nullptr;
        Scope<vulkan::Device> m_logical_device = nullptr;
        Scope<vulkan::SwapChain> m_swap_chain = nullptr;
        Ref<VulkanCommandList> m_command_list = nullptr;

        uint32_t m_image_index = 0;

        uint32_t m_width = 1280;
        uint32_t m_height = 720;

        bool m_swapchain_dirty = false;
    };

}
