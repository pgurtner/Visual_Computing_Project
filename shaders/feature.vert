#version 330 core

layout(location = 0) in vec2 px;
uniform vec2 uImageSize;

void main() {
    // normalize point coordinates
    gl_Position = vec4(px.x / uImageSize.x * 2.0 - 1.0,
    1.0 - px.y / uImageSize.y * 2.0, 0.0, 1.0);

    // todo: for some reason this value is ignored
    gl_PointSize = 6.0;
}