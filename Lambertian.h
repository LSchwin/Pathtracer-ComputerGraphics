#include "Material.h"

class Lambertian : public Material
{
public:
    Lambertian(const glm::vec3& albedo) :
        Material{ albedo }
    {
    }

    bool Scatter(const Ray& incident, const HitRecord& hit,
        glm::vec3& attenuation, Ray& scattered) const override;
};

class Metal : public Material
{
public:
    Metal(const glm::vec3& albedo, float fuzz) :
        Material{ albedo },
        m_fuzz{ glm::clamp(fuzz, 0.0f, 1.0f) }
    {
    }

    bool Scatter(const Ray& incident, const HitRecord& hit,
        glm::vec3& attenuation, Ray& scattered) const override;

private:
    float m_fuzz{ 0.0f };
};

bool Lambertian::Scatter(const Ray& incident, const HitRecord& hit,
    glm::vec3& attenuation, Ray& scattered) const
{
    // set direction from normal + random unit sphere
    glm::vec3 direction = hit.normal + Random::OnUnitSphere();
    // prevent a zero-length scattering direction.
    if (glm::dot(direction, direction) < 0.000001f)
    {
        direction = hit.normal;
    }

    // set scattered ray (bounce ray)
    scattered.origin = hit.point;
    scattered.direction = glm::normalize(direction);

    attenuation = m_albedo;

    return true;
}