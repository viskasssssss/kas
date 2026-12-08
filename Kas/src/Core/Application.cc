#include "Kas/Graphics/Buffer.hh"
#include "Kas/Graphics/Shader.hh"
#include "kpch.hh"

#include "Kas/Core/Application.hh"

#include "Kas/Core/Log.hh"
#include "slang.h"

namespace kas {

    Application* Application::s_instance = nullptr;

    struct Constants {
        math::vec4 color;
    };

    Application::Application() {
        KAS_CORE_ASSERT(!s_instance, "Application already exists");
		s_instance = this;

        m_window = Window::create();
        m_window->set_event_callback(KAS_BIND_EVENT_FN(Application::on_event));

        m_gapi = GraphicsAPI::create();

        m_shader = m_gapi->create_shader("assets/shaders/main.slang",
            BufferLayout {
                { ShaderDataType::Float3, "POSITION" },
                { ShaderDataType::Float2, "TEXCOORD" },
            },
            BindingLayout {{
                BindingType::Texture2D,
                BindingType::UniformBuffer
            }}
        );
        if (m_shader->is_valid()) {
            KAS_INFO("SHADER COMPILED SUCCESSFULLY");
        } else {
            KAS_ERROR("SHADER NOT COMPILED");
        }

        float vertices[] = {
            -0.5f, -0.5f, 0.0f,   0.0f, 0.0f,
             0.5f, -0.5f, 0.0f,   1.0f, 0.0f,
             0.5f,  0.5f, 0.0f,   1.0f, 1.0f,
            -0.5f,  0.5f, 0.0f,   0.0f, 1.0f
        };

        uint32_t indices[] = {
            0, 1, 2,
            2, 3, 0
        };

        m_vertex_buffer = m_gapi->create_vertex_buffer(vertices, sizeof(vertices));

        m_index_buffer = m_gapi->create_index_buffer(indices, sizeof(indices));

        Constants constants{
            { 1, 0, 1, 0 }
        };
        m_uniform_buffer = m_gapi->create_uniform_buffer(sizeof(Constants));
        m_uniform_buffer->set_data(&constants, sizeof(Constants));

        m_texture = m_gapi->create_texture_2d("assets/textures/cat0.jpg");
    }

    Application::~Application() {

    }

    void Application::push_layer(Layer* layer) {
        m_layer_stack.push_layer(layer);
    }

    void Application::push_overlay(Layer* overlay) {
        m_layer_stack.push_overlay(overlay);
    }

    void Application::on_event(Event& e) {
        EventDispatcher dispatcher(e);
        dispatcher.dispatch<WindowCloseEvent>(KAS_BIND_EVENT_FN(Application::on_window_close));
        dispatcher.dispatch<WindowResizeEvent>(KAS_BIND_EVENT_FN(Application::on_window_resize));

        for (auto it = m_layer_stack.end(); it != m_layer_stack.begin(); ) {
            (*--it)->on_event(e);
            if (e.handled)
                break;
        }
    }

    bool Application::on_window_close(WindowCloseEvent& e) {
        m_running = false;

        return true;
    }

    bool Application::on_window_resize(WindowResizeEvent& e) {
        m_gapi->resize(e.get_width(), e.get_height());

        return true;
    }

    void Application::run() {
        while (m_running) {
            for (Layer* layer : m_layer_stack)
                layer->on_update();

            m_window->on_update();

            m_gapi->begin_render_pass();
            auto command_list = m_gapi->get_command_list();
            command_list->clear_color({ 0.1f, 0.12f, 0.16f });
            command_list->bind_textures({ m_texture });
            command_list->bind_uniform_buffers({ m_uniform_buffer });
            command_list->bind_state(*m_vertex_buffer, *m_index_buffer, *m_shader);
            command_list->draw_indexed(6);
            m_gapi->end_render_pass();
        }
    }
}
