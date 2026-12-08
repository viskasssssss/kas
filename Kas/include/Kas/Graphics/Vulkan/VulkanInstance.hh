#pragma once

#include "Kas/Core/Defines.hh"

#include <vulkan/vulkan.h>

namespace kas::vulkan {
    class Instance {
        friend class Device;
    public:
        Instance(const std::string& app_name);
        ~Instance();

        VkInstance raw() const { return m_instance; }

        static Scope<Instance> create(const std::string& app_name) {
            return create_scope<Instance>(app_name);
        }
    private:
        void setup_debug_messenger();
    private:
        VkInstance m_instance = nullptr;
        VkDebugUtilsMessengerEXT m_debug_messenger = nullptr;
    };
}