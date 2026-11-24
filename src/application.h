/**
 * Vengine application.h
 * Created by Victor Liu on 11/23/26.
 */

#ifndef VENGINE_APPLICATION_H
#define VENGINE_APPLICATION_H

#include "pipeline.h"
#include "window.h"
#include "device.h"

namespace Vengine {
    class Application {
    public:
        static constexpr int WIDTH  = 1280;
        static constexpr int HEIGHT = 720;

        void run();

    private:
        Window   window_ { WIDTH, HEIGHT, "Hello Vulkan" };
        Device   device_ { window_ };
        Pipeline pipeline_ {
            device_,
            std::filesystem::path(SHADER_DIR) / "simple.vert.spv",
            std::filesystem::path(SHADER_DIR) / "simple.frag.spv",
            Pipeline::default_config(WIDTH, HEIGHT)
        };
    };
}


#endif // VENGINE_APPLICATION_H
