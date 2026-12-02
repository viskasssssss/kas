#pragma once

#include "Kas/Graphics/NVRHI/NVRHISys.hh"
#include "Kas/Graphics/Shader.hh"

#include <nvrhi/vulkan.h>

namespace kas {

    class VulkanShader : public Shader {
    public:
        VulkanShader(GraphicsAPI& api, const std::string& filepath, BufferLayout layout);

        virtual bool is_valid() const override { return m_valid; }

        ::nvrhi::GraphicsPipelineHandle get_pipeline() const { return m_pipeline; }
    private:
        std::vector<uint8_t> m_vertex_bytecode;
        std::vector<uint8_t> m_fragment_bytecode;

        ::nvrhi::InputLayoutHandle m_input_layout;
        ::nvrhi::GraphicsPipelineHandle m_pipeline;

        bool m_valid = false;
    };

}