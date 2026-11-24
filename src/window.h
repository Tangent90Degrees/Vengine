/**
 * Vengine window.h
 * Created by Victor Liu on 11/23/26.
 */

#ifndef VENGINE_WINDOW_H
#define VENGINE_WINDOW_H

#include <string>
#include <vulkan/vulkan.h>

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

namespace Vengine {
    class Window {
    public:
        /**
         * Creates a window with GLFW initialized.
         * @param width The width of this window
         * @param height The height of this window
         * @param title The text displayed in the title bar
         */
        Window(int width, int height, std::string title);
        ~Window();

        Window(const Window &)            = delete;
        Window &operator=(const Window &) = delete;

        [[nodiscard]] bool should_close() const { return glfwWindowShouldClose(window_); }

        void create_window_surface(VkInstance instance, VkSurfaceKHR *surface) const;

    private:
        GLFWwindow *window_;
        std::string title_;
        const int   width_;
        const int   height_;
    };
}


#endif // VENGINE_WINDOW_H
