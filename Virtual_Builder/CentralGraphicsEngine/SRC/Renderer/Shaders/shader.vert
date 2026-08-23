#version 450

layout(location=0) in vec3 vertexPos;
layout(location=1) in vec3 vertexColor;

layout(location = 0) out vec3 fragColor;

layout(binding=0) uniform UBO{
    mat4 model;
    mat4 view;
    mat4 proj;
} ubo;

layout(push_constant) uniform constant{
    uint objID;
} pushConstants;

void main() {
    gl_Position = ubo.proj * ubo.view * ubo.model * vec4(vertexPos, 1.0);
    fragColor = vertexColor;
}