/**
 * Vengine pipeline.cpp
 * Created by Victor Liu on 11/23/26.
 */

#include "pipeline.h"

#include <fstream>
#include <iostream>
#include "model.h"

namespace Vengine {
    PipelineConfig::PipelineConfig() :
        viewport_info {
            .sType         = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
            .pNext         = nullptr,
            .flags         = 0,
            .viewportCount = 1,
            .pViewports    = nullptr,
            .scissorCount  = 1,
            .pScissors     = nullptr
        },
        input_assembly_info {
            .sType                  = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
            .pNext                  = nullptr,
            .flags                  = 0,
            .topology               = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
            .primitiveRestartEnable = VK_FALSE
        },
        rasterization_info {
            .sType                   = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
            .pNext                   = nullptr,
            .flags                   = 0,
            .depthClampEnable        = VK_FALSE,
            .rasterizerDiscardEnable = VK_FALSE,
            .polygonMode             = VK_POLYGON_MODE_FILL,
            .cullMode                = VK_CULL_MODE_NONE,
            .frontFace               = VK_FRONT_FACE_CLOCKWISE,
            .depthBiasEnable         = VK_FALSE,
            .depthBiasConstantFactor = 0.0F,
            .depthBiasClamp          = 0.0F,
            .depthBiasSlopeFactor    = 0.0F,
            .lineWidth               = 1.0F,
        },
        multisample_info {
            .sType                 = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
            .pNext                 = nullptr,
            .flags                 = 0,
            .rasterizationSamples  = VK_SAMPLE_COUNT_1_BIT,
            .sampleShadingEnable   = VK_FALSE,
            .minSampleShading      = 1.0F,
            .pSampleMask           = nullptr,
            .alphaToCoverageEnable = VK_FALSE,
            .alphaToOneEnable      = VK_FALSE
        },
        color_blend_attachment {
            .blendEnable         = VK_FALSE,
            .srcColorBlendFactor = VK_BLEND_FACTOR_ONE,
            .dstColorBlendFactor = VK_BLEND_FACTOR_ZERO,
            .colorBlendOp        = VK_BLEND_OP_ADD,
            .srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE,
            .dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO,
            .alphaBlendOp        = VK_BLEND_OP_ADD,
            .colorWriteMask      = VK_COLOR_COMPONENT_R_BIT |
                              VK_COLOR_COMPONENT_G_BIT |
                              VK_COLOR_COMPONENT_B_BIT |
                              VK_COLOR_COMPONENT_A_BIT
        },
        color_blend_info {
            .sType           = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
            .pNext           = nullptr,
            .flags           = 0,
            .logicOpEnable   = VK_FALSE,
            .logicOp         = VK_LOGIC_OP_COPY,
            .attachmentCount = 1,
            .pAttachments    = &color_blend_attachment,
            .blendConstants { 0.0F, 0.0F, 0.0F, 0.0F }
        },
        depth_stencil_info {
            .sType                 = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
            .pNext                 = nullptr,
            .flags                 = 0,
            .depthTestEnable       = VK_TRUE,
            .depthWriteEnable      = VK_TRUE,
            .depthCompareOp        = VK_COMPARE_OP_LESS,
            .depthBoundsTestEnable = VK_FALSE,
            .stencilTestEnable     = VK_FALSE,
            .front                 = {},
            .back                  = {},
            .minDepthBounds        = 0.0F,
            .maxDepthBounds        = 0.0F
        },
        dynamic_state_enables {
            VK_DYNAMIC_STATE_VIEWPORT,
            VK_DYNAMIC_STATE_SCISSOR,
        },
        dynamic_state_info {
            .sType             = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
            .pNext             = nullptr,
            .flags             = 0,
            .dynamicStateCount = static_cast<uint32_t>(dynamic_state_enables.size()),
            .pDynamicStates    = dynamic_state_enables.data(),
        } {
    }


    Pipeline::Pipeline(
        Device &                     device,
        const std::filesystem::path &vert_path,
        const std::filesystem::path &frag_path,
        const PipelineConfig &       config
    )
        : device_(device) {
        const auto vert_code = read_file(vert_path);
        const auto frag_code = read_file(frag_path);

        create_shader_module(vert_code, &vert_shader_module_);
        create_shader_module(frag_code, &frag_shader_module_);

        VkPipelineShaderStageCreateInfo shader_stages[2] {
            {
                .sType               = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                .pNext               = nullptr,
                .flags               = 0,
                .stage               = VK_SHADER_STAGE_VERTEX_BIT,
                .module              = vert_shader_module_,
                .pName               = "main",
                .pSpecializationInfo = nullptr
            },
            {
                .sType               = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                .pNext               = nullptr,
                .flags               = 0,
                .stage               = VK_SHADER_STAGE_FRAGMENT_BIT,
                .module              = frag_shader_module_,
                .pName               = "main",
                .pSpecializationInfo = nullptr
            }
        };

        auto binding_descriptions
            = Model::Vertex::binding_descriptions();
        auto attribute_descriptions
            = Model::Vertex::attribute_descriptions();

        VkPipelineVertexInputStateCreateInfo vertex_input_info {
            .sType                           = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
            .pNext                           = nullptr,
            .flags                           = 0,
            .vertexBindingDescriptionCount   = static_cast<uint32_t>(binding_descriptions.size()),
            .pVertexBindingDescriptions      = binding_descriptions.data(),
            .vertexAttributeDescriptionCount = static_cast<uint32_t>(attribute_descriptions.size()),
            .pVertexAttributeDescriptions    = attribute_descriptions.data()
        };

        const VkGraphicsPipelineCreateInfo pipeline_info {
            .sType               = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
            .pNext               = nullptr,
            .flags               = 0,
            .stageCount          = 2,
            .pStages             = shader_stages,
            .pVertexInputState   = &vertex_input_info,
            .pInputAssemblyState = &config.input_assembly_info,
            .pTessellationState  = nullptr,
            .pViewportState      = &config.viewport_info,
            .pRasterizationState = &config.rasterization_info,
            .pMultisampleState   = &config.multisample_info,
            .pDepthStencilState  = &config.depth_stencil_info,
            .pColorBlendState    = &config.color_blend_info,
            .pDynamicState       = &config.dynamic_state_info,
            .layout              = config.pipeline_layout,
            .renderPass          = config.render_pass,
            .subpass             = config.subpass,
            .basePipelineHandle  = VK_NULL_HANDLE,
            .basePipelineIndex   = -1
        };

        if (
            vkCreateGraphicsPipelines(
                device.device(),
                VK_NULL_HANDLE,
                1,
                &pipeline_info,
                nullptr,
                &gfx_pipeline_
            ) != VK_SUCCESS) {
            throw std::runtime_error("Failed to create graphics pipeline");
        }
    }


    Pipeline::~Pipeline() {
        vkDestroyShaderModule(device_.device(), vert_shader_module_, nullptr);
        vkDestroyShaderModule(device_.device(), frag_shader_module_, nullptr);
        vkDestroyPipeline(device_.device(), gfx_pipeline_, nullptr);
    }


    void Pipeline::bind(const VkCommandBuffer command_buffer) const {
        vkCmdBindPipeline(
            command_buffer, VK_PIPELINE_BIND_POINT_GRAPHICS, gfx_pipeline_
        );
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
            .flags    = 0,
            .codeSize = code.size(),
            .pCode    = reinterpret_cast<const uint32_t *>(code.data())
        };

        if (vkCreateShaderModule(device_.device(), &create_info, nullptr, shader_module)
            != VK_SUCCESS) {
            throw std::runtime_error("Failed to create shader module");
        }
    }
}
