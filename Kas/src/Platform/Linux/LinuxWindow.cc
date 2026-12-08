#include "Kas/Core/Assert.hh"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_video.h"
#include "kpch.hh"

#ifdef KAS_PLATFORM_LINUX

#include "Platform/Linux/LinuxWindow.hh"
#include "Platform/Linux/LinuxSys.hh"

#include "Kas/Input/KeyCode.hh"
#include "Kas/Event/ApplicationEvent.hh"
#include "Kas/Event/KeyEvent.hh"
#include "Kas/Event/MouseEvent.hh"

namespace kas {
    static bool s_sdl_initialized = false;

    bool SDLCALL on_sdl_event(void* userdata, SDL_Event* sdl_event) {
        auto* data = static_cast<LinuxWindow::WindowData*>(userdata);
        if (!data || !data->event_callback) {
            return true;
        }

        switch (sdl_event->type) {
            case SDL_EVENT_KEY_DOWN: {
                KeyCode key = kas::sdl::sdl_to_native_key_code(sdl_event->key.scancode);
                if (key != 0) {
                    uint16_t repeat_count = sdl_event->key.repeat ? 1 : 0;
                    KeyPressedEvent event(key, repeat_count);
                    data->event_callback(event);
                }
                break;
            }
            case SDL_EVENT_KEY_UP: {
                KeyCode key = kas::sdl::sdl_to_native_key_code(sdl_event->key.scancode);
                if (key != 0) {
                    KeyReleasedEvent event(key);
                    data->event_callback(event);
                }
                break;
            }
            case SDL_EVENT_MOUSE_BUTTON_DOWN: {
                kas::MouseCode button = kas::sdl::sdl_to_native_mouse_code(sdl_event->button.button);
                if (button != static_cast<kas::MouseCode>(-1)) {
                    SDL_CaptureMouse(true);

                    MouseButtonPressedEvent event(button);
                    data->event_callback(event);
                }
                break;
            }
            case SDL_EVENT_MOUSE_BUTTON_UP: {
                kas::MouseCode button = kas::sdl::sdl_to_native_mouse_code(sdl_event->button.button);
                if (button != static_cast<kas::MouseCode>(-1)) {
                    if (SDL_GetMouseState(nullptr, nullptr) == 0) {
                        SDL_CaptureMouse(false);
                    }

                    MouseButtonReleasedEvent event(button);
                    data->event_callback(event);
                }
                break;
            }
            case SDL_EVENT_MOUSE_WHEEL: {
                float x_offset = sdl_event->wheel.x;
                float y_offset = sdl_event->wheel.y;

                if (sdl_event->wheel.direction == SDL_MOUSEWHEEL_FLIPPED) {
                    x_offset *= -1.0f;
                    y_offset *= -1.0f;
                }

                MouseScrolledEvent event(x_offset, y_offset);
                data->event_callback(event);
                break;
            }
            case SDL_EVENT_MOUSE_MOTION: {
                MouseMovedEvent event(sdl_event->motion.x, sdl_event->motion.y);
                data->event_callback(event);
                break;
            }
            case SDL_EVENT_QUIT:
            case SDL_EVENT_WINDOW_CLOSE_REQUESTED: {
                WindowCloseEvent event;
                data->event_callback(event);
                break;
            }
            case SDL_EVENT_WINDOW_RESIZED:
            case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED: {
                uint32_t width = static_cast<uint32_t>(sdl_event->window.data1);
                uint32_t height = static_cast<uint32_t>(sdl_event->window.data2);
                data->width = width;
                data->height = height;

                WindowResizeEvent event(width, height);
                data->event_callback(event);
                break;
            }
        }

        return true;
    }

    LinuxWindow::LinuxWindow(const WindowProps& props) {
        init(props);
    }

    LinuxWindow::~LinuxWindow() {
        shutdown();
    }

    void LinuxWindow::init(const WindowProps& props) {
        m_data.title = props.title;
        m_data.width = props.width;
        m_data.height = props.height;

        if (!s_sdl_initialized) {
            bool res = SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS);
            KAS_CORE_ASSERT(res, "SDL3 initialization failed");
        }

        KAS_CORE_INFO("Creating window {0} {1}x{2}", props.title, props.width, props.height);

        // for now just blindly add SDL_WINDOW_VULKAN
        m_handle = SDL_CreateWindow(
            m_data.title.c_str(),
            m_data.width, m_data.height,
            SDL_WINDOW_VULKAN | SDL_WINDOW_RESIZABLE
        );

        KAS_CORE_ASSERT(m_handle, "SDL3 window creation failed");

        SDL_AddEventWatch(on_sdl_event, &m_data);
    }

    void LinuxWindow::shutdown() {
        SDL_RemoveEventWatch(on_sdl_event, &m_data);


        SDL_DestroyWindow(m_handle);

        // TODO: don't blindly quit SDL
        SDL_Quit();
    }

    void LinuxWindow::on_update() {
        SDL_PumpEvents();
        SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);
    }

    void* LinuxWindow::get_native_handle() const {
        return static_cast<void*>(m_handle);
    }
}

#endif
