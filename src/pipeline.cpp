/**
 * Vengine pipeline.cpp
 * Created by Victor Liu on 11/23/26.
 */

#include "pipeline.h"
#include <fstream>
#include <iostream>

namespace Vengine {
    Pipeline::Pipeline(
        Device &                     device,
        const std::filesystem::path &vert_path,
        const std::filesystem::path &frag_path,
        const PipelineConfig &       config
    ) : device_(device) {
        const auto vert_code = read_file(vert_path);
        const auto frag_code = read_file(frag_path);

        std::cout << "Vertex shader code size: " << vert_code.size() << std::endl;
        std::cout << "Fragment shader code size: " << frag_code.size() << std::endl;
    }

    Pipeline::~Pipeline() = default;

    PipelineConfig Pipeline::default_config(uint32_t width, uint32_t height) {
        PipelineConfig config;
        return config;
    }


    std::vector<char> Pipeline::read_file(const std::filesystem::path &path) {
        std::ifstream file(path, std::ios::ate | std::ios::binary);
        if (!file.is_open()) {
            throw std::runtime_error("Failed to open file: " + path.string());
        }

        const std::streamsize file_size = file.tellg();
        std::vector<char>     buffer(file_size);

        file.seekg(0);
        file.read(buffer.data(), file_size);

        file.close();
        return buffer;
    }


    void Pipeline::create_shader_module(
        const std::vector<char> &code,
        VkShaderModule *         shader_module
    ) const {
        const VkShaderModuleCreateInfo create_info = {
            .sType    = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
            .pNext    = nullptr,
            .codeSize = code.size(),
            .pCode    = reinterpret_cast<const uint32_t *>(code.data())
        };

        if (vkCreateShaderModule(device_.device(), &create_info, nullptr, shader_module)
            != VK_SUCCESS) {
            throw std::runtime_error("Failed to create shader module");
        }
    }
}
