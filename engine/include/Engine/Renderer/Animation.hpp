#pragma once

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>

#include <string>
#include <unordered_map>
#include <vector>

namespace Engine {
    class Animation {
    public:
        explicit Animation(const std::string& path);

        [[nodiscard]] float getDuration() const;
        [[nodiscard]] float getTicksPerSecond() const;

        [[nodiscard]] bool hasChannel(
            const std::string& name
        ) const;

        [[nodiscard]] glm::mat4 sample(
            const std::string& name,
            float time,
            const glm::mat4& fallback
        ) const;

        [[nodiscard]] glm::mat4 sampleBlended(
            const Animation& other,
            const std::string& name,
            float time,
            float otherTime,
            float blend,
            const glm::mat4& fallback
        ) const;

    private:
        template<typename T>
        struct Keyframe {
            float time;
            T value;
        };

        struct Channel {
            std::vector<Keyframe<glm::vec3>> positions;
            std::vector<Keyframe<glm::quat>> rotations;
            std::vector<Keyframe<glm::vec3>> scales;
        };

        std::unordered_map<std::string, Channel> channels_;

        float duration_ = 0.0f;
        float ticksPerSecond_ = 0.0f;

        struct Transform {
            glm::vec3 position;
            glm::quat rotation;
            glm::vec3 scale;
        };

        [[nodiscard]] Transform sampleTransform(
            const std::string& name,
            float time,
            const glm::mat4& fallback
        ) const;

        [[nodiscard]] static glm::mat4 compose(
            const Transform& transform
        );
    };
}