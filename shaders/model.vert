// created according to https://github.com/JoeyDeVries/LearnOpenGL/blob/master/src/3.model_loading/1.model_loading/1.model_loading.vs, accessed on 03.12.2026

#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec2 inTexCoord;

out vec2 texCoords;
uniform mat4 MVP;

void main()
{
    gl_Position = MVP * vec4(position, 1.0);
    texCoords = inTexCoord;
}