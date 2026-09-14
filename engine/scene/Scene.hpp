#pragma once

#include "SceneObject.hpp"
#include "math/Bounds.hpp"
#include "math/Matrix4.hpp"

#include <cstddef>
#include <vector>

namespace py3d::scene {

struct ObjectTransform {
    math::Matrix4 modelViewProjection{};
    math::Matrix4 modelMatrix{};
};

static_assert(sizeof(ObjectTransform) == 2 * sizeof(math::Matrix4),
              "ObjectTransform must stay contiguous to be pushed as a single constant block");

class Scene {
public:
    Scene(std::vector<SceneObject> objects, std::vector<math::Bounds> meshBoundsModel);

    void advance(float deltaSeconds);
    const std::vector<SceneObject>& getObjects() const;
    const std::vector<std::size_t>& getDrawOrder() const;
    const math::Bounds& getBoundsWorld() const;

private:
    std::vector<SceneObject> m_objects;
    std::vector<std::size_t> m_drawOrder;
    math::Bounds m_boundsWorld;
};

std::vector<std::size_t> computeDrawOrder(const std::vector<SceneObject>& objects);

math::Bounds computeSceneBoundsWorld(const std::vector<SceneObject>& objects,
                                     const std::vector<math::Bounds>& meshBoundsModel);

std::vector<ObjectTransform> computeObjectTransforms(const Scene& scene,
                                                    const math::Matrix4& viewProjection,
                                                    const std::vector<std::size_t>& drawOrder);

}
