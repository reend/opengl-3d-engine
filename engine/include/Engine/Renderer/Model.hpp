#pragma once

#include <Engine/Renderer/Mesh.hpp>

#include <glm/mat4x4.hpp>

#include <memory>
#include <string>
#include <vector>

namespace Assimp {
    class Importer;
}

struct aiScene;
struct aiNode;

namespace Engine {
    class Shader;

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

    private:
        struct MeshEntry {
            std::unique_ptr<Mesh> mesh;
            glm::mat4 transform;
        };

        void processNode(
            const aiNode* node,
            const glm::mat4& parentTransform,
            bool selected
        );

        std::unique_ptr<Assimp::Importer> importer_;
        const aiScene* scene_ = nullptr;

        std::vector<MeshEntry> meshes_;
    };
}