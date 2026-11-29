#include <Engine/Renderer/Animation.hpp>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/config.h>
#include <assimp/postprocess.h>

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <utility>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/matrix_decompose.hpp>

namespace Engine {
    namespace {
        template<typename Keys, typename Interpolate>
        auto sampleKeys(
            const Keys& keys,
            float time,
            Interpolate interpolate
        ) {
            if (keys.size() == 1 ||
                time <= keys.front().time) {
                return keys.front().value;
            }

            if (time >= keys.back().time) {
                return keys.back().value;
            }

            const auto next = std::upper_bound(
                keys.begin(),
                keys.end(),
                time,
                [](float time, const auto& key) {
                    return time < key.time;
                }
            );

            const auto& right = *next;
            const auto& left = *(next - 1);

            const float factor =
                (time - left.time) /
                (right.time - left.time);

            return interpolate(
                left.value,
                right.value,
                factor
            );
        }
    }

    Animation::Animation(const std::string& path) {
        Assimp::Importer importer;

        importer.SetPropertyBool(
            AI_CONFIG_IMPORT_FBX_PRESERVE_PIVOTS,
            false
        );

        const aiScene* scene = importer.ReadFile(
            path,
            aiProcess_ValidateDataStructure
        );

        if (!scene || !scene->HasAnimations()) {
            throw std::runtime_error(
                "Failed to load animation: " + path +
                "\n" + importer.GetErrorString()
            );
        }

        const aiAnimation* animation =
            scene->mAnimations[0];

        duration_ = static_cast<float>(
            animation->mDuration
        );

        ticksPerSecond_ = static_cast<float>(
            animation->mTicksPerSecond
        );

        if (!std::isfinite(duration_) ||
            duration_ <= 0.0f) {
            throw std::runtime_error(
                "Invalid animation duration"
            );
        }

        if (!std::isfinite(ticksPerSecond_) ||
            ticksPerSecond_ < 0.0f) {
            throw std::runtime_error(
                "Invalid animation tick rate"
            );
        }

        if (ticksPerSecond_ == 0.0f) {
            ticksPerSecond_ = 25.0f;
        }

        channels_.reserve(animation->mNumChannels);

        for (unsigned int i = 0;
             i < animation->mNumChannels; ++i) {
            const aiNodeAnim* source =
                animation->mChannels[i];

            Channel channel;

            channel.positions.reserve(
                source->mNumPositionKeys
            );

            channel.rotations.reserve(
                source->mNumRotationKeys
            );

            channel.scales.reserve(
                source->mNumScalingKeys
            );

            for (unsigned int j = 0;
                 j < source->mNumPositionKeys; ++j) {
                const auto& key =
                    source->mPositionKeys[j];

                channel.positions.push_back({
                    static_cast<float>(key.mTime),
                    glm::vec3(
                        key.mValue.x,
                        key.mValue.y,
                        key.mValue.z
                    )
                });
            }

            for (unsigned int j = 0;
                 j < source->mNumRotationKeys; ++j) {
                const auto& key =
                    source->mRotationKeys[j];

                channel.rotations.push_back({
                    static_cast<float>(key.mTime),
                    glm::normalize(glm::quat(
                        key.mValue.w,
                        key.mValue.x,
                        key.mValue.y,
                        key.mValue.z
                    ))
                });
            }

            for (unsigned int j = 0;
                 j < source->mNumScalingKeys; ++j) {
                const auto& key =
                    source->mScalingKeys[j];

                channel.scales.push_back({
                    static_cast<float>(key.mTime),
                    glm::vec3(
                        key.mValue.x,
                        key.mValue.y,
                        key.mValue.z
                    )
                });
            }

            if (channel.positions.empty() ||
                channel.rotations.empty() ||
                channel.scales.empty()) {
                throw std::runtime_error(
                    std::string("Incomplete animation channel: ") +
                    source->mNodeName.C_Str()
                );
            }

            const bool inserted = channels_.emplace(
                source->mNodeName.C_Str(),
                std::move(channel)
            ).second;

            if (!inserted) {
                throw std::runtime_error(
                    "Duplicate animation channel"
                );
            }
        }

        std::cout
            << "Animation: " << animation->mName.C_Str()
            << "\nDuration: " << duration_ << " ticks"
            << "\nTicks per second: " << ticksPerSecond_
            << "\nDuration in seconds: "
            << duration_ / ticksPerSecond_
            << "\nChannels: " << channels_.size()
            << '\n';
    }

    float Animation::getDuration() const {
        return duration_;
    }

    float Animation::getTicksPerSecond() const {
        return ticksPerSecond_;
    }

    bool Animation::hasChannel(
        const std::string& name
    ) const {
        return channels_.contains(name);
    }

    Animation::Transform Animation::sampleTransform(
    const std::string& name,
    float time,
    const glm::mat4& fallback
) const {
    const auto it = channels_.find(name);

    if (it == channels_.end()) {
        Transform transform{};

        glm::vec3 skew;
        glm::vec4 perspective;

        if (!glm::decompose(
            fallback,
            transform.scale,
            transform.rotation,
            transform.position,
            skew,
            perspective
        )) {
            throw std::runtime_error(
                "Failed to decompose transform: " + name
            );
        }

        transform.rotation =
            glm::normalize(transform.rotation);

        return transform;
    }

    const Channel& channel = it->second;

    return {
        sampleKeys(
            channel.positions,
            time,
            [](const glm::vec3& a,
               const glm::vec3& b,
               float factor) {
                return glm::mix(a, b, factor);
            }
        ),

        sampleKeys(
            channel.rotations,
            time,
            [](const glm::quat& a,
               const glm::quat& b,
               float factor) {
                return glm::normalize(
                    glm::slerp(a, b, factor)
                );
            }
        ),

        sampleKeys(
            channel.scales,
            time,
            [](const glm::vec3& a,
               const glm::vec3& b,
               float factor) {
                return glm::mix(a, b, factor);
            }
        )
    };
}

glm::mat4 Animation::compose(
    const Transform& transform
) {
    return
        glm::translate(
            glm::mat4(1.0f),
            transform.position
        ) *
        glm::mat4_cast(transform.rotation) *
        glm::scale(
            glm::mat4(1.0f),
            transform.scale
        );
}

glm::mat4 Animation::sample(
    const std::string& name,
    float time,
    const glm::mat4& fallback
) const {
    if (!hasChannel(name)) {
        return fallback;
    }

    return compose(
        sampleTransform(name, time, fallback)
    );
}

    glm::mat4 Animation::sampleBlended(
        const Animation& other,
        const std::string& name,
        float time,
        float otherTime,
        float blend,
        const glm::mat4& fallback
    ) const {
        if (blend <= 0.0f) {
            return sample(name, time, fallback);
        }

        if (blend >= 1.0f) {
            return other.sample(name, otherTime, fallback);
        }

        if (!hasChannel(name) && !other.hasChannel(name)) {
            return fallback;
        }

        const Transform a =
            sampleTransform(name, time, fallback);

        const Transform b =
            other.sampleTransform(name, otherTime, fallback);

        const Transform result{
            glm::mix(a.position, b.position, blend),

            glm::normalize(
                glm::slerp(a.rotation, b.rotation, blend)
            ),

            glm::mix(a.scale, b.scale, blend)
        };

        return compose(result);
    }
}