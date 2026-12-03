// created according to https://github.com/JoeyDeVries/LearnOpenGL/blob/master/src/3.model_loading/1.model_loading/1.model_loading.fs, accessed on 03.12.2026

#version 330 core

in vec2 texCoords;
out vec4 color;

uniform sampler2D texture_diffuse1;

// todo: shouldn't this use the texture naming scheme defined in Mesh.cpp?

void main()
{
    color = texture(texture_diffuse1, texCoords);
}