#include "kpch.hh"

#include "Kas/Core/Application.hh"

#include "Kas/Core/Log.hh"


#include "Kas/Graphics/API.hh"
#include "Kas/Graphics/Shader.hh"

namespace kas {

    Application* Application::s_instance = nullptr;

    Application::Application() {
        KAS_CORE_ASSERT(!s_instance, "Application already exists");
		s_instance = this;

        m_window = Window::create();
        m_window->set_event_callback(KAS_BIND_EVENT_FN(Application::on_event));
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

    void Application::run() {
        Scope<GraphicsAPI> gapi = GraphicsAPI::create();
        Ref<Shader> shader = gapi->create_shader("assets/shaders/main.slang");
        if (shader->is_valid()) {
            KAS_INFO("SHADER COMPILED SUCCESSFULLY");
        } else {
            KAS_ERROR("SHADER NOT COMPILED");
        }

        while (m_running) {
            for (Layer* layer : m_layer_stack)
                layer->on_update();

            m_window->on_update();

            gapi->begin_render_pass();
            auto command_list = gapi->get_command_list();
            command_list->clear_color(0.1f, 0.12f, 0.16f);
            command_list->bind_shader(*shader);
            command_list->draw(3);
            gapi->end_render_pass();
        }
    }
}
