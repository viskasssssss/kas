#include "kpch.hh"
#include "Kas/Graphics/API.hh"

#include "Kas/Graphics/Vulkan/VulkanAPI.hh"

namespace kas {

    GraphicsAPI::API GraphicsAPI::s_api = GraphicsAPI::API::Vulkan;

    Scope<GraphicsAPI> GraphicsAPI::create()
    {
		switch (s_api)
		{
			case GraphicsAPI::API::None:   KAS_CORE_ASSERT(false, "Illegal Graphics API: None"); return nullptr;
			case GraphicsAPI::API::Vulkan:  return create_scope<VulkanGraphicsAPI>();
		}

		KAS_CORE_ASSERT(false, "Unknown GraphicsAPI");
		return nullptr;
	}

}