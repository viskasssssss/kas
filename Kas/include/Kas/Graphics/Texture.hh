#pragma once

#include "Kas/Core/Defines.hh"

#include <string>

namespace kas {

    class GraphicsAPI;

    class Texture {
    public:
        virtual ~Texture() = default;

        virtual bool is_valid() const = 0;
        virtual uint32_t get_width() const = 0;
        virtual uint32_t get_height() const = 0;
    };

    class Texture2D : public Texture {
    public:
        static Ref<Texture2D> create(GraphicsAPI& api, const std::string& filepath);
    };
    
}
