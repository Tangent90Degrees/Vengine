/**
 * Vengine application.cpp
 * Created by Victor Liu on 11/23/26.
 */

#include "application.h"
#include <stdexcept>

namespace Vengine {
    Application::Application() {
        // Create pipeline layout
        constexpr VkPipelineLayoutCreateInfo layout_info {
            .sType                  = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
            .pNext                  = nullptr,
            .flags                  = 0,
            .setLayoutCount         = 0,
            .pSetLayouts            = nullptr,
            .pushConstantRangeCount = 0,
            .pPushConstantRanges    = nullptr
        };
        if (
            vkCreatePipelineLayout(
                device_.device(), &layout_info, nullptr, &pipeline_layout_
            ) != VK_SUCCESS
        ) {
            throw std::runtime_error("Failed to create pipeline layout");
        }

        // Create pipeline
        PipelineConfig pipeline_config { swap_chain_.width(), swap_chain_.height() };
        pipeline_config.pipeline_layout = pipeline_layout_;
        pipeline_config.render_pass     = swap_chain_.render_pass();

        pipeline_ = std::make_unique<Pipeline>(
            device_,
            std::filesystem::path(SHADER_DIR) / "simple.vert.spv",
            std::filesystem::path(SHADER_DIR) / "simple.frag.spv",
            pipeline_config
        );

        // Create command buffers
    }

    Application::~Application() {
        vkDestroyPipelineLayout(device_.device(), pipeline_layout_, nullptr);
    }

    void Application::run() {
        while (!window_.should_close()) {
            glfwPollEvents();
        }
    }
}
