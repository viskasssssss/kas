#pragma once

#if defined(KAS_PLATFORM_WINDOWS) || defined(KAS_PLATFORM_LINUX)

extern kas::Application* kas::CreateApplication();

int main() {
    kas::Log::init();
    KAS_INFO("Initialized logging");

    kas::Application* app = kas::CreateApplication();
    app->run();
    delete app;
}

#endif
