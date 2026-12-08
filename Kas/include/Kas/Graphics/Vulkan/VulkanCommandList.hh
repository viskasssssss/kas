#pragma once

#include "Kas/Graphics/Buffer.hh"
#include "Kas/Graphics/CommandList.hh"
#include "Kas/Graphics/Vulkan/VulkanSwapChain.hh"
#include "nvrhi/nvrhi.h"

#include <nvrhi/vulkan.h>
#include <shared_mutex>

namespace kas {

    class VulkanGraphicsAPI;

    // from https://github.com/NVIDIA-RTX/Donut
    class BindingCache
    {
    public:
        BindingCache(::nvrhi::IDevice* device)
            : m_device(device)
        { }

        ::nvrhi::BindingSetHandle get_cached_binding_set(const ::nvrhi::BindingSetDesc& desc, ::nvrhi::IBindingLayout* layout);
        ::nvrhi::BindingSetHandle get_or_create_binding_set(const ::nvrhi::BindingSetDesc& desc, ::nvrhi::IBindingLayout* layout);
        void Clear();
    private:
        ::nvrhi::DeviceHandle m_device;
        std::unordered_map<size_t, ::nvrhi::BindingSetHandle> m_binding_sets;
        std::shared_mutex m_mutex;
    };

    class VulkanCommandList : public CommandList {
    public:
        VulkanCommandList(::nvrhi::DeviceHandle nvrhi_device, VulkanGraphicsAPI& api);
        ~VulkanCommandList();

        virtual void open() override;
        virtual void close() override;

        virtual void draw(int vertex_count) override;
        virtual void draw_indexed(int index_count) override;

        virtual void clear_color(math::vec3 color) override;

        virtual void bind_state(VertexBuffer& vb, IndexBuffer& ib, Shader& shader) override;

        virtual void bind_textures(const std::vector<Ref<Texture2D>>& textures) override;
        virtual void bind_uniform_buffers(const std::vector<Ref<UniformBuffer>>& buffers) override;
        virtual void clean_bindings() override;

        static Ref<VulkanCommandList> create(::nvrhi::DeviceHandle nvrhi_device, VulkanGraphicsAPI& api) {
            return create_ref<VulkanCommandList>(nvrhi_device, api);
        }

        inline ::nvrhi::CommandListHandle raw() const { return m_command_list; }
    private:
        ::nvrhi::DeviceHandle m_nvrhi_device;
        ::nvrhi::CommandListHandle m_command_list;
        ::nvrhi::BindingSetDesc m_binding_desc;
        uint32_t m_binding_slot;
        BindingCache m_binding_cache;

        VulkanGraphicsAPI& m_api;
    };

}
