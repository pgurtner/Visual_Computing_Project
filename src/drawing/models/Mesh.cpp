//
// Created by uni on 11/29/26.
// created according to https://learnopengl.com/Model-Loading/Mesh, accessed on 02.12.2026
//

#include "Mesh.h"

#include <utility>

Mesh::Mesh(std::vector<Vertex> vertices, std::vector<GLuint> indices,
           std::vector<Texture> textures) : vertices(std::move(vertices)), indices(std::move(indices)),
                                            textures(std::move(textures)) {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_STATIC_DRAW);


    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *) offsetof(Vertex, Position));

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *) offsetof(Vertex, Normal));

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *) offsetof(Vertex, TexCoords));

    // todo: learnopgengl.com uses here glBindVertexArray(0); what would this even do?
}

void Mesh::draw(const ShaderProgram &shaders) const {
    // set textures
    int diffuse_n = 1;
    int specular_n = 1;
    for (int i = 0; i < textures.size(); i++) {
        glActiveTexture(GL_TEXTURE0 + i);
        std::string id;
        std::string type = textures[i].type;

        if (type == "texture_diffuse") {
            id = std::to_string(diffuse_n++);
        } else if (type == "texture_specular") {
            id = std::to_string(specular_n++);
        }

        shaders.setInt1(type + id, i);

        // todo why is this needed?
        glBindTexture(GL_TEXTURE_2D, textures[i].id);
    }
    // draw mesh
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);

    // todo why is this needed?
    glBindVertexArray(0);

    // todo why is this needed?
    glActiveTexture(GL_TEXTURE0);

}
