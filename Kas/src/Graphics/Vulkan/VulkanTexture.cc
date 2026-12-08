#include "kpch.hh"
#include "Kas/Graphics/Vulkan/VulkanTexture.hh"
#include "Kas/Graphics/Vulkan/VulkanCommandList.hh"
#include "Kas/Graphics/Vulkan/VulkanAPI.hh"

namespace kas {
    VulkanTexture2D::VulkanTexture2D(GraphicsAPI &api, const std::string &path)
        : m_path(path) {
        auto& converted_api = dynamic_cast<VulkanGraphicsAPI&>(api);
        Ref<CommandList> command_list = converted_api.get_command_list();
        auto nvrhi_command_list = static_cast<VulkanCommandList*>(command_list.get())->raw();
        auto nvrhi_device = converted_api.get_device().nvrhi();
        m_handle = nvrhi::load_texture_from_file(nvrhi_device, nvrhi_command_list, path);
        if (m_handle == nullptr) {
            m_valid = false;
            return;
        }

        m_valid = true;

        const ::nvrhi::TextureDesc& desc = m_handle->getDesc();

        m_width = desc.width;
        m_height = desc.height;

        auto sampler_desc = ::nvrhi::SamplerDesc()
            .setAllFilters(true)
            .setAllAddressModes(::nvrhi::SamplerAddressMode::Wrap);
        m_sampler = nvrhi_device->createSampler(sampler_desc);
    }

    VulkanTexture2D::~VulkanTexture2D() {}
}
