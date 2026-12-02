#include "kpch.hh"
#include "Kas/Graphics/Vulkan/VulkanShader.hh"
#include "Kas/Graphics/Vulkan/VulkanAPI.hh"
#include "Kas/Graphics/NVRHI/NVRHISys.hh"

namespace kas {

    VulkanShader::VulkanShader(GraphicsAPI& api, const std::string& filepath, BufferLayout layout) {
        VulkanGraphicsAPI& converted_api = dynamic_cast<VulkanGraphicsAPI&>(api);

        // TODO: don't create it everytime, store it somewhere
        ComPtr<slang::IGlobalSession> global_session;
        slang::createGlobalSession(global_session.writeRef());
        
        nvrhi::ShaderTargetFormat format = nvrhi::ShaderTargetFormat::SPIRV;

        // each kas shader SHOULD contain 2 entry points: vertexMain and fragmentMain
        
        // compile vertex shader
        bool result = nvrhi::compile_shader(
            global_session,
            filepath,
            "vertexMain",
            format,
            m_vertex_bytecode
        );

        if (!result) {
            KAS_CORE_ERROR("{}: vertex shader compilation failed", filepath.c_str());
            return; // m_valid = false
        }

        // compile fragment (pixel) shader
        result = nvrhi::compile_shader(
            global_session,
            filepath,
            "fragmentMain",
            format,
            m_fragment_bytecode
        );

        if (!result) {
            KAS_CORE_ERROR("{}: fragment shader compilation failed", filepath.c_str());
            return; // m_valid = false
        }

        auto vertex_desc = ::nvrhi::ShaderDesc()
            .setShaderType(::nvrhi::ShaderType::Vertex)
            .setDebugName("VertexShader")
            .setEntryName("main");

        auto fragment_desc = ::nvrhi::ShaderDesc()
            .setShaderType(::nvrhi::ShaderType::Pixel)
            .setDebugName("FragmentShader")
            .setEntryName("main");
        
        auto nvrhi_device = converted_api.get_device().nvrhi();
        auto swap_chain_framebuffers = converted_api.get_swap_chain().get_framebuffers();

        auto vertex_shader = nvrhi_device->createShader(
            vertex_desc,
            m_vertex_bytecode.data(),
            m_vertex_bytecode.size()
        );

        auto fragment_shader = nvrhi_device->createShader(
            fragment_desc,
            m_fragment_bytecode.data(),
            m_fragment_bytecode.size()
        );

        if (!vertex_shader || !fragment_shader)
        {
            KAS_CORE_ERROR("{}: NVRHI shader creation failed", filepath);
            return;
        }

        auto attributes = nvrhi::utils::create_nvrhi_vertex_attributes(layout);
        m_input_layout = nvrhi_device->createInputLayout(
            attributes.data(),
            static_cast<uint32_t>(attributes.size())
        );

        ::nvrhi::GraphicsPipelineDesc pipeline_desc;
        pipeline_desc.VS = vertex_shader;
        pipeline_desc.PS = fragment_shader;
        pipeline_desc.primType = ::nvrhi::PrimitiveType::TriangleList;
        pipeline_desc.renderState.depthStencilState.depthTestEnable = false;
        pipeline_desc.renderState.rasterState.cullMode = ::nvrhi::RasterCullMode::None;
        pipeline_desc.setInputLayout(m_input_layout);

        m_pipeline = nvrhi_device->createGraphicsPipeline(pipeline_desc, swap_chain_framebuffers[0]->getFramebufferInfo());

        if (!m_pipeline)
        {
            KAS_CORE_ERROR(
                "{}: graphics pipeline creation failed",
                filepath
            );
            return;
        }

        m_valid = true;
    }
}