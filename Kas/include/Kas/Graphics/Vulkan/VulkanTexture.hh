#pragma once

#include "Kas/Graphics/Texture.hh"

#include "Kas/Graphics/NVRHI/NVRHISys.hh"

namespace kas {

    class VulkanTexture2D : public Texture2D {
    public:
        VulkanTexture2D(GraphicsAPI& api, const std::string& path);
        virtual ~VulkanTexture2D();

        virtual bool is_valid() const override { return m_valid; }

        ::nvrhi::TextureHandle raw() const { return m_handle; }
        ::nvrhi::SamplerHandle sampler() const { return m_sampler; }

        virtual uint32_t get_width() const override { return m_width; }
        virtual uint32_t get_height() const override { return m_height; }
    private:
        ::nvrhi::TextureHandle m_handle;
        ::nvrhi::SamplerHandle m_sampler;
        std::string m_path;
        uint32_t m_width, m_height;

        bool m_valid = false;
    };

}
