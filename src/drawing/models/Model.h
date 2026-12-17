//
// Created by uni on 11/29/26.
// created according to https://learnopengl.com/Model-Loading/Model, accessed on 02.12.2026
//

#ifndef VCPROJECT_MODEL_H
#define VCPROJECT_MODEL_H

#include <string>
#include <vector>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include "Mesh.h"
#include "../../ShaderProgram.h"

// todo: check if textures are reused and if so, implement class-global textures list to avoid reloading
class Model {
public:
    Model(std::string const &file_path);

    void draw(const glm::mat4 &mvp) const;

    Model(const Model &) = delete;

    Model &operator=(const Model &) = delete;

    Model(Model &&) noexcept = default;

    Model &operator=(Model &&) noexcept = default;

private:
    void process_node(const aiNode *node, const aiScene *scene);

    Mesh process_mesh(const aiMesh *mesh, const aiScene *scene);

    std::vector<Texture> load_material_textures(const aiMaterial *material, aiTextureType type,
                                                const std::string &type_name) const;

    std::vector<Mesh> meshes;
    std::string directory;
    ShaderProgram shaders;
};


#endif //VCPROJECT_MODEL_H
