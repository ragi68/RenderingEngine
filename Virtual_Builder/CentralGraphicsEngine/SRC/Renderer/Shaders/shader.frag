#version 450

layout(location = 0) in vec3 fragColor;


layout(location = 0) out vec4 outColor;
layout(location = 1) out uint objID;

layout(push_constant) uniform constant{
    uint objID;
} pushConstants;

void main() {
    outColor = vec4(fragColor, 1.0);
    objID = pushConstants.objID;
}
