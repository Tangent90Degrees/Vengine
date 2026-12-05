/**
 * Vengine application.h
 * Created by Victor Liu on 11/23/26.
 */

#ifndef VENGINE_APPLICATION_H
#define VENGINE_APPLICATION_H

#include <filesystem>

#include "device.h"
#include "game_object.h"
#include "renderer.h"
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
        Window   window_ { WIDTH, HEIGHT, "Hello Vulkan" };
        Device   device_ { window_ };
        Renderer renderer_ { window_, device_ };

        std::vector<GameObject> game_objects_;

        void load_game_objects();
    };
}

#endif // VENGINE_APPLICATION_H
