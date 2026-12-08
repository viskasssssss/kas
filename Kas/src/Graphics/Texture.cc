#include "kpch.hh"
#include "Kas/Graphics/Texture.hh"
#include "Kas/Graphics/API.hh"

#include "Kas/Graphics/Vulkan/VulkanTexture.hh"

namespace kas {
    Ref<Texture2D> Texture2D::create(GraphicsAPI& api, const std::string& filepath) {
        switch (GraphicsAPI::get_api())
		{
			case GraphicsAPI::API::None:   KAS_CORE_ASSERT(false, "Illegal Graphics API: None"); return nullptr;
			case GraphicsAPI::API::Vulkan: return create_ref<VulkanTexture2D>(api, filepath);
		}

		KAS_CORE_ASSERT(false, "Unknown GraphicsAPI");
		return nullptr;
    }
}