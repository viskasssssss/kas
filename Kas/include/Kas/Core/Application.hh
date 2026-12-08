#pragma once

#include "Kas/Core/Defines.hh"

#include "Kas/Graphics/Buffer.hh"
#include "Kas/OS/Window.hh"
#include "Kas/Layer/LayerStack.hh"
#include "Kas/Event/Event.hh"
#include "Kas/Event/ApplicationEvent.hh"
#include "Kas/Graphics/API.hh"
#include "Kas/Graphics/Shader.hh"
#include "Kas/Graphics/Texture.hh"

namespace kas {
    class KAS_API Application {
    public:
        Application();
        virtual ~Application();

        void run();

        void on_event(Event& e);

        void push_layer(Layer* layer);
        void push_overlay(Layer* overlay);

        Window& get_window() { return *m_window; }

        static Application& get() { return *s_instance; }
    private:
        bool on_window_close(WindowCloseEvent& e);
        bool on_window_resize(WindowResizeEvent& e);
    private:
        Scope<Window> m_window;
        bool m_running = true;
        LayerStack m_layer_stack;

        // TODO: remove
        Scope<GraphicsAPI> m_gapi;
        Ref<Shader> m_shader;
        Ref<VertexBuffer> m_vertex_buffer;
        Ref<IndexBuffer> m_index_buffer;
        Ref<UniformBuffer> m_uniform_buffer;
        Ref<Texture2D> m_texture;

        static Application* s_instance;
    };

    Application* CreateApplication();
}
