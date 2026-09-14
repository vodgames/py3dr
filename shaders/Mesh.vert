#version 450

layout(push_constant) uniform PushConstants {
    mat4 modelViewProjection;
    mat4 model;
} pushConstants;

layout(location = 0) in vec3 positionModel;
layout(location = 1) in vec3 normalModel;
layout(location = 2) in vec2 textureCoordinate;

layout(location = 0) out vec3 normalWorld;
layout(location = 1) out vec2 interpolatedTextureCoordinate;
layout(location = 2) out vec3 positionWorld;

void main()
{
    mat3 normalTransform = transpose(inverse(mat3(pushConstants.model)));

    gl_Position = pushConstants.modelViewProjection * vec4(positionModel, 1.0);
    normalWorld = normalTransform * normalModel;
    interpolatedTextureCoordinate = textureCoordinate;
    positionWorld = (pushConstants.model * vec4(positionModel, 1.0)).xyz;
}
