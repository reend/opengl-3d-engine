#pragma once

#include <Engine/Renderer/Mesh.hpp>

#include <glm/mat4x4.hpp>

#include <memory>
#include <string>
#include <vector>
#include <unordered_map>

namespace Assimp {
    class Importer;
}

struct aiScene;
struct aiNode;
struct aiMesh;

namespace Engine {
    class Shader;
    class Animation;

    class Model {
    public:
        explicit Model(const std::string& path);
        ~Model();

        Model(const Model&) = delete;
        Model& operator=(const Model&) = delete;

        void draw(
            const Shader& shader,
            const glm::mat4& transform
        ) const;

        static constexpr std::size_t MaxBones = 60;

        void validateAnimation(
            const Animation& animation
        ) const;

        void drawAnimated(
            const Shader& shader,
            const glm::mat4& transform,
            const Animation& animation,
            const Animation& other,
            float time,
            float otherTime,
            float blend
        ) const;

    private:
        struct BoneInfo {
            std::string name;
            glm::mat4 offset;
        };

        struct MeshEntry {
            std::unique_ptr<Mesh> mesh;
            glm::mat4 transform;
            std::vector<BoneInfo> bones;
        };

        void processNode(
            const aiNode* node,
            const glm::mat4& parentTransform,
            bool selected
        );

        void processBones(
            const aiMesh* mesh,
            std::vector<Vertex>& vertices,
            std::vector<BoneInfo>& bones
        );

        void calculatePose(
            const aiNode* node,
            const glm::mat4& parentTransform,
            const Animation& animation,
            const Animation& other,
            float time,
            float otherTime,
            float blend,
            std::unordered_map<std::string, glm::mat4>& pose
        ) const;

        std::unique_ptr<Assimp::Importer> importer_;
        const aiScene* scene_ = nullptr;

        std::vector<MeshEntry> meshes_;
    };
}