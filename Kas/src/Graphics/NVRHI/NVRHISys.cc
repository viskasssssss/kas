#include "kpch.hh"

#include "Kas/Graphics/NVRHI/NVRHISys.hh"
#include "Kas/Core/Defines.hh"

#include <slang.h>
#include <slang-com-ptr.h>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cstring>

namespace fs = std::filesystem;
using Slang::ComPtr;

namespace kas::nvrhi {

    namespace utils {

        ::nvrhi::Format shader_data_type_to_nvrhi_format(ShaderDataType type) {
            switch (type)
            {
                case ShaderDataType::Float:    return ::nvrhi::Format::R32_FLOAT;
                case ShaderDataType::Float2:   return ::nvrhi::Format::RG32_FLOAT;
                case ShaderDataType::Float3:   return ::nvrhi::Format::RGB32_FLOAT;
                case ShaderDataType::Float4:   return ::nvrhi::Format::RGBA32_FLOAT;
                case ShaderDataType::Mat3:     return ::nvrhi::Format::RGB32_FLOAT;
                case ShaderDataType::Mat4:     return ::nvrhi::Format::RGBA32_FLOAT;
                case ShaderDataType::Int:      return ::nvrhi::Format::R32_SINT;
                case ShaderDataType::Int2:     return ::nvrhi::Format::RG32_SINT;
                case ShaderDataType::Int3:     return ::nvrhi::Format::RGB32_SINT;
                case ShaderDataType::Int4:     return ::nvrhi::Format::RGBA32_SINT;
                case ShaderDataType::Bool:     return ::nvrhi::Format::R8_UINT;
            }

            KAS_CORE_ASSERT(false, "Unknown ShaderDataType");
            return ::nvrhi::Format::UNKNOWN;
        }

        std::vector<::nvrhi::VertexAttributeDesc> create_nvrhi_vertex_attributes(const BufferLayout& layout, uint32_t buffer_slot, bool is_instanced) {
            std::vector<::nvrhi::VertexAttributeDesc> attributes;
            uint32_t stride = layout.get_stride();

            for (const auto& element : layout)
            {
                switch (element.type)
                {
                    case ShaderDataType::Mat3:
                    case ShaderDataType::Mat4:
                    {
                        uint32_t count = element.get_component_count();
                        uint32_t rowSize = sizeof(float) * count;
                        ::nvrhi::Format format = shader_data_type_to_nvrhi_format(element.type);

                        for (uint32_t i = 0; i < count; i++)
                        {
                            auto desc = ::nvrhi::VertexAttributeDesc()
                                .setName(element.name)
                                .setFormat(format)
                                .setBufferIndex(buffer_slot)
                                .setOffset(static_cast<uint32_t>(element.offset + rowSize * i))
                                .setElementStride(stride)
                                .setArraySize(1)
                                .setIsInstanced(is_instanced);

                            attributes.push_back(desc);
                        }
                        break;
                    }
                    default:
                    {
                        auto desc = ::nvrhi::VertexAttributeDesc()
                            .setName(element.name)
                            .setFormat(shader_data_type_to_nvrhi_format(element.type))
                            .setBufferIndex(buffer_slot)
                            .setOffset(static_cast<uint32_t>(element.offset))
                            .setElementStride(stride)
                            .setArraySize(1)
                            .setIsInstanced(is_instanced);

                        attributes.push_back(desc);
                        break;
                    }
                }
            }

            return attributes;
        }

        FormatInfo get_format_info(ShaderTargetFormat format) {
            switch (format) {
                case ShaderTargetFormat::SPIRV:
                    return { SLANG_SPIRV, "spirv_1_5", "spirv" };
                case ShaderTargetFormat::DXBC:
                    return { SLANG_DXBC, "sm_5_0", "dxbc" };
                case ShaderTargetFormat::DXIL:
                    return { SLANG_DXIL, "sm_6_0", "dxil" };
            }
            return { SLANG_SPIRV, "spirv_1_5", "spirv" };
        }

        bool read_text_file(const fs::path& path, std::string& out_text) {
            std::ifstream file(path, std::ios::in | std::ios::binary);
            if (!file) return false;
            out_text.assign((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
            return true;
        }

        bool read_binary_file(const fs::path& path, std::vector<uint8_t>& out_data) {
            std::ifstream file(path, std::ios::in | std::ios::binary | std::ios::ate);
            if (!file) return false;
            const auto size = file.tellg();
            if (size <= 0) return false;
            out_data.resize(static_cast<size_t>(size));
            file.seekg(0, std::ios::beg);
            file.read(reinterpret_cast<char*>(out_data.data()), size);
            return true;
        }

        bool write_binary_file(const fs::path& path, const void* data, size_t size) {
            std::ofstream file(path, std::ios::out | std::ios::binary);
            if (!file) return false;
            file.write(reinterpret_cast<const char*>(data), static_cast<std::streamsize>(size));
            return file.good();
        }

    }

    bool compile_shader(
        slang::IGlobalSession* global_session,
        const fs::path& shader_path,
        const std::string& entry_point_name,
        ShaderTargetFormat format,
        std::vector<uint8_t>& out_bytecode
    ) {
        if (!global_session) return false;

        std::string current_source;
        if (!utils::read_text_file(shader_path, current_source)) {

            KAS_CORE_ERROR("Failed to read shader file: {}", shader_path);
            return false;
        }

        const auto fmt_info = utils::get_format_info(format);
        const std::string base_name = shader_path.stem().string();
        const std::string cache_key = base_name + "_" + entry_point_name;

        const fs::path cache_dir = fs::path(".cache") / "shader" / fmt_info.folder_and_ext;
        const fs::path cached_bin_path = cache_dir / (cache_key + "." + fmt_info.folder_and_ext);
        const fs::path cached_orig_path = cache_dir / ("orig-" + cache_key + ".slang");

        if (fs::exists(cached_bin_path) && fs::exists(cached_orig_path)) {
            std::string cached_source;
            if (utils::read_text_file(cached_orig_path, cached_source) && cached_source == current_source) {
                if (utils::read_binary_file(cached_bin_path, out_bytecode)) {
                    return true;
                }
            }
        }

        slang::TargetDesc target_desc = {};
        target_desc.format = fmt_info.slang_target;
        target_desc.profile = global_session->findProfile(fmt_info.profile);

        std::string parent_dir_str = shader_path.parent_path().string();
        const char* search_paths[] = { parent_dir_str.c_str() };

        slang::SessionDesc session_desc = {};
        session_desc.targets = &target_desc;
        session_desc.targetCount = 1;
        session_desc.searchPaths = parent_dir_str.empty() ? nullptr : search_paths;
        session_desc.searchPathCount = parent_dir_str.empty() ? 0 : 1;

        ComPtr<slang::ISession> session;
        if (SLANG_FAILED(global_session->createSession(session_desc, session.writeRef()))) {
            return false;
        }

        ComPtr<slang::IBlob> diagnostics;
        slang::IModule* module = session->loadModuleFromSourceString(
            base_name.c_str(),
            shader_path.string().c_str(),
            current_source.c_str(),
            diagnostics.writeRef()
        );

        if (diagnostics && diagnostics->getBufferSize() > 0) {
            KAS_CORE_ERROR(
                "\n{}",
                static_cast<const char*>(diagnostics->getBufferPointer())
            );
        }
        if (!module) return false;

        ComPtr<slang::IEntryPoint> entry_point;
        if (SLANG_FAILED(module->findEntryPointByName(entry_point_name.c_str(), entry_point.writeRef()))) {
            std::cerr << "SLANG: Entry point not found: " << entry_point_name << "\n";
            return false;
        }

        slang::IComponentType* components[] = { module, entry_point };
        ComPtr<slang::IComponentType> program;
        session->createCompositeComponentType(components, 2, program.writeRef());

        ComPtr<slang::IComponentType> linked_program;
        program->link(linked_program.writeRef(), diagnostics.writeRef());
        if (!linked_program) return false;

        ComPtr<slang::IBlob> code_blob;
        if (SLANG_FAILED(linked_program->getEntryPointCode(0, 0, code_blob.writeRef(), diagnostics.writeRef()))) {
            return false;
        }

        const size_t code_size = code_blob->getBufferSize();
        out_bytecode.resize(code_size);
        std::memcpy(out_bytecode.data(), code_blob->getBufferPointer(), code_size);

        std::error_code ec;
        fs::create_directories(cache_dir, ec);
        utils::write_binary_file(cached_bin_path, out_bytecode.data(), out_bytecode.size());
        utils::write_binary_file(cached_orig_path, current_source.data(), current_source.size());

        return true;
    }

    ::nvrhi::TextureHandle load_texture_from_file(
        ::nvrhi::IDevice* device,
        ::nvrhi::ICommandList* command_list,
        const std::string& filepath,
        bool is_srgb)
    {
        int width = 0;
        int height = 0;
        int channels = 0;

        stbi_set_flip_vertically_on_load(true);
        stbi_uc* pixels = stbi_load(filepath.c_str(), &width, &height, &channels, STBI_rgb_alpha);
        if (!pixels)
        {
            KAS_CORE_ERROR("Failed to load texture image: {}", filepath);
            return nullptr;
        }

        ::nvrhi::TextureDesc desc;
        desc.width = static_cast<uint32_t>(width);
        desc.height = static_cast<uint32_t>(height);
        desc.format = is_srgb ? ::nvrhi::Format::SRGBA8_UNORM : ::nvrhi::Format::RGBA8_UNORM;
        desc.debugName = filepath;
        desc.initialState = ::nvrhi::ResourceStates::ShaderResource;
        desc.keepInitialState = true;

        ::nvrhi::TextureHandle texture = device->createTexture(desc);
        if (!texture)
        {
            stbi_image_free(pixels);
            KAS_CORE_ERROR("Failed to create texture: {}", filepath);
            return nullptr;
        }

        const size_t rowPitch = static_cast<size_t>(width) * 4;

        command_list->open();
        command_list->writeTexture(
            texture,
            /* arraySlice = */ 0,
            /* mipLevel = */ 0,
            pixels,
            rowPitch
        );
        command_list->close();
        device->executeCommandList(command_list);

        stbi_image_free(pixels);

        return texture;
    }

}
