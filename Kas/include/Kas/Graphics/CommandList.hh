#pragma once

#include "Kas/Graphics/Texture.hh"
#include "Kas/Math/Math.hh"
#include "Kas/Graphics/Shader.hh"
#include "Kas/Graphics/Buffer.hh"

namespace kas {

    class CommandList {
    public:
        virtual void open() = 0;
        virtual void close() = 0;

        virtual void bind_textures(const std::vector<Ref<Texture2D>>& textures) = 0;
        virtual void bind_uniform_buffers(const std::vector<Ref<UniformBuffer>>& buffers) = 0;
        virtual void clean_bindings() = 0;

        virtual void draw(int vertex_count) = 0;
        virtual void draw_indexed(int index_count) = 0;

        virtual void clear_color(math::vec3 color) = 0;

        virtual void bind_state(VertexBuffer& vb, IndexBuffer& ib, Shader& shader) = 0;
    };

}
