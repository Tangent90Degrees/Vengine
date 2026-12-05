/**
 * Vengine application.cpp
 * Created by Victor Liu on 11/23/26.
 */

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include "application.h"
#include "simple_render_system.h"

namespace Vengine {
    Application::Application() {
        load_game_objects();
    }

    Application::~Application() = default;

    void Application::run() {
        const SimpleRenderSystem simple_render_system {
            device_, renderer_.swap_chain_render_pass()
        };

        while (!window_.should_close()) {
            glfwPollEvents();

            if (const auto command_buffer = renderer_.begin_frame()) {
                // begin offscreen shadow pass
                // render shadow casting objects
                // end offscreen shadow pass

                renderer_.begin_swap_chain_render_pass(command_buffer);
                simple_render_system.render_game_objects(command_buffer, game_objects_);
                renderer_.end_swap_chain_render_pass(command_buffer);
                renderer_.end_frame();
            }
        }
        vkDeviceWaitIdle(device_.device());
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
}
