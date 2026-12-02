#pragma once

#include "Kas/Core/Defines.hh"

#include "Kas/Graphics/CommandList.hh"

namespace kas {

	class Shader;
	class VertexBuffer;
	class IndexBuffer;

	class GraphicsAPI
	{
	public:
		enum class API
		{
			None = 0, Vulkan = 1
		};
	public:
		virtual ~GraphicsAPI() = default;

		virtual void init() = 0;

		virtual Ref<VertexBuffer> create_vertex_buffer(uint64_t size) = 0;
		virtual Ref<VertexBuffer> create_vertex_buffer(float* vertices, uint64_t size) = 0;
		virtual Ref<IndexBuffer> create_index_buffer(uint32_t* indices, uint64_t count) = 0;
		virtual Ref<Shader> create_shader(const std::string& filepath, BufferLayout layout) = 0;

		virtual Ref<CommandList> get_command_list() const = 0;
		virtual void begin_render_pass() = 0;
		virtual void end_render_pass() = 0;

		virtual void resize(uint32_t width, uint32_t height) = 0;

		static API get_api() { return s_api; }
		static Scope<GraphicsAPI> create();
	private:
		static API s_api;
	};

}