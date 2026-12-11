#pragma once
#include "Ray.h"
#include "Material.h"
#include "Random.h"


class Object
{
public:
    Object(const glm::vec3& position, const std::shared_ptr<Material> material) :
        m_position{ position },
        m_material{ material }
    {}

    virtual ~Object() = default;

    virtual bool Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const = 0;

protected:
    glm::vec3 m_position{};
    std::shared_ptr<Material> m_material;
};