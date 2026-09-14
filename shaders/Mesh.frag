#version 450

const int kSceneMaxLightCount = PY3D_SCENE_MAX_LIGHT_COUNT;
const float kSpecularStrength = 0.7;
const float kMinimumDiffuseFactor = 0.0001;
const float kShadowMinimumBias = 0.0004;
const float kShadowSlopeBias = 0.0035;
const int kShadowFilterRadius = 1;
const uint kShadowCastingLightIndex = 0u;
const float kFullyLit = 1.0;
const float kFarthestDepth = 1.0;

struct SceneLight {
    vec3 positionWorld;
    float rangeWorld;
    vec3 color;
    float intensity;
};

layout(set = 0, binding = 0) uniform SceneUniforms {
    mat4 lightViewProjection;
    vec3 cameraPositionWorld;
    float ambientFactor;
    SceneLight lights[kSceneMaxLightCount];
    uint activeLightCount;
} sceneUniforms;

layout(set = 0, binding = 1) uniform sampler2DShadow shadowMap;

layout(set = 1, binding = 0) uniform MaterialUniforms {
    vec3 surfaceColor;
    float specularPower;
} materialUniforms;

layout(set = 1, binding = 1) uniform sampler2D surfaceTexture;

layout(location = 0) in vec3 normalWorld;
layout(location = 1) in vec2 interpolatedTextureCoordinate;
layout(location = 2) in vec3 positionWorld;

layout(location = 0) out vec4 outputColor;

float computeAttenuation(float distanceWorld, float rangeWorld)
{
    float falloff = clamp(1.0 - distanceWorld / rangeWorld, 0.0, 1.0);
    return falloff * falloff;
}

float computeSpecularFactor(vec3 normal, vec3 lightDirectionWorld, vec3 viewDirectionWorld)
{
    vec3 halfwayWorld = normalize(lightDirectionWorld + viewDirectionWorld);
    return pow(max(dot(normal, halfwayWorld), 0.0), materialUniforms.specularPower);
}

float computeShadowBias(vec3 normal, vec3 lightDirectionWorld)
{
    float surfaceTilt = 1.0 - abs(dot(normal, lightDirectionWorld));
    return kShadowMinimumBias + kShadowSlopeBias * surfaceTilt;
}

float sampleShadowMap(vec3 positionLightClip, float bias)
{
    vec2 shadowMapCoordinate = positionLightClip.xy * 0.5 + 0.5;
    vec2 texelSize = 1.0 / vec2(textureSize(shadowMap, 0));

    float litCount = 0.0;
    float sampleCount = 0.0;
    for (int offsetY = -kShadowFilterRadius; offsetY <= kShadowFilterRadius; ++offsetY) {
        for (int offsetX = -kShadowFilterRadius; offsetX <= kShadowFilterRadius; ++offsetX) {
            vec2 offset = vec2(float(offsetX), float(offsetY)) * texelSize;
            litCount += texture(shadowMap,
                                vec3(shadowMapCoordinate + offset, positionLightClip.z - bias));
            sampleCount += 1.0;
        }
    }
    return litCount / sampleCount;
}

float computeShadowFactor(vec3 normal)
{
    vec4 positionLight = sceneUniforms.lightViewProjection * vec4(positionWorld, 1.0);
    if (positionLight.w <= 0.0) {
        return kFullyLit;
    }

    vec3 positionLightClip = positionLight.xyz / positionLight.w;
    if (positionLightClip.z > kFarthestDepth) {
        return kFullyLit;
    }

    vec3 toCasterWorld = sceneUniforms.lights[kShadowCastingLightIndex].positionWorld -
                         positionWorld;
    return sampleShadowMap(positionLightClip,
                           computeShadowBias(normal, normalize(toCasterWorld)));
}

vec3 computeLightContribution(SceneLight light, vec3 normal, vec3 viewDirectionWorld)
{
    vec3 toLightWorld = light.positionWorld - positionWorld;
    float distanceWorld = length(toLightWorld);
    vec3 lightDirectionWorld = toLightWorld / max(distanceWorld, kMinimumDiffuseFactor);

    float diffuseFactor = max(dot(normal, lightDirectionWorld), 0.0);
    float specularFactor = computeSpecularFactor(normal, lightDirectionWorld, viewDirectionWorld) *
                           step(kMinimumDiffuseFactor, diffuseFactor);

    return light.color * light.intensity * computeAttenuation(distanceWorld, light.rangeWorld) *
           (diffuseFactor + kSpecularStrength * specularFactor);
}

void main()
{
    vec3 normal = normalize(normalWorld);
    vec3 viewDirectionWorld = normalize(sceneUniforms.cameraPositionWorld - positionWorld);
    vec3 surfaceColor = materialUniforms.surfaceColor *
                        texture(surfaceTexture, interpolatedTextureCoordinate).rgb;

    float shadowFactor = computeShadowFactor(normal);
    vec3 lightFactor = vec3(sceneUniforms.ambientFactor);
    for (uint lightIndex = 0u; lightIndex < sceneUniforms.activeLightCount; ++lightIndex) {
        float castFactor = lightIndex == kShadowCastingLightIndex ? shadowFactor : kFullyLit;
        lightFactor += castFactor * computeLightContribution(sceneUniforms.lights[lightIndex],
                                                             normal, viewDirectionWorld);
    }

    outputColor = vec4(surfaceColor * lightFactor, 1.0);
}
