/**
 * Vengine game_object.h
 * Created by Victor Liu on 12/4/26.
 */

#ifndef VENGINE_GAME_OBJECT_H
#define VENGINE_GAME_OBJECT_H

#include <glm/glm.hpp>

#include "model.h"

namespace Vengine {
    struct Transform2DComponent {
        glm::vec2 translation = { 0.F, 0.F };
        float     rotation    = 0.F;
        glm::vec2 scale       = { 1.F, 1.F };

        [[nodiscard]] glm::mat2 mat() const {
            const float s = glm::sin(rotation);
            const float c = glm::cos(rotation);

            const glm::mat2 rot_mat = {
                { c, s },
                { -s, c },
            };
            const glm::mat2 scale_mat = {
                { scale.x, 0.F },
                { 0.F, scale.y }
            };
            return rot_mat * scale_mat;
        }
    };

    class GameObject {
    public:
        using id_t = uint32_t;

        static GameObject create() {
            static id_t current_id = 0;
            return GameObject { current_id++ };
        }

        GameObject(const GameObject &) = delete;
        GameObject(GameObject &&)      = default;

        GameObject &operator=(const GameObject &) = delete;
        GameObject &operator=(GameObject &&)      = default;

        // [[nodiscard]] id_t id() const { return id_; }

        std::shared_ptr<Model> model;
        glm::vec3              color = { 0.F, 0.F, 0.F };
        Transform2DComponent   transform;

    private:
        explicit GameObject(const id_t id)
            : id_(id) {
        }

        id_t id_;
    };
} // Vengine

#endif //VENGINE_GAME_OBJECT_H
