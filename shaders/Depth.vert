#version 450

layout(push_constant) uniform PushConstants {
    mat4 modelViewProjection;
    mat4 model;
} pushConstants;

layout(location = 0) in vec3 positionModel;
layout(location = 1) in vec3 normalModel;
layout(location = 2) in vec2 textureCoordinate;

void main()
{
    gl_Position = pushConstants.modelViewProjection * vec4(positionModel, 1.0);
}
