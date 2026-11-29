#include <Engine/Renderer/Model.hpp>
#include <Engine/Renderer/Shader.hpp>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <assimp/config.h>

#include <stdexcept>
#include <string_view>

namespace Engine {
    namespace {
        glm::mat4 toGlm(const aiMatrix4x4& matrix) {
            return glm::mat4(
                matrix.a1, matrix.b1, matrix.c1, matrix.d1,
                matrix.a2, matrix.b2, matrix.c2, matrix.d2,
                matrix.a3, matrix.b3, matrix.c3, matrix.d3,
                matrix.a4, matrix.b4, matrix.c4, matrix.d4
            );
        }
    }

    Model::Model(const std::string& path)
        : importer_(std::make_unique<Assimp::Importer>())
    {
        importer_->SetPropertyBool(
            AI_CONFIG_IMPORT_FBX_PRESERVE_PIVOTS,
            false
        );

        scene_ = importer_->ReadFile(
            path,
            aiProcess_Triangulate |
            aiProcess_JoinIdenticalVertices |
            aiProcess_LimitBoneWeights |
            aiProcess_ValidateDataStructure
        );

        if (!scene_ ||
            !scene_->mRootNode ||
            (scene_->mFlags & AI_SCENE_FLAGS_INCOMPLETE)) {
            throw std::runtime_error(
                std::string("Failed to load model: ") +
                importer_->GetErrorString()
            );
        }

        processNode(
            scene_->mRootNode,
            glm::mat4(1.0f),
            false
        );

        if (meshes_.empty()) {
            throw std::runtime_error(
                "Model contains no LOD_0 meshes"
            );
        }
    }

    Model::~Model() = default;

    void Model::processNode(
        const aiNode* node,
        const glm::mat4& parentTransform,
        bool selected
    ) {
        const glm::mat4 transform =
            parentTransform * toGlm(node->mTransformation);

        const std::string_view name = node->mName.C_Str();

        selected = selected || name == "LOD_0";

        if (selected) {
            for (unsigned int i = 0; i < node->mNumMeshes; ++i) {
                const aiMesh* mesh =
                    scene_->mMeshes[node->mMeshes[i]];

                std::vector<Vertex> vertices;
                std::vector<std::uint32_t> indices;

                vertices.reserve(mesh->mNumVertices);
                indices.reserve(
                    static_cast<std::size_t>(mesh->mNumFaces) * 3
                );

                for (unsigned int j = 0; j < mesh->mNumVertices; ++j) {
                    const auto& position = mesh->mVertices[j];

                    float u = 0.0f;
                    float v = 0.0f;

                    if (mesh->HasTextureCoords(0)) {
                        u = mesh->mTextureCoords[0][j].x;
                        v = mesh->mTextureCoords[0][j].y;
                    }

                    vertices.push_back({
                        position.x,
                        position.y,
                        position.z,
                        u,
                        v
                    });
                }

                for (unsigned int j = 0; j < mesh->mNumFaces; ++j) {
                    const aiFace& face = mesh->mFaces[j];

                    if (face.mNumIndices != 3) {
                        throw std::runtime_error(
                            "Model contains a non-triangle face"
                        );
                    }

                    for (unsigned int k = 0; k < 3; ++k) {
                        indices.push_back(face.mIndices[k]);
                    }
                }

                meshes_.push_back({
                    std::make_unique<Mesh>(vertices, indices),
                    transform
                });
            }
        }

        for (unsigned int i = 0; i < node->mNumChildren; ++i) {
            processNode(
                node->mChildren[i],
                transform,
                selected
            );
        }
    }

    void Model::draw(
        const Shader& shader,
        const glm::mat4& transform
    ) const {
        for (const auto& entry : meshes_) {
            shader.setMat4(
                "uModel",
                transform * entry.transform
            );

            entry.mesh->draw();
        }
    }
}