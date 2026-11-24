//
// Created by Victor Liu on 11/23/26.
//

#include "application.h"

namespace Vengine {
    void Application::run() {
        while (!window_.should_close()) {
            glfwPollEvents();
        }
    }
}
