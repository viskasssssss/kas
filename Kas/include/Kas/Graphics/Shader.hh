#pragma once

#include "Kas/Core/Defines.hh"
#include "Kas/Graphics/Buffer.hh"

namespace kas {

    class GraphicsAPI;

    class Shader {
    public:
        virtual bool is_valid() const = 0;

        static Ref<Shader> create(GraphicsAPI& api, const std::string& filepath, BufferLayout layout);
    };
    
}