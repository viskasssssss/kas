#pragma once

#include "Kas/Core/Defines.hh"

#ifdef KAS_PLATFORM_LINUX

#include "Kas/OS/Window.hh"

#include <SDL3/SDL.h>

namespace kas {
    class LinuxWindow : public Window {
    public:
        LinuxWindow(const WindowProps& props);
        virtual ~LinuxWindow();

        void on_update() override;

        virtual void* get_native_handle() const override;

        inline unsigned int get_width() const override { return m_data.width; }
        inline unsigned int get_height() const override { return m_data.height; }

        inline void set_event_callback(const EventCallbackFn& callback) override { m_data.event_callback = callback; }
    private:
        virtual void init(const WindowProps& props);
        virtual void shutdown();
    public:
        struct WindowData {
            std::string title;
            unsigned int width, height;
            bool vsync;

            EventCallbackFn event_callback;
        };
    private:
        SDL_Window* m_handle = nullptr;
        WindowData m_data;
    };
}

#endif
