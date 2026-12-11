#include "Scene.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Random.h"

#include <iostream>

void Scene::AddObject(std::unique_ptr<Object> object)
{
    m_objects.push_back(std::move(object));
}

glm::vec3 Scene::Trace(const Ray& ray, size_t depth)
{
    // out of bounces: no more light
    if (depth <= 0) return glm::vec3{ 0 };

    HitRecord record;
    bool hit = false;
    float closest = std::numeric_limits<float>::infinity();
    for (auto& object : m_objects)
    {
        if (object->Hit(ray, 0.01f, closest, record))
        {
            closest = record.t;
            hit = true;
        }
    }

    // missed everything: the sky lights the ray
    if (!hit) return GetSkyColor(ray);

    glm::vec3 attenuation;
    Ray scattered;
    if (record.material->Scatter(ray, record, attenuation, scattered))
    {
        // keep the part of the bounced light this surface reflects
        return attenuation * Trace(scattered, depth - 1);
    }

    // absorbed (or a light): no bounce
    return record.material->GetEmission();
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
    // get color from ray
    glm::vec3 color = glm::mix(m_skyBottom, m_skyTop, ray.direction);
    return color;
}

void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples, size_t depth = 1) //numSamples //depth 
{
    for (int y = 0; y < framebuffer.GetHeight(); y++)
    {
        for (int x = 0; x < framebuffer.GetWidth(); x++)
        {
            glm::vec3 color{ 0.0f, 0.0f, 0.0f };
            for (size_t i = 0; i < numSamples; i++)
            {
                glm::vec2 offset{ Random::GetFloat(), Random::GetFloat() }; //replace with rando

                // convert pixels to normalized uv coordinates
                float u = (x + 0.5f) / framebuffer.GetWidth();
                float v = 1 - ((y + 0.5f) / framebuffer.GetHeight());
                glm::vec2 uv{ u, v };

                // generate ray from camera through viewport
                Ray ray = camera.GetRay(uv);

                // trace ray
                color += Trace(ray, depth);
            }

            glm::vec3 pixelColor = glm::vec3(color.x / numSamples, color.y / numSamples, color.z / numSamples);

            // set the framebuffer pixel
            framebuffer.SetPixel(x, y, pixelColor);
        }

        std::cout << "y: " << y << std::endl;
    }

}
