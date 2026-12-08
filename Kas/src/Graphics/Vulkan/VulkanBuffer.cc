#include "kpch.hh"
#include "Kas/Graphics/Vulkan/VulkanAPI.hh"
#include "Kas/Graphics/Vulkan/VulkanCommandList.hh"
#include "Kas/Graphics/Vulkan/VulkanBuffer.hh"
#include "Kas/Graphics/NVRHI/NVRHISys.hh"

namespace kas {
    VulkanVertexBuffer::VulkanVertexBuffer(GraphicsAPI& api, uint64_t size)
        : m_api(dynamic_cast<VulkanGraphicsAPI&>(api)) {
        auto nvrhi_device = m_api.get_device().nvrhi();

        auto vb_desc = ::nvrhi::BufferDesc()
            .setByteSize(size)
            .setIsVertexBuffer(true)
            .setInitialState(::nvrhi::ResourceStates::VertexBuffer)
            .setKeepInitialState(true);

        m_vertex_buffer = nvrhi_device->createBuffer(vb_desc);
        m_size = size;
    }

	VulkanVertexBuffer::VulkanVertexBuffer(GraphicsAPI& api, float* vertices, uint64_t size)
        : m_api(dynamic_cast<VulkanGraphicsAPI&>(api)) {
        Ref<CommandList> command_list = m_api.get_command_list();
        auto nvrhi_command_list = static_cast<VulkanCommandList*>(command_list.get())->raw();
        auto nvrhi_device = m_api.get_device().nvrhi();

        auto vb_desc = ::nvrhi::BufferDesc()
            .setByteSize(size)
            .setIsVertexBuffer(true)
            .setInitialState(::nvrhi::ResourceStates::VertexBuffer)
            .setKeepInitialState(true);

        m_vertex_buffer = nvrhi_device->createBuffer(vb_desc);
        m_size = size;

        nvrhi_command_list->open();
        nvrhi_command_list->writeBuffer(m_vertex_buffer, vertices, size);
        nvrhi_command_list->close();
        nvrhi_device->executeCommandList(nvrhi_command_list);
    }

	VulkanVertexBuffer::~VulkanVertexBuffer() {
        m_api.get_device().nvrhi()->waitForIdle();

        m_vertex_buffer = nullptr;
    }

    void VulkanVertexBuffer::set_data(const void* data, uint64_t size) {
        auto nvrhi_device = m_api.get_device().nvrhi();
        Ref<CommandList> command_list = m_api.get_command_list();
        auto nvrhi_command_list = static_cast<VulkanCommandList*>(command_list.get())->raw();
        if (size != m_size) {
            // recreate
            auto vb_desc = ::nvrhi::BufferDesc()
                .setByteSize(size)
                .setIsVertexBuffer(true)
                .setInitialState(::nvrhi::ResourceStates::VertexBuffer)
                .setKeepInitialState(true);

            m_vertex_buffer = nvrhi_device->createBuffer(vb_desc);
            m_size = size;
        }

        nvrhi_command_list->open();
        nvrhi_command_list->writeBuffer(m_vertex_buffer, data, size);
        nvrhi_command_list->close();
        nvrhi_device->executeCommandList(nvrhi_command_list);
    }

    void VulkanVertexBuffer::build_input_layout() {
        
    }

    VulkanIndexBuffer::VulkanIndexBuffer(GraphicsAPI& api, uint32_t* indices, uint64_t size)
        : m_api(dynamic_cast<VulkanGraphicsAPI&>(api)) {
        Ref<CommandList> command_list = m_api.get_command_list();
        auto nvrhi_command_list = static_cast<VulkanCommandList*>(command_list.get())->raw();
        auto nvrhi_device = m_api.get_device().nvrhi();

        auto ib_desc = ::nvrhi::BufferDesc()
            .setByteSize(size)
            .setIsIndexBuffer(true)
            .setInitialState(::nvrhi::ResourceStates::IndexBuffer)
            .setKeepInitialState(true);

        m_index_buffer = nvrhi_device->createBuffer(ib_desc);
        m_size = size;

        nvrhi_command_list->open();
        nvrhi_command_list->writeBuffer(m_index_buffer, indices, size);
        nvrhi_command_list->close();
        nvrhi_device->executeCommandList(nvrhi_command_list);
    }

	VulkanIndexBuffer::~VulkanIndexBuffer() {
        m_api.get_device().nvrhi()->waitForIdle();

        m_index_buffer = nullptr;
    }
}