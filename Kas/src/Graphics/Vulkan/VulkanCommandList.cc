#include "kpch.hh"
#include "Kas/Graphics/Vulkan/VulkanCommandList.hh"
#include "Kas/Graphics/Vulkan/VulkanAPI.hh"
#include "Kas/Graphics/Vulkan/VulkanBuffer.hh"
#include "Kas/Graphics/Vulkan/VulkanShader.hh"
#include "Kas/Graphics/API.hh"


#include <nvrhi/utils.h>

namespace kas {

    VulkanCommandList::VulkanCommandList(::nvrhi::DeviceHandle nvrhi_device, VulkanGraphicsAPI& api)
        : m_nvrhi_device(nvrhi_device), m_api(api) {
        m_command_list = nvrhi_device->createCommandList();
    }

    VulkanCommandList::~VulkanCommandList() {}

    void VulkanCommandList::open() {
        m_command_list->open();
    }

    void VulkanCommandList::close() {
        m_command_list->close();
    }

    void VulkanCommandList::draw(int vertex_count) {
        ::nvrhi::DrawArguments args;
        args.vertexCount = vertex_count;
        m_command_list->draw(args);
    }

    void VulkanCommandList::draw_indexed(int index_count) {
        auto args = ::nvrhi::DrawArguments()
            .setVertexCount(index_count)
            .setInstanceCount(1)
            .setStartIndexLocation(0)
            .setStartVertexLocation(0)
            .setStartInstanceLocation(0);
        m_command_list->drawIndexed(args);
    }

    void VulkanCommandList::clear_color(math::vec3 color) {
        auto &swap_chain = m_api.get_swap_chain();
        auto image_index = m_api.get_image_index();
        ::nvrhi::utils::ClearColorAttachment(
            m_command_list,
            swap_chain.get_framebuffers()[image_index],
            0,
            ::nvrhi::Color(color.r, color.g, color.b, 1.0f)
        );
    }

    void VulkanCommandList::bind_state(VertexBuffer& vb, IndexBuffer& ib, Shader& shader) {
        VulkanVertexBuffer& converted_vb = dynamic_cast<VulkanVertexBuffer&>(vb);
        VulkanIndexBuffer& converted_ib = dynamic_cast<VulkanIndexBuffer&>(ib);
        VulkanShader& converted_shader = dynamic_cast<VulkanShader&>(shader);

        auto vertex_binding = ::nvrhi::VertexBufferBinding()
            .setBuffer(converted_vb.raw())
            .setSlot(0)
            .setOffset(0);

        auto index_binding = ::nvrhi::IndexBufferBinding()
            .setBuffer(converted_ib.raw())
            .setFormat(::nvrhi::Format::R32_UINT)
            .setOffset(0);

        auto pipeline = converted_shader.get_pipeline();

        if (!pipeline)
        {
            KAS_CORE_ERROR(
                "(Vulkan) Shader has no graphics pipeline!"
            );
            return;
        }

        auto &swap_chain = m_api.get_swap_chain();
        auto image_index = m_api.get_image_index();

        auto state = ::nvrhi::GraphicsState()
            .setPipeline(pipeline)
            .setFramebuffer(swap_chain.get_framebuffers()[image_index])
            .setViewport(::nvrhi::ViewportState().addViewportAndScissorRect(::nvrhi::Viewport(1280.0f, 720.0f)))
            .addVertexBuffer(vertex_binding)
            .setIndexBuffer(index_binding);
        m_command_list->setGraphicsState(state);
    }
}