#version 450

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inColor;

layout(binding = 0) uniform SceneUniform {
    mat4 model;
    mat4 view;
    mat4 projection;
} scene;

layout(location = 0) out vec3 fragmentColor;

void main() {
    gl_Position = scene.projection * scene.view * scene.model * vec4(inPosition, 1.0);
    fragmentColor = inColor;
}
