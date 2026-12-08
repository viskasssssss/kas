#include "kpch.hh"
#include "Kas/Graphics/Vulkan/VulkanInstance.hh"
#include "Kas/Graphics/Vulkan/VulkanUtils.hh"

#include <vulkan/vulkan.h>

namespace kas::vulkan {

    Instance::Instance(const std::string& app_name) {
        if (utils::enable_validation_layers && !utils::check_validation_layer_support()) {
            KAS_CORE_ASSERT(false, "(Vulkan) Validation layers requested, but not available");
            return;
        }

        VkApplicationInfo app_info{};
        app_info.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        app_info.pApplicationName = app_name.c_str();
        app_info.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
        app_info.pEngineName = "Kas Engine";
        app_info.engineVersion = VK_MAKE_VERSION(1, 0, 0);
        app_info.apiVersion = VK_API_VERSION_1_3;

        VkInstanceCreateInfo create_info{};
        create_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        create_info.pApplicationInfo = &app_info;

        auto extensions = utils::get_required_extensions();
        create_info.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
        create_info.ppEnabledExtensionNames = extensions.data();

        VkDebugUtilsMessengerCreateInfoEXT debug_create_info{};
        if (utils::enable_validation_layers) {
            create_info.enabledLayerCount = static_cast<uint32_t>(utils::validation_layers.size());
            create_info.ppEnabledLayerNames = utils::validation_layers.data();

            utils::populate_debug_messenger_create_info(debug_create_info);
            create_info.pNext = (VkDebugUtilsMessengerCreateInfoEXT*) &debug_create_info;
        } else {
            create_info.enabledLayerCount = 0;

            create_info.pNext = nullptr;
        }

        if (vkCreateInstance(&create_info, nullptr, &m_instance) != VK_SUCCESS) {
            KAS_CORE_ASSERT(false, "(Vulkan) Instance creation failed");
            return;
        }

        setup_debug_messenger();
    }

    Instance::~Instance() {
        if (utils::enable_validation_layers) 
            utils::destroy_debug_utils_messenger_ext(m_instance, m_debug_messenger, nullptr);

        vkDestroyInstance(m_instance, nullptr);
    }

    void Instance::setup_debug_messenger() {
        if (!utils::enable_validation_layers) return;

        VkDebugUtilsMessengerCreateInfoEXT create_info;
        utils::populate_debug_messenger_create_info(create_info);

        if (utils::create_debug_utils_messenger_ext(m_instance, &create_info, nullptr, &m_debug_messenger) != VK_SUCCESS) {
            KAS_CORE_ASSERT(false, "Debug messenger setup failed");
            return;
        }
    }
}