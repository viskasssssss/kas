#include "kpch.hh"
#include "Kas/Graphics/Shader.hh"
#include "Kas/Graphics/API.hh"

#include "Kas/Graphics/Vulkan/VulkanShader.hh"

namespace kas {
    Ref<Shader> Shader::create(GraphicsAPI& api, const std::string& filepath, BufferLayout buffer_layout, BindingLayout binding_layout)
	{
		switch (GraphicsAPI::get_api())
		{
			case GraphicsAPI::API::None:   KAS_CORE_ASSERT(false, "Illegal Graphics API: None"); return nullptr;
			case GraphicsAPI::API::Vulkan: return create_ref<VulkanShader>(api, filepath, buffer_layout, binding_layout);
		}

		KAS_CORE_ASSERT(false, "Unknown GraphicsAPI");
		return nullptr;
	}
}
