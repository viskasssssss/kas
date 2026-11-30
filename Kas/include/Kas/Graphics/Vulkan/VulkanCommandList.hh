#pragma once

#include "Kas/Graphics/CommandList.hh"
#include "Kas/Graphics/Vulkan/VulkanSwapChain.hh"

#include <nvrhi/vulkan.h>

namespace kas {

    class VulkanGraphicsAPI;

    class VulkanCommandList : public CommandList {
    public:
        VulkanCommandList(::nvrhi::DeviceHandle nvrhi_device, VulkanGraphicsAPI& api);
        ~VulkanCommandList();

        virtual void open() override;
        virtual void close() override;

        virtual void draw(int vertex_count) override;

        virtual void clear_color(float r, float g, float b) override;

        virtual void bind_shader(Shader& shader) override;

        static Ref<VulkanCommandList> create(::nvrhi::DeviceHandle nvrhi_device, VulkanGraphicsAPI& api) {
            return create_ref<VulkanCommandList>(nvrhi_device, api);
        }

        inline ::nvrhi::CommandListHandle raw() const { return m_command_list; }
    private:
        ::nvrhi::DeviceHandle m_nvrhi_device;
        ::nvrhi::CommandListHandle m_command_list;
        VulkanGraphicsAPI& m_api;
    };

}