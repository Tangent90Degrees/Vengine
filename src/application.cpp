/**
 * Vengine application.cpp
 * Created by Victor Liu on 11/23/26.
 */

#include <stdexcept>

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include "application.h"

namespace Vengine {
    namespace {
        struct SimplePushConstantData {
            glm::mat2 transform { 1.F };
            glm::vec2 offset;
            alignas(16)
            glm::vec3 color;
        };
    }

    Application::Application() {
        load_game_objects();
        create_pipeline_layout();
        recreate_swap_chain();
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
        assert(swap_chain_ != nullptr && "Cannot create pipeline before swap chain");
        assert(pipeline_layout_ != nullptr && "Cannot create pipeline before pipeline layout");

        PipelineConfig pipeline_config;
        pipeline_config.pipeline_layout = pipeline_layout_;
        pipeline_config.render_pass     = swap_chain_->render_pass();

        pipeline_ = std::make_unique<Pipeline>(
            device_,
            std::filesystem::path(SHADER_DIR) / "simple.vert.spv",
            std::filesystem::path(SHADER_DIR) / "simple.frag.spv",
            pipeline_config
        );
    }


    void Application::create_pipeline_layout() {
        VkPushConstantRange push_constant_range {
            .stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
            .offset     = 0,
            .size       = sizeof(SimplePushConstantData)
        };

        const VkPipelineLayoutCreateInfo layout_info {
            .sType                  = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
            .pNext                  = nullptr,
            .flags                  = 0,
            .setLayoutCount         = 0,
            .pSetLayouts            = nullptr,
            .pushConstantRangeCount = 1,
            .pPushConstantRanges    = &push_constant_range
        };

        if (
            vkCreatePipelineLayout(
                device_.device(), &layout_info, nullptr, &pipeline_layout_
            ) != VK_SUCCESS
        ) {
            throw std::runtime_error("Failed to create pipeline layout");
        }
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

    void Application::free_command_buffers() {
        vkFreeCommandBuffers(
            device_.device(),
            device_.command_pool(),
            static_cast<uint32_t>(command_buffers_.size()),
            command_buffers_.data()
        );
        command_buffers_.clear();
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

        if (swap_chain_ == nullptr) {
            swap_chain_ = std::make_unique<SwapChain>(device_, extent);
        } else {
            swap_chain_ = std::make_unique<SwapChain>(device_, extent, std::move(swap_chain_));
            if (swap_chain_->image_count() != command_buffers_.size()) {
                free_command_buffers();
                create_command_buffers();
            }
        }

        // If render pass compatible do nothing else
        create_pipeline();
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
        clear_values[0].color        = { { 0.01F, 0.01F, 0.01F, 1.0F } };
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

        const VkViewport viewport {
            .x        = 0.0F,
            .y        = 0.0F,
            .width    = static_cast<float>(swap_chain_->swap_chain_extent().width),
            .height   = static_cast<float>(swap_chain_->swap_chain_extent().height),
            .minDepth = 0.0F,
            .maxDepth = 1.0F
        };
        const VkRect2D scissor {
            .offset { .x = 0, .y = 0 },
            .extent = swap_chain_->swap_chain_extent()
        };
        vkCmdSetViewport(command_buffers_[img_index], 0, 1, &viewport);
        vkCmdSetScissor(command_buffers_[img_index], 0, 1, &scissor);

        render_game_objects(command_buffers_[img_index]);

        vkCmdEndRenderPass(command_buffers_[img_index]);
        if (vkEndCommandBuffer(command_buffers_[img_index]) != VK_SUCCESS) {
            throw std::runtime_error("Failed to record command buffer");
        }
    }


    void Application::load_game_objects() {
        std::vector<Model::Vertex> vertices {
            {
                .position { 0.F, -0.5F },
                .color { 1.F, 0.F, 0.F }
            },
            {
                .position = { 0.5F, 0.5F },
                .color { 0.F, 1.F, 0.F }
            },
            {
                .position = { -0.5F, 0.5F },
                .color { 0.F, 0.F, 1.F }
            }
        };
        const auto model = std::make_shared<Model>(device_, vertices);

        auto triangle  = GameObject::create();
        triangle.model = model;
        triangle.color = { .1F, .8F, .1F };

        triangle.transform.translation.x = .2F;
        triangle.transform.scale         = { 2.F, .5F };
        triangle.transform.rotation      = .25F * glm::two_pi<float>();

        game_objects_.push_back(std::move(triangle));
    }


    void Application::render_game_objects(const VkCommandBuffer command_buffer) const {
        pipeline_->bind(command_buffer);

        for (const auto &obj : game_objects_) {
            SimplePushConstantData push {
                .transform = obj.transform.mat(),
                .offset    = obj.transform.translation,
                .color     = obj.color
            };
            vkCmdPushConstants(
                command_buffer,
                pipeline_layout_,
                VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
                0,
                sizeof(SimplePushConstantData),
                &push
            );
            obj.model->bind(command_buffer);
            obj.model->draw(command_buffer);
        }
    }
}
