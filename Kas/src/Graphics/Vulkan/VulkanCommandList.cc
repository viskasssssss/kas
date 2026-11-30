#include "kpch.hh"
#include "Kas/Graphics/Vulkan/VulkanCommandList.hh"
#include "Kas/Graphics/Vulkan/VulkanAPI.hh"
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

    void VulkanCommandList::clear_color(float r, float g, float b) {
        auto &swap_chain = m_api.get_swap_chain();
        auto image_index = m_api.get_image_index();
        ::nvrhi::utils::ClearColorAttachment(
            m_command_list,
            swap_chain.get_framebuffers()[image_index],
            0,
            ::nvrhi::Color(r, g, b, 1.0f)
        );
    }

    void VulkanCommandList::bind_shader(Shader& shader) {
        VulkanShader& converted_shader = dynamic_cast<VulkanShader&>(shader);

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

        ::nvrhi::GraphicsState state;
        state.pipeline = pipeline;
        state.framebuffer = swap_chain.get_framebuffers()[image_index];
        state.viewport.addViewportAndScissorRect(::nvrhi::Viewport(1280.0f, 720.0f));
        m_command_list->setGraphicsState(state);
    }
}