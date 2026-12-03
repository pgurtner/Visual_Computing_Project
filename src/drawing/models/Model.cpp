//
// Created by uni on 11/29/26.
// created according to https://learnopengl.com/Model-Loading/Model, accessed on 02.12.2026
//

#include "Model.h"
#include <iostream>
#include <assimp/postprocess.h>
#include <glm/gtc/matrix_transform.hpp>

// for some reason this must only be defined and included in a single file
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include "../../constants.h"

// from https://learnopengl.com/code_viewer_gh.php?code=includes/learnopengl/model.h, accessed on 02.12.2026
// minor aspects were changed, e.g. changing error output
// todo do stuff so this is not plagiarism
static unsigned int TextureFromFile(const char *path, const std::string &directory) {
    std::string filename = std::string(path);
    filename = directory + "/" + filename;

    unsigned int textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;
    unsigned char *data = stbi_load(filename.c_str(), &width, &height, &nrComponents, 0);
    if (data) {
        GLenum format;
        if (nrComponents == 1)
            format = GL_RED;
        else if (nrComponents == 3)
            format = GL_RGB;
        else if (nrComponents == 4)
            format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    } else {
        std::cerr << "Texture failed to load at path: " << filename << std::endl;
        stbi_image_free(data);
    }

    return textureID;
}

Model::Model(std::string const &file_path) : shaders("shaders/model.vert",
                                                     "shaders/model.frag") {
    Assimp::Importer importer;

    // todo: maybe needs | aiProcess_GenSmoothNormals
    const aiScene *scene = importer.ReadFile(file_path, aiProcess_Triangulate | aiProcess_FlipUVs);

    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
        throw std::runtime_error(importer.GetErrorString());
    }

    directory = file_path.substr(0, file_path.find_last_of('/'));
    process_node(scene->mRootNode, scene);
}

// todo this assignment doesn't need this recursive structure, just load all meshes in a linear fashion
void Model::process_node(const aiNode *node, const aiScene *scene) {
    for (int i = 0; i < node->mNumMeshes; i++) {
        aiMesh *mesh = scene->mMeshes[node->mMeshes[i]];
        meshes.push_back(process_mesh(mesh, scene));
    }

    for (int i = 0; i < node->mNumChildren; i++) {
        process_node(node->mChildren[i], scene);
    }
}

Mesh Model::process_mesh(const aiMesh *mesh, const aiScene *scene) {
    std::vector<Vertex> vertices;
    std::vector<GLuint> indices;
    std::vector<Texture> textures;

    for (int i = 0; i < mesh->mNumVertices; i++) {
        Vertex vertex{};

        glm::vec3 temp_vector;
        temp_vector.x = mesh->mVertices[i].x;
        temp_vector.y = mesh->mVertices[i].y;
        temp_vector.z = mesh->mVertices[i].z;
        vertex.Position = temp_vector;

        // todo: where would the normals even be used? In the shaders?
        if (mesh->HasNormals()) {
            temp_vector.x = mesh->mNormals[i].x;
            temp_vector.y = mesh->mNormals[i].y;
            temp_vector.z = mesh->mNormals[i].z;
            vertex.Normal = temp_vector;
        }

        // todo what if we need the other texture coordinates of a vertex? what are these even for?
        if (mesh->mTextureCoords[0]) {
            glm::vec2 temp_vec;
            temp_vec.x = mesh->mTextureCoords[0][i].x;
            temp_vec.y = mesh->mTextureCoords[0][i].y;
            vertex.TexCoords = temp_vec;
        } else {
            vertex.TexCoords = glm::vec2(0.0f, 0.0f);
        }

        vertices.push_back(vertex);
    }

    // collect all indices of used vertices
    for (int i = 0; i < mesh->mNumFaces; i++) {
        aiFace face = mesh->mFaces[i];
        for (int j = 0; j < face.mNumIndices; j++) {
            indices.push_back(face.mIndices[j]);
        }
    }

    // load materials
    aiMaterial *material = scene->mMaterials[mesh->mMaterialIndex];
    std::vector<Texture> diffuse_maps = load_material_textures(material, aiTextureType_DIFFUSE, "texture_diffuse");
    textures.insert(textures.end(), diffuse_maps.begin(), diffuse_maps.end());

    std::vector<Texture> specular_maps = load_material_textures(material, aiTextureType_SPECULAR, "texture_specular");
    textures.insert(textures.end(), specular_maps.begin(), specular_maps.end());

    // todo: learnopengl.com loads normal and height maps here, what are they for?

    return {vertices, indices, textures};
}

std::vector<Texture> Model::load_material_textures(const aiMaterial *material, const aiTextureType type,
                                                   const std::string &type_name) const {
    std::vector<Texture> textures;
    for (int i = 0; i < material->GetTextureCount(type); i++) {
        aiString str;
        material->GetTexture(type, i, &str);
        Texture texture;

        texture.id = TextureFromFile(str.C_Str(), directory);
        texture.type = type_name;

        textures.push_back(texture);
    }

    return textures;
}


void Model::draw(const glm::mat4 &mvp) const {
    glm::mat4 model(1.0f);

    model = glm::translate(model, glm::vec3(physical_width / 2.0f, physical_height / 2.0f, 0.0f));

    model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));

    constexpr float factor = 0.003;
    model = glm::scale(model, glm::vec3(
                           factor, factor, factor
                       ));

    shaders.use();
    shaders.setMat4("MVP", mvp * model);


    for (const auto &mesh: meshes) {
        mesh.draw(shaders);
    }
}
