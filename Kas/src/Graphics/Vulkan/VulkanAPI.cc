#include "Kas/Graphics/Buffer.hh"
#include "kpch.hh"
#include "Kas/Graphics/Vulkan/VulkanAPI.hh"

#include "Kas/Graphics/Vulkan/VulkanCommandList.hh"

namespace kas {

    VulkanGraphicsAPI::VulkanGraphicsAPI() {
        init();
    }

    VulkanGraphicsAPI::~VulkanGraphicsAPI() {
        m_logical_device->nvrhi()->waitForIdle();

        for (FrameResources& frame : m_frames)
        {
            frame.completion_query = nullptr;

            if (frame.image_available_semaphore != VK_NULL_HANDLE)
            {
                vkDestroySemaphore(
                    m_logical_device->raw(),
                    frame.image_available_semaphore,
                    nullptr
                );

                frame.image_available_semaphore = VK_NULL_HANDLE;
            }
        }
    }

    void VulkanGraphicsAPI::init() {
        m_instance = vulkan::Instance::create("Unknown");
        KAS_CORE_INFO("(Vulkan) Instance creation done");
        m_surface = vulkan::Surface::create(*m_instance);
        KAS_CORE_INFO("(Vulkan) Surface creation done");
        m_physical_device = vulkan::choose_physical_device(*m_instance, *m_surface);
        KAS_CORE_INFO("(Vulkan) Physical device selection done");
        m_logical_device = vulkan::Device::create(m_physical_device, *m_surface, *m_instance);
        KAS_CORE_INFO("(Vulkan) Logical device creation done");
        m_swap_chain = vulkan::SwapChain::create(
            m_physical_device, *m_logical_device, *m_surface,
            VkExtent2D { m_width, m_height }
        );
        KAS_CORE_INFO("(Vulkan) Swap chain creation done");
        m_command_list = VulkanCommandList::create(m_logical_device->nvrhi(), *this);
        KAS_CORE_INFO("(Vulkan) Command list creation done");

        VkSemaphoreCreateInfo semaphore_info{
            VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO
        };

        for (FrameResources& frame : m_frames)
        {
            VkResult result = vkCreateSemaphore(
                m_logical_device->raw(),
                &semaphore_info,
                nullptr,
                &frame.image_available_semaphore
            );

            if (result != VK_SUCCESS)
                throw std::runtime_error(
                    "Failed to create image-available semaphore"
                );

            frame.completion_query =
                m_logical_device->nvrhi()->createEventQuery();

            if (!frame.completion_query)
                throw std::runtime_error(
                    "Failed to create frame completion query"
                );
        }
    }

    Ref<Texture2D> VulkanGraphicsAPI::create_texture_2d(const std::string& filepath) {
        return Texture2D::create(*this, filepath);
    }

    Ref<UniformBuffer> VulkanGraphicsAPI::create_uniform_buffer(uint32_t size) {
        return UniformBuffer::create(*this, size);
    }

    Ref<VertexBuffer> VulkanGraphicsAPI::create_vertex_buffer(uint64_t size) {
        return VertexBuffer::create(*this, size);
    }

	Ref<VertexBuffer> VulkanGraphicsAPI::create_vertex_buffer(float* vertices, uint64_t size) {
        return VertexBuffer::create(*this, vertices, size);
    }

	Ref<IndexBuffer> VulkanGraphicsAPI::create_index_buffer(uint32_t* indices, uint64_t count) {
        return IndexBuffer::create(*this, indices, count);
    }

    Ref<Shader> VulkanGraphicsAPI::create_shader(const std::string& filepath, BufferLayout buffer_layout, BindingLayout binding_layout) {
        return Shader::create(*this, filepath, buffer_layout, binding_layout);
    }

    Ref<CommandList> VulkanGraphicsAPI::get_command_list() const {
        return m_command_list;
    }

	void VulkanGraphicsAPI::begin_render_pass() {
        if (m_swapchain_dirty)
        {
            if (!recreate_swapchain())
                return;
        }

        FrameResources& frame = m_frames[m_current_frame];

        if (frame.in_flight)
        {
            m_logical_device->nvrhi()->waitEventQuery(
                frame.completion_query
            );

            m_logical_device->nvrhi()->resetEventQuery(
                frame.completion_query
            );

            frame.in_flight = false;
        }

        VkResult result = vkAcquireNextImageKHR(
            m_logical_device->raw(),
            m_swap_chain->raw(),
            UINT64_MAX,
            frame.image_available_semaphore,
            VK_NULL_HANDLE,
            &m_image_index
        );

        if (result == VK_ERROR_OUT_OF_DATE_KHR)
        {
            m_swapchain_dirty = true;
            return;
        }

        if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
        {
            KAS_CORE_ASSERT(false, "Failed to acquire swapchain image");
            return;
        }

        m_command_list->open();
    }

	void VulkanGraphicsAPI::end_render_pass() {
        m_command_list->close();

        FrameResources& frame = m_frames[m_current_frame];

        const uint32_t image_index = m_image_index;

        const VkSemaphore image_available =
            frame.image_available_semaphore;

        const VkSemaphore render_finished =
            m_swap_chain->get_render_finished_semaphore(image_index);

        // Wait until the swapchain image is available.
        m_logical_device->nvrhi()->queueWaitForSemaphore(
            nvrhi::CommandQueue::Graphics,
            image_available,
            0
        );

        // Signal exactly once after rendering.
        m_logical_device->nvrhi()->queueSignalSemaphore(
            nvrhi::CommandQueue::Graphics,
            render_finished,
            0
        );

        // Submit rendering.
        m_logical_device->nvrhi()->executeCommandList(
            m_command_list->raw()
        );

        // Track GPU completion.
        m_logical_device->nvrhi()->setEventQuery(
            frame.completion_query,
            nvrhi::CommandQueue::Graphics
        );

        frame.in_flight = true;

        // Present.
        VkSwapchainKHR raw_swap_chain = m_swap_chain->raw();

        VkPresentInfoKHR present_info{};
        present_info.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        present_info.waitSemaphoreCount = 1;
        present_info.pWaitSemaphores = &render_finished;
        present_info.swapchainCount = 1;
        present_info.pSwapchains = &raw_swap_chain;
        present_info.pImageIndices = &image_index;

        vkQueuePresentKHR(
            m_logical_device->get_present_queue(),
            &present_info
        );

        m_current_frame =
            (m_current_frame + 1) % MAX_FRAMES_IN_FLIGHT;

        m_logical_device->nvrhi()->runGarbageCollection();
    }

    void VulkanGraphicsAPI::resize(uint32_t width, uint32_t height) {
        m_width = width;
        m_height = height;

        m_swapchain_dirty = true;
    }

    bool VulkanGraphicsAPI::recreate_swapchain() {
        if (m_width == 0 || m_height == 0)
            return false;

        // the swap chain destructor already waits for device idle and releases its nvrhi wrappers and native resources
        m_swap_chain.reset();

        m_swap_chain = vulkan::SwapChain::create(
            m_physical_device,
            *m_logical_device,
            *m_surface,
            VkExtent2D{ m_width, m_height }
        );

        m_image_index = 0;
        m_swapchain_dirty = false;

        KAS_CORE_INFO("(Vulkan) Swapchain recreated");

        return true;
    }
}
