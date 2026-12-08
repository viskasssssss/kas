#pragma once

#include "Kas/Core/Defines.hh"

#ifdef KAS_PLATFORM_LINUX

#include "Kas/Input/KeyCode.hh"
#include "Kas/Input/MouseCode.hh"

#include <SDL3/SDL.h>

namespace kas::sdl {
    KeyCode sdl_to_native_key_code(SDL_Scancode scancode);
    MouseCode sdl_to_native_mouse_code(uint8_t button);
}

#endif
