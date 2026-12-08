add_library(Kas SHARED
    # src/Core
    src/Core/Application.cc
    src/Core/Log.cc

    # src/Event
    src/Event/Event.cc
    src/Event/ApplicationEvent.cc
    src/Event/KeyEvent.cc
    src/Event/MouseEvent.cc

    # src/Graphics
    src/Graphics/Shader.cc
    src/Graphics/Buffer.cc
    src/Graphics/Texture.cc
    src/Graphics/API.cc
    src/Graphics/CommandList.cc
    #           /NVRHI
    src/Graphics/NVRHI/NVRHISys.cc
    #           /Vulkan
    src/Graphics/Vulkan/VulkanUtils.cc
    src/Graphics/Vulkan/VulkanAPI.cc
    src/Graphics/Vulkan/VulkanInstance.cc
    src/Graphics/Vulkan/VulkanSurface.cc
    src/Graphics/Vulkan/VulkanDevice.cc
    src/Graphics/Vulkan/VulkanSwapChain.cc
    src/Graphics/Vulkan/VulkanCommandList.cc
    src/Graphics/Vulkan/VulkanShader.cc
    src/Graphics/Vulkan/VulkanBuffer.cc
    src/Graphics/Vulkan/VulkanTexture.cc

    # src/Layer
    src/Layer/Layer.cc
    src/Layer/LayerStack.cc

    # src/OS
    src/OS/Window.cc

    # src/Platform
    #           /Windows
    src/Platform/Windows/WindowsSys.cc
    src/Platform/Windows/WindowsWindow.cc
    #           /Linux
    src/Platform/Linux/LinuxSys.cc
    src/Platform/Linux/LinuxWindow.cc
)

target_link_libraries(Kas PRIVATE
    spdlog::spdlog
    Vulkan::Vulkan
    slang
    nvrhi_vk
    nvrhi
    stb::stb_image
    SDL3::SDL3
)

target_link_libraries(Kas PUBLIC glm::glm)

if(WIN32)
    target_link_libraries(Kas PRIVATE nvrhi_d3d12)
    target_compile_definitions(Kas PRIVATE
      UNICODE NOMINMAX
      VK_USE_PLATFORM_WIN32_KHR
    )
endif()

target_compile_definitions(Kas PRIVATE
    $<$<CONFIG:Debug>:KAS_DEBUG>
)

target_precompile_headers(Kas PRIVATE "include/kpch.hh")

target_compile_definitions(Kas PRIVATE
    KAS_BUILD_DLL

    GLM_FORCE_DEPTH_ZERO_TO_ONE
    GLM_FORCE_RADIANS
)

target_include_directories(Kas PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
