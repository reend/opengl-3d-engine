#include <Engine/Renderer/Model.hpp>
#include <Engine/Renderer/Shader.hpp>
#include <Engine/Renderer/Animation.hpp>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <assimp/config.h>

#include <stdexcept>
#include <string_view>
#include <cmath>
#include <iostream>
#include <utility>
#include <glm/gtc/matrix_inverse.hpp>
#include <array>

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

                std::vector<BoneInfo> bones;

                processBones(mesh, vertices, bones);

                meshes_.push_back({
                    std::make_unique<Mesh>(vertices, indices),
                    transform,
                    std::move(bones)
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

    void Model::processBones(
        const aiMesh* mesh,
        std::vector<Vertex>& vertices,
        std::vector<BoneInfo>& bones
    ) {
        if (mesh->mNumBones > MaxBones) {
            throw std::runtime_error(
                "Mesh exceeds maximum bone count"
            );
        }

        bones.reserve(mesh->mNumBones);

        for (unsigned int i = 0; i < mesh->mNumBones; ++i) {
            const aiBone* bone = mesh->mBones[i];

            bones.push_back({
                bone->mName.C_Str(),
                toGlm(bone->mOffsetMatrix)
            });

            const auto boneId = static_cast<std::int32_t>(i);

            for (unsigned int j = 0; j < bone->mNumWeights; ++j) {
                const aiVertexWeight& weight = bone->mWeights[j];

                if (weight.mVertexId >= vertices.size()) {
                    throw std::runtime_error(
                        "Bone vertex index out of bounds"
                    );
                }

                if (!std::isfinite(weight.mWeight) ||
                    weight.mWeight < 0.0f) {
                    throw std::runtime_error(
                        "Invalid bone weight"
                    );
                }

                if (weight.mWeight == 0.0f) {
                    continue;
                }

                Vertex& vertex = vertices[weight.mVertexId];

                bool assigned = false;

                for (std::size_t k = 0; k < 4; ++k) {
                    if (vertex.boneWeights[k] == 0.0f) {
                        vertex.boneIds[k] = boneId;
                        vertex.boneWeights[k] = weight.mWeight;

                        assigned = true;
                        break;
                    }
                }

                if (!assigned) {
                    throw std::runtime_error(
                        "Vertex exceeds maximum bone influences"
                    );
                }
            }
        }

        for (auto& vertex : vertices) {
            float totalWeight = 0.0f;

            for (float weight : vertex.boneWeights) {
                totalWeight += weight;
            }

            if (totalWeight > 0.0f) {
                for (float& weight : vertex.boneWeights) {
                    weight /= totalWeight;
                }
            }
        }

        std::cout << "Mesh: " << mesh->mName.C_Str()
                << ", vertices: " << vertices.size()
                << ", bones: " << bones.size()
                << '\n';
    }

    void Model::validateAnimation(
        const Animation& animation
    ) const {
        for (const auto& entry : meshes_) {
            std::size_t matched = 0;

            for (const auto& bone : entry.bones) {
                if (!scene_->mRootNode->FindNode(
                        aiString(bone.name))) {
                    throw std::runtime_error(
                        "Missing skeleton node: " + bone.name
                    );
                }

                if (animation.hasChannel(bone.name)) {
                    ++matched;
                }
            }

            std::cout << "Matched bone channels: "
                    << matched << " / "
                    << entry.bones.size()
                    << '\n';
        }
    }

    void Model::calculatePose(
        const aiNode* node,
        const glm::mat4& parentTransform,
        const Animation& animation,
        const Animation& other,
        float time,
        float otherTime,
        float blend,
        std::unordered_map<std::string, glm::mat4>& pose
    ) const {
        const std::string name = node->mName.C_Str();

        const glm::mat4 localTransform =
            animation.sampleBlended(
                other,
                name,
                time,
                otherTime,
                blend,
                toGlm(node->mTransformation)
            );

        const glm::mat4 globalTransform =
            parentTransform * localTransform;

        pose.insert_or_assign(name, globalTransform);

        for (unsigned int i = 0;
            i < node->mNumChildren; ++i) {
            calculatePose(
                node->mChildren[i],
                globalTransform,
                animation,
                other,
                time,
                otherTime,
                blend,
                pose
            );
        }
    }

    void Model::drawAnimated(
        const Shader& shader,
        const glm::mat4& transform,
        const Animation& animation,
        const Animation& other,
        float time,
        float otherTime,
        float blend
    ) const {
        std::unordered_map<std::string, glm::mat4> pose;

        calculatePose(
            scene_->mRootNode,
            glm::mat4(1.0f),
            animation,
            other,
            time,
            otherTime,
            blend,
            pose
        );

        for (const auto& entry : meshes_) {
            std::array<glm::mat4, MaxBones> boneMatrices;

            boneMatrices.fill(glm::mat4(1.0f));

            const glm::mat4 inverseMeshTransform =
                glm::inverse(entry.transform);

            for (std::size_t i = 0;
                i < entry.bones.size(); ++i) {
                const auto& bone = entry.bones[i];

                const auto it = pose.find(bone.name);

                if (it == pose.end()) {
                    throw std::runtime_error(
                        "Missing bone transform: " + bone.name
                    );
                }

                boneMatrices[i] =
                    inverseMeshTransform *
                    it->second *
                    bone.offset;
            }

            shader.setMat4(
                "uModel",
                transform * entry.transform
            );

            shader.setMat4Array(
                "uBones[0]",
                boneMatrices
            );

            entry.mesh->draw();
        }
    }
}