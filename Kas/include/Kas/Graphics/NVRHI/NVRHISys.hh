#pragma once

#include "Kas/Core/Defines.hh"
#include "Kas/Graphics/Buffer.hh"

#include <slang.h>
#include <slang-com-ptr.h>

#include <nvrhi/nvrhi.h>
#include <nvrhi/utils.h>

#include <stb_image.h>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;
using Slang::ComPtr;

namespace kas::nvrhi {

    class NvrhiMessageCallback : public ::nvrhi::IMessageCallback {
    public:
        void message(::nvrhi::MessageSeverity severity, const char* message_text) override {
            switch (severity) {
                case ::nvrhi::MessageSeverity::Info: KAS_CORE_TRACE("(NVRHI MC) {}", message_text);
                case ::nvrhi::MessageSeverity::Warning: KAS_CORE_WARN("(NVRHI MC) {}", message_text);
                case ::nvrhi::MessageSeverity::Error: KAS_CORE_ERROR("(NVRHI MC) {}", message_text);
                case ::nvrhi::MessageSeverity::Fatal: KAS_CORE_CRITICAL("(NVRHI MC) {}", message_text);
            }
        }
    };

    enum class ShaderTargetFormat {
        SPIRV,
        DXBC,
        DXIL
    };

    namespace utils {

        struct FormatInfo {
            SlangCompileTarget slang_target;
            const char* profile;
            const char* folder_and_ext;
        };

        ::nvrhi::Format shader_data_type_to_nvrhi_format(ShaderDataType type);

        std::vector<::nvrhi::VertexAttributeDesc> create_nvrhi_vertex_attributes(const BufferLayout& layout, uint32_t buffer_slot = 0, bool is_instanced = false);

        FormatInfo get_format_info(ShaderTargetFormat format);

        bool read_text_file(const fs::path& path, std::string& out_text);
        bool read_binary_file(const fs::path& path, std::vector<uint8_t>& out_data);

        bool write_binary_file(const fs::path& path, const void* data, size_t size);

    }

    bool compile_shader(
        slang::IGlobalSession* global_session,
        const fs::path& shader_path,
        const std::string& entry_point_name,
        ShaderTargetFormat format,
        std::vector<uint8_t>& out_bytecode
    );

    ::nvrhi::TextureHandle load_texture_from_file(
        ::nvrhi::IDevice* device,
        ::nvrhi::ICommandList* command_list,
        const std::string& filepath,
        bool is_srgb = true
    );

}
