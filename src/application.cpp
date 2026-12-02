/**
 * Vengine application.cpp
 * Created by Victor Liu on 11/23/26.
 */

#include "application.h"
#include <stdexcept>

namespace Vengine {
    Application::Application() {
        load_model();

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
        recreate_swap_chain();

        // Create command buffers
        create_command_buffers();
    }

    Application::~Application() {
        vkDestroyPipelineLayout(device_.device(), pipeline_layout_, nullptr);
    }

    void Application::run() {
        while (!window_.should_close()) {
            glfwPollEvents();
            draw_frame();
        }
        vkDeviceWaitIdle(device_.device());
    }


    void Application::create_pipeline() {
        PipelineConfig pipeline_config { swap_chain_->width(), swap_chain_->height() };
        pipeline_config.pipeline_layout = pipeline_layout_;
        pipeline_config.render_pass     = swap_chain_->render_pass();

        pipeline_ = std::make_unique<Pipeline>(
            device_,
            std::filesystem::path(SHADER_DIR) / "simple.vert.spv",
            std::filesystem::path(SHADER_DIR) / "simple.frag.spv",
            pipeline_config
        );
    }


    void Application::create_command_buffers() {
        command_buffers_.resize(swap_chain_->image_count());

        const VkCommandBufferAllocateInfo alloc_info {
            .sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
            .pNext              = nullptr,
            .commandPool        = device_.command_pool(),
            .level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
            .commandBufferCount = static_cast<uint32_t>(command_buffers_.size())
        };

        if (
            vkAllocateCommandBuffers(
                device_.device(), &alloc_info, command_buffers_.data()
            ) != VK_SUCCESS
        ) {
            throw std::runtime_error("Failed to allocate command buffers");
        }
    }


    void Application::load_model() {
        std::vector<Model::Vertex> vertices {
            {
                .position { 0.0F, -0.5F },
                .color { 1.0F, 0.0F, 0.0F }
            },
            {
                .position = { 0.5F, 0.5F },
                .color { 0.0F, 1.0F, 0.0F }
            },
            {
                .position = { -0.5F, 0.5F },
                .color { 0.0F, 0.0F, 1.0F }
            }
        };
        model_ = std::make_unique<Model>(device_, vertices);
    }


    void Application::draw_frame() {
        uint32_t img_index;
        auto     res = swap_chain_->acquire_next_image(&img_index);

        if (res == VK_ERROR_OUT_OF_DATE_KHR) {
            recreate_swap_chain();
            return;
        }

        if (res != VK_SUCCESS && res != VK_SUBOPTIMAL_KHR) {
            throw std::runtime_error("Failed to acquire framebuffer image");
        }

        record_command_buffers(img_index);
        res = swap_chain_->submit_command_buffers(&command_buffers_[img_index], &img_index);
        if (res == VK_ERROR_OUT_OF_DATE_KHR || res == VK_SUBOPTIMAL_KHR || window_.was_resized()) {
            window_.reset_window_resized_flag();
            recreate_swap_chain();
            return;
        }

        if (res != VK_SUCCESS) {
            throw std::runtime_error("Failed to submit command buffer");
        }
    }


    void Application::recreate_swap_chain() {
        auto extent = window_.extent();
        while (extent.width == 0 || extent.height == 0) {
            extent = window_.extent();
            glfwWaitEvents();
        }

        vkDeviceWaitIdle(device_.device());
        swap_chain_ = std::make_unique<SwapChain>(device_, extent);
        create_pipeline();

        if (!command_buffers_.empty()) {
            vkFreeCommandBuffers(
                device_.device(),
                device_.command_pool(),
                static_cast<uint32_t>(command_buffers_.size()),
                command_buffers_.data()
            );
            command_buffers_.clear();
        }
        create_command_buffers();
    }


    void Application::record_command_buffers(const size_t img_index) const {
        constexpr VkCommandBufferBeginInfo begin_info {
            .sType            = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
            .pNext            = nullptr,
            .flags            = 0,
            .pInheritanceInfo = nullptr
        };
        if (vkBeginCommandBuffer(command_buffers_[img_index], &begin_info) != VK_SUCCESS) {
            throw std::runtime_error("Failed to begin recording command buffer");
        }

        std::array<VkClearValue, 2> clear_values {};
        clear_values[0].color        = { { 0.1F, 0.1F, 0.1F, 0.1F } };
        clear_values[1].depthStencil = { .depth = 1.0F, .stencil = 0 };

        const VkRenderPassBeginInfo render_pass_begin_info {
            .sType       = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
            .pNext       = nullptr,
            .renderPass  = swap_chain_->render_pass(),
            .framebuffer = swap_chain_->frame_buffer(img_index),
            .renderArea {
                .offset { .x = 0, .y = 0 },
                .extent = swap_chain_->swap_chain_extent()
            },
            .clearValueCount = static_cast<uint32_t>(clear_values.size()),
            .pClearValues    = clear_values.data()
        };

        vkCmdBeginRenderPass(
            command_buffers_[img_index], &render_pass_begin_info, VK_SUBPASS_CONTENTS_INLINE
        );

        pipeline_->bind(command_buffers_[img_index]);
        model_->bind(command_buffers_[img_index]);
        model_->draw(command_buffers_[img_index]);

        vkCmdEndRenderPass(command_buffers_[img_index]);
        if (vkEndCommandBuffer(command_buffers_[img_index]) != VK_SUCCESS) {
            throw std::runtime_error("Failed to record command buffer");
        }
    }
}
