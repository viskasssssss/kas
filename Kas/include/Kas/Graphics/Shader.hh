#pragma once

#include "Kas/Core/Defines.hh"
#include "Kas/Graphics/Buffer.hh"
#include "Kas/Graphics/Texture.hh"

namespace kas {

    class GraphicsAPI;

    enum class BindingType
	{
		None = 0, Texture2D, UniformBuffer
	};

    class BindingLayout {
    public:
        BindingLayout() {}
        BindingLayout(std::vector<BindingType> elements) : m_elements(elements) {}

        void add(BindingType element) { m_elements.push_back(element); }
        std::vector<BindingType> get_elements() const { return m_elements; }
    private:
        std::vector<BindingType> m_elements;
    };

    class Shader {
    public:
        virtual bool is_valid() const = 0;

        static Ref<Shader> create(GraphicsAPI& api, const std::string& filepath, BufferLayout buffer_layout, BindingLayout binding_layout);
    };

}
