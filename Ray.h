#pragma once
#include <glm/glm.hpp>

struct Ray
{
    glm::vec3 origin;
    glm::vec3 direction;

    Ray() = default;
    Ray(const glm::vec3& origin, const glm::vec3& direction) :
        origin{ origin },
        direction{ direction }
    {}

    glm::vec3 At(float t) const { return *this * t; }
    glm::vec3 operator* (float t) const { return origin + direction * t; }
};

struct HitRecord
{
    // TODO: Declare the intersection point.
    glm::vec3 point;
    // TODO: Declare the surface normal.
    glm::vec3 normal;
    // TODO: Declare the ray parameter.
    float t;
    // TODO: Declare the object color.
    glm::vec3 color;

};