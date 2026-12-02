/**
 * Vengine window.cpp
 * Created by Victor Liu on 11/23/26.
 */

#include "window.h"

namespace Vengine {
    Window::Window(const int width, const int height, std::string title)
        : title_(std::move(title)), width_(width), height_(height) {
        glfwInit();
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

        window_ = glfwCreateWindow(width_, height_, title_.c_str(), nullptr, nullptr);
        glfwSetWindowUserPointer(window_, this);
        glfwSetFramebufferSizeCallback(window_, framebuffer_resize_callback);
    }


    Window::~Window() {
        glfwDestroyWindow(window_);
        glfwTerminate();
    }


    void Window::create_window_surface(const VkInstance instance, VkSurfaceKHR *surface) const {
        if (glfwCreateWindowSurface(instance, window_, nullptr, surface) != VK_SUCCESS) {
            throw std::runtime_error("Failed to create window surface");
        }
    }


    void Window::framebuffer_resize_callback(GLFWwindow *window, const int width, const int height) {
        const auto window_ptr = static_cast<Window *>(glfwGetWindowUserPointer(window));

        window_ptr->framebuffer_resized_ = true;
        window_ptr->width_               = width;
        window_ptr->height_              = height;
    }
}
