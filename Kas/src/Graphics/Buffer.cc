#include <kpch.hh>
#include "Kas/Graphics/Buffer.hh"
#include "Kas/Graphics/API.hh"

#include "Kas/Graphics/Vulkan/VulkanBuffer.hh"

namespace kas {

    Ref<VertexBuffer> VertexBuffer::create(GraphicsAPI& api, uint64_t size)
	{
		switch (GraphicsAPI::get_api())
		{
			case GraphicsAPI::API::None:    KAS_CORE_ASSERT(false, "Illegal Graphics API: None"); return nullptr;
			case GraphicsAPI::API::Vulkan:  return create_ref<VulkanVertexBuffer>(api, size);
		}

		KAS_CORE_ASSERT(false, "Unknown GraphicsAPI");
		return nullptr;
	}

	Ref<VertexBuffer> VertexBuffer::create(GraphicsAPI& api, float* vertices, uint64_t size)
	{
		switch (GraphicsAPI::get_api())
		{
			case GraphicsAPI::API::None:    KAS_CORE_ASSERT(false, "Illegal Graphics API: None"); return nullptr;
			case GraphicsAPI::API::Vulkan:  return create_ref<VulkanVertexBuffer>(api, vertices, size);
		}

		KAS_CORE_ASSERT(false, "Unknown GraphicsAPI");
		return nullptr;
	}

	Ref<IndexBuffer> IndexBuffer::create(GraphicsAPI& api, uint32_t* indices, uint64_t size)
	{
		switch (GraphicsAPI::get_api())
		{
			case GraphicsAPI::API::None:    KAS_CORE_ASSERT(false, "Illegal Graphics API: None"); return nullptr;
			case GraphicsAPI::API::Vulkan:  return create_ref<VulkanIndexBuffer>(api, indices, size);
		}

		KAS_CORE_ASSERT(false, "Unknown GraphicsAPI");
		return nullptr;
	}

	Ref<UniformBuffer> UniformBuffer::create(GraphicsAPI& api, uint64_t size)
	{
		switch (GraphicsAPI::get_api())
		{
			case GraphicsAPI::API::None:    KAS_CORE_ASSERT(false, "Illegal Graphics API: None"); return nullptr;
			case GraphicsAPI::API::Vulkan:  return create_ref<VulkanUniformBuffer>(api, size);
		}

		KAS_CORE_ASSERT(false, "Unknown GraphicsAPI");
		return nullptr;
	}

}
