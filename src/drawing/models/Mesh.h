//
// Created by uni on 11/29/26.
// created according to https://learnopengl.com/Model-Loading/Mesh, accessed on 02.12.2026
//

#ifndef VCPROJECT_MESH_H
#define VCPROJECT_MESH_H

#include <string>
#include <vector>
#include <glad/glad.h>
#include <glm/glm.hpp>

#include "../../ShaderProgram.h"

struct Vertex {
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
};

struct Texture {
    GLuint id;
    std::string type;
};

class Mesh {
public:
    Mesh(std::vector<Vertex> verts, std::vector<GLuint> inds, std::vector<Texture> texts);

    Mesh(const Mesh &) = delete;

    Mesh &operator=(const Mesh &) = delete;

    Mesh(Mesh &&) noexcept = default;

    Mesh &operator=(Mesh &&) noexcept = default;

    void draw(const ShaderProgram &shader) const;

private:
    std::vector<Vertex> vertices;
    std::vector<Texture> textures;
    std::vector<GLuint> indices;

    GLuint VAO, VBO, EBO;
};


#endif //VCPROJECT_MESH_H
