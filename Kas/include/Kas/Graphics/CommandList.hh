#pragma once

#include "Kas/Graphics/Shader.hh"

namespace kas {

    class CommandList {
    public:
        virtual void open() = 0;
        virtual void close() = 0;

        virtual void draw(int vertex_count) = 0;

        virtual void clear_color(float r, float g, float b) = 0;

        virtual void bind_shader(Shader& shader) = 0;
    };

}
