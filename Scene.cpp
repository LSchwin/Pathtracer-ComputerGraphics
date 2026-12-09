#include "Scene.h"
#include "Framebuffer.h"
#include "Camera.h"

void Scene::AddObject(std::unique_ptr<Object> object)
{
    m_objects.push_back(std::move(object));
}

glm::vec3 Scene::Trace(const Ray& ray)
{
    // find the closest object intersected by this ray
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

    // get color from ray
    return (hit) ? record.color : GetSkyColor(ray);
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
    // get color from ray
    glm::vec3 color = glm::mix(m_skyBottom, m_skyTop, ray.direction);
    return color;
}

void Scene::Render(Framebuffer& framebuffer, Camera& camera)
{
    for (int y = 0; y < framebuffer.GetHeight(); y++)
    {
        for (int x = 0; x < framebuffer.GetWidth(); x++)
        {
            // convert pixels to normalized uv coordinates
            float u = (x + 0.5f) / framebuffer.GetWidth();
            float v = 1 - ((y + 0.5f) / framebuffer.GetHeight());
            glm::vec2 uv{ u, v };

            // generate ray from camera through viewport
            Ray ray = camera.GetRay(uv);

            // trace ray
            glm::vec3 color = Trace(ray);

            // set the framebuffer pixel
            framebuffer.SetPixel(x, y, color);
        }
    }

}
