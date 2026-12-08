#include "Kas/Core/Assert.hh"
#include "Kas/Graphics/Texture.hh"
#include "Kas/Graphics/Vulkan/VulkanTexture.hh"
#include "kpch.hh"
#include "Kas/Graphics/Vulkan/VulkanCommandList.hh"
#include "Kas/Graphics/Vulkan/VulkanAPI.hh"
#include "Kas/Graphics/Vulkan/VulkanBuffer.hh"
#include "Kas/Graphics/Vulkan/VulkanShader.hh"
#include "Kas/Graphics/API.hh"
#include "nvrhi/nvrhi.h"


#include <nvrhi/utils.h>

namespace kas {

    ::nvrhi::BindingSetHandle BindingCache::get_cached_binding_set(const ::nvrhi::BindingSetDesc& desc, ::nvrhi::IBindingLayout* layout)
    {
        size_t hash = 0;
        ::nvrhi::hash_combine(hash, desc);
        ::nvrhi::hash_combine(hash, layout);

        m_mutex.lock_shared();

        ::nvrhi::BindingSetHandle result = nullptr;
        auto it = m_binding_sets.find(hash);
        if (it != m_binding_sets.end())
            result = it->second;

        m_mutex.unlock_shared();

        if (result)
        {
            KAS_CORE_ASSERT(result->getDesc());
            KAS_CORE_ASSERT(*result->getDesc() == desc);
        }

        return result;
    }

    ::nvrhi::BindingSetHandle BindingCache::get_or_create_binding_set(const ::nvrhi::BindingSetDesc& desc, ::nvrhi::IBindingLayout* layout)
    {
        size_t hash = 0;
        ::nvrhi::hash_combine(hash, desc);
        ::nvrhi::hash_combine(hash, layout);

        m_mutex.lock_shared();

        ::nvrhi::BindingSetHandle result;
        auto it = m_binding_sets.find(hash);
        if (it != m_binding_sets.end())
            result = it->second;

        m_mutex.unlock_shared();

        if (!result)
        {
            m_mutex.lock();

            ::nvrhi::BindingSetHandle& entry = m_binding_sets[hash];
            if (!entry)
            {
                result = m_device->createBindingSet(desc, layout);
                entry = result;
            }
            else
                result = entry;

            m_mutex.unlock();
        }

        if (result)
        {
            KAS_CORE_ASSERT(result->getDesc());
            KAS_CORE_ASSERT(*result->getDesc() == desc);
        }

        return result;
    }

    void BindingCache::Clear()
    {
        m_mutex.lock();
        m_binding_sets.clear();
        m_mutex.unlock();
    }

    VulkanCommandList::VulkanCommandList(::nvrhi::DeviceHandle nvrhi_device, VulkanGraphicsAPI& api)
        : m_nvrhi_device(nvrhi_device), m_api(api), m_binding_cache(nvrhi_device) {
        m_command_list = nvrhi_device->createCommandList();
    }

    VulkanCommandList::~VulkanCommandList() {}

    void VulkanCommandList::open() {
        clean_bindings();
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

        ::nvrhi::BindingSetHandle binding_set = m_binding_cache.get_or_create_binding_set(
            m_binding_desc,
            converted_shader.get_binding_layout()
        );

        auto state = ::nvrhi::GraphicsState()
            .setPipeline(pipeline)
            .setFramebuffer(swap_chain.get_framebuffers()[image_index])
            .setViewport(::nvrhi::ViewportState().addViewportAndScissorRect(::nvrhi::Viewport(1280.0f, 720.0f)))
            .addVertexBuffer(vertex_binding)
            .setIndexBuffer(index_binding)
            .addBindingSet(binding_set);
        m_command_list->setGraphicsState(state);
    }

    void VulkanCommandList::bind_textures(const std::vector<Ref<Texture2D>>& textures) {
        for (const auto& texture : textures) {
            auto& converted = static_cast<VulkanTexture2D&>(*texture);
            m_binding_desc.addItem(::nvrhi::BindingSetItem::Texture_SRV(m_binding_slot++, converted.raw()));
            m_binding_desc.addItem(::nvrhi::BindingSetItem::Sampler(m_binding_slot++, converted.sampler()));
        }
    }

     void VulkanCommandList::bind_uniform_buffers(const std::vector<Ref<UniformBuffer>>& buffers) {
         for (const auto& buffer : buffers) {
             auto& converted = static_cast<VulkanUniformBuffer&>(*buffer);
             m_binding_desc.addItem(::nvrhi::BindingSetItem::ConstantBuffer(m_binding_slot++, converted.raw()));
         }
     }

    void VulkanCommandList::clean_bindings() {
        m_binding_desc = ::nvrhi::BindingSetDesc();
        m_binding_slot = 0;
    }
}
