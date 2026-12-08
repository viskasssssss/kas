#pragma once

#include "Kas/Graphics/API.hh"
#include "Kas/Graphics/Buffer.hh"
#include "Kas/Graphics/Vulkan/VulkanAPI.hh"
#include "slang.h"

#include <nvrhi/vulkan.h>

namespace kas {
    class VulkanVertexBuffer : public VertexBuffer
	{
	public:
        VulkanVertexBuffer(GraphicsAPI& api, uint64_t size);
		VulkanVertexBuffer(GraphicsAPI& api, float* vertices, uint64_t size);
		virtual ~VulkanVertexBuffer() override;

		virtual void set_data(const void* data, uint64_t size) override;

        ::nvrhi::BufferHandle raw() const { return m_vertex_buffer; }
    private:
        ::nvrhi::BufferHandle m_vertex_buffer;
        uint64_t m_size;

        VulkanGraphicsAPI& m_api;
	};

    class VulkanIndexBuffer : public IndexBuffer
	{
	public:
        VulkanIndexBuffer(GraphicsAPI& api, uint32_t* indices, uint64_t size);
		virtual ~VulkanIndexBuffer() override;

		virtual uint64_t get_size() const override { return m_size; }

        ::nvrhi::BufferHandle raw() const { return m_index_buffer; }
    private:
        ::nvrhi::BufferHandle m_index_buffer;
        uint64_t m_size;

        VulkanGraphicsAPI& m_api;
	};

	class VulkanUniformBuffer : public UniformBuffer
    {
    public:
        VulkanUniformBuffer(GraphicsAPI& api, uint64_t size);
        virtual ~VulkanUniformBuffer() override;

        virtual void set_data(const void* data, uint64_t size) override;

        ::nvrhi::BufferHandle raw() const { return m_uniform_buffer; }
    private:
        ::nvrhi::BufferHandle m_uniform_buffer;
        uint64_t m_size;

        VulkanGraphicsAPI& m_api;
    };
}
