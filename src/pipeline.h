/**
 * Vengine pipeline.h
 * Created by Victor Liu on 11/23/26.
 */

#ifndef VENGINE_PIPELINE_H
#define VENGINE_PIPELINE_H

#include <filesystem>
#include "device.h"

namespace Vengine {
    struct PipelineConfig {
    };

    class Pipeline {
    public:
        Pipeline(
            Device &                     device,
            const std::filesystem::path &vert_path,
            const std::filesystem::path &frag_path,
            const PipelineConfig &       config
        );

        ~Pipeline();

        Pipeline(const Pipeline &)            = delete;
        Pipeline &operator=(const Pipeline &) = delete;

        static PipelineConfig default_config(uint32_t width, uint32_t height);

    private:
        Device &device_;

        VkPipeline     gfx_pipeline_       = nullptr;
        VkShaderModule vert_shader_module_ = nullptr;
        VkShaderModule frag_shader_module_ = nullptr;

        static std::vector<char> read_file(const std::filesystem::path &path);

        void create_shader_module(const std::vector<char> &code, VkShaderModule *shader_module) const;
    };
}

#endif //VENGINE_PIPELINE_H
