#include "kpch.hh"

#include "Kas/Core/Application.hh"

#include "Kas/Core/Log.hh"

namespace kas {

    Application* Application::s_instance = nullptr;

    Application::Application() {
        KAS_CORE_ASSERT(!s_instance, "Application already exists");
		s_instance = this;

        m_window = Window::create();
        m_window->set_event_callback(KAS_BIND_EVENT_FN(Application::on_event));

        m_gapi = GraphicsAPI::create();

        m_shader = m_gapi->create_shader("assets/shaders/main.slang");
        if (m_shader->is_valid()) {
            KAS_INFO("SHADER COMPILED SUCCESSFULLY");
        } else {
            KAS_ERROR("SHADER NOT COMPILED");
        }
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
            command_list->clear_color(0.1f, 0.12f, 0.16f);
            command_list->bind_shader(*m_shader);
            command_list->draw(3);
            m_gapi->end_render_pass();
        }
    }
}
