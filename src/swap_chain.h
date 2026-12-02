#pragma once

#include <vector>
#include <vulkan/vulkan.h>
#include "device.h"

namespace Vengine {
    class SwapChain {
    public:
        static constexpr int MAX_FRAMES_IN_FLIGHT = 2;

        SwapChain(Device &deviceRef, VkExtent2D windowExtent);
        ~SwapChain();

        SwapChain(const SwapChain &)            = delete;
        SwapChain &operator=(const SwapChain &) = delete;

        [[nodiscard]] VkFramebuffer frame_buffer(const size_t index) const {
            return swap_chain_framebuffers_[index];
        }

        [[nodiscard]] VkRenderPass render_pass() const {
            return render_pass_;
        }

        [[nodiscard]] VkImageView image_view(const size_t index) const {
            return swap_chain_image_views_[index];
        }

        size_t     imageCount() { return swap_chain_images_.size(); }
        VkFormat   getSwapChainImageFormat() { return swap_chain_image_format_; }
        VkExtent2D getSwapChainExtent() { return swap_chain_extent_; }
        uint32_t   width() { return swap_chain_extent_.width; }
        uint32_t   height() { return swap_chain_extent_.height; }

        float extentAspectRatio() {
            return static_cast<float>(swap_chain_extent_.width) / static_cast<float>(swap_chain_extent_.height);
        }

        VkFormat findDepthFormat();

        VkResult acquireNextImage(uint32_t *imageIndex);
        VkResult submitCommandBuffers(const VkCommandBuffer *buffers, uint32_t *imageIndex);

    private:
        void create_swap_chain();
        void createImageViews();
        void createDepthResources();
        void createRenderPass();
        void createFramebuffers();
        void createSyncObjects();

        // Helper functions
        static VkSurfaceFormatKHR choose_swap_surface_format(
            const std::vector<VkSurfaceFormatKHR> &available_formats
        );

        VkPresentModeKHR choose_swap_present_mode(
            const std::vector<VkPresentModeKHR> &available_present_modes
        );

        VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR &capabilities);

        VkFormat   swap_chain_image_format_;
        VkExtent2D swap_chain_extent_;

        std::vector<VkFramebuffer> swap_chain_framebuffers_;
        VkRenderPass               render_pass_;

        std::vector<VkImage>        depth_images_;
        std::vector<VkDeviceMemory> depth_image_memories_;
        std::vector<VkImageView>    depth_image_views_;
        std::vector<VkImage>        swap_chain_images_;
        std::vector<VkImageView>    swap_chain_image_views_;

        Device &   device_;
        VkExtent2D window_extent_;

        VkSwapchainKHR swap_chain_ = VK_NULL_HANDLE;

        std::vector<VkSemaphore> imageAvailableSemaphores;
        std::vector<VkSemaphore> renderFinishedSemaphores;
        std::vector<VkFence>     inFlightFences;
        std::vector<VkFence>     imagesInFlight;
        size_t                   currentFrame = 0;
    };
} // namespace Vengine
