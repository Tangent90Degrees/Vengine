/**
 * Vengine application.h
 * Created by Victor Liu on 11/23/26.
 */

#ifndef VENGINE_APPLICATION_H
#define VENGINE_APPLICATION_H

#include <filesystem>
#include <memory>
#include "device.h"
#include "game_object.h"
#include "pipeline.h"
#include "swap_chain.h"
#include "window.h"

namespace Vengine {
    class Application {
    public:
        static constexpr int WIDTH  = 1080;
        static constexpr int HEIGHT = 720;

        Application();
        ~Application();

        Application(const Application &)            = delete;
        Application &operator=(const Application &) = delete;

        void run();

    private:
        Window window_ { WIDTH, HEIGHT, "Hello Vulkan" };
        Device device_ { window_ };

        std::unique_ptr<SwapChain>   swap_chain_;
        VkPipelineLayout             pipeline_layout_ = VK_NULL_HANDLE;
        std::unique_ptr<Pipeline>    pipeline_;
        std::vector<VkCommandBuffer> command_buffers_;
        std::vector<GameObject>      game_objects_;

        void create_pipeline();
        void create_pipeline_layout();
        void create_command_buffers();
        void free_command_buffers();
        void draw_frame();
        void recreate_swap_chain();
        void record_command_buffers(size_t img_index) const;
        void load_game_objects();
        void render_game_objects(VkCommandBuffer command_buffer) const;
    };
}

#endif // VENGINE_APPLICATION_H
