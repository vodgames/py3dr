#include "Scene.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <utility>

namespace py3d::scene {
namespace {

constexpr float kFullTurnRadians = 6.28318531f;

float advanceSpinAngle(float angleRadians, float spinSpeedRadiansPerSecond, float deltaSeconds)
{
    return std::fmod(angleRadians + spinSpeedRadiansPerSecond * deltaSeconds, kFullTurnRadians);
}

bool hasEarlierState(const SceneObject& first, const SceneObject& second)
{
    if (first.meshIndex != second.meshIndex) {
        return first.meshIndex < second.meshIndex;
    }
    return first.materialIndex < second.materialIndex;
}

}

Scene::Scene(std::vector<SceneObject> objects, std::vector<math::Bounds> meshBoundsModel)
    : m_objects(std::move(objects))
    , m_drawOrder(computeDrawOrder(m_objects))
    , m_boundsWorld(computeSceneBoundsWorld(m_objects, meshBoundsModel))
{
}

void Scene::advance(float deltaSeconds)
{
    for (SceneObject& object : m_objects) {
        object.transform.rotationRadians.y = advanceSpinAngle(
            object.transform.rotationRadians.y, object.spinSpeedRadiansPerSecond, deltaSeconds);
    }
}

const std::vector<SceneObject>& Scene::getObjects() const
{
    return m_objects;
}

const std::vector<std::size_t>& Scene::getDrawOrder() const
{
    return m_drawOrder;
}

const math::Bounds& Scene::getBoundsWorld() const
{
    return m_boundsWorld;
}

std::vector<std::size_t> computeDrawOrder(const std::vector<SceneObject>& objects)
{
    std::vector<std::size_t> drawOrder(objects.size());
    std::iota(drawOrder.begin(), drawOrder.end(), std::size_t{0});

    std::stable_sort(drawOrder.begin(), drawOrder.end(),
                     [&objects](std::size_t first, std::size_t second) {
                         return hasEarlierState(objects[first], objects[second]);
                     });
    return drawOrder;
}

math::Bounds computeSceneBoundsWorld(const std::vector<SceneObject>& objects,
                                     const std::vector<math::Bounds>& meshBoundsModel)
{
    math::Bounds sceneBounds = math::createEmptyBounds();
    for (const SceneObject& object : objects) {
        if (object.meshIndex >= meshBoundsModel.size()) {
            continue;
        }
        const float reachWorld = math::computeFarthestCornerDistance(
            meshBoundsModel[object.meshIndex], object.transform.scaleFactors);
        const math::Vector3 reach{reachWorld, reachWorld, reachWorld};
        sceneBounds = math::growToInclude(
            sceneBounds, math::subtract(object.transform.positionWorld, reach));
        sceneBounds =
            math::growToInclude(sceneBounds, math::add(object.transform.positionWorld, reach));
    }
    return sceneBounds;
}

std::vector<ObjectTransform> computeObjectTransforms(const Scene& scene,
                                                    const math::Matrix4& viewProjection,
                                                    const std::vector<std::size_t>& drawOrder)
{
    std::vector<ObjectTransform> objectTransforms;
    objectTransforms.reserve(drawOrder.size());
    for (std::size_t objectIndex : drawOrder) {
        if (objectIndex >= scene.getObjects().size()) {
            continue;
        }
        const math::Matrix4 modelMatrix =
            computeModelMatrix(scene.getObjects()[objectIndex].transform);
        objectTransforms.push_back(
            ObjectTransform{math::multiply(viewProjection, modelMatrix), modelMatrix});
    }
    return objectTransforms;
}

}
