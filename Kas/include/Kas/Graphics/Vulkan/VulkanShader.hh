#pragma once

#include "Kas/Graphics/NVRHI/NVRHISys.hh"
#include "Kas/Graphics/Shader.hh"

#include <nvrhi/vulkan.h>

namespace kas {

    class VulkanShader : public Shader {
    public:
        VulkanShader(GraphicsAPI& api, const std::string& filepath, BufferLayout buffer_layout, BindingLayout binding_layout);

        virtual bool is_valid() const override { return m_valid; }

        ::nvrhi::GraphicsPipelineHandle get_pipeline() const { return m_pipeline; }
        ::nvrhi::BindingLayoutHandle get_binding_layout() const { return m_binding_layout; }
    private:
        std::vector<uint8_t> m_vertex_bytecode;
        std::vector<uint8_t> m_fragment_bytecode;

        ::nvrhi::InputLayoutHandle m_input_layout;
        ::nvrhi::GraphicsPipelineHandle m_pipeline;
        ::nvrhi::BindingLayoutHandle m_binding_layout;

        bool m_valid = false;
    };

}
