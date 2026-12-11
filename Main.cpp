#include "Scene.h"
#include "Sphere.h"
#include "Plane.h"
#include "Renderer.h"
#include "Camera.h"
#include "Framebuffer.h"
#include "Lambertian.h"
#include "Emissive.h"
#include "Dielectric.h"
#include <memory>
#include <glm/glm.hpp>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/color_space.hpp>

int main(int argc, char* argv[])
{
    constexpr int WIDTH = 1280;
    constexpr int HEIGHT = 720;
    constexpr float ASPECT_RATIO = (float)WIDTH / HEIGHT;

    Renderer renderer;
    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
        return 1;   // after SDL_Log(... SDL_GetError())

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);
    Camera camera(ASPECT_RATIO);
    Scene scene;


    //auto red = std::make_shared<Lambertian>(glm::vec3{ 1, 0, 0 });
    //scene.AddObject(std::make_unique<Sphere>(
    //    glm::vec3{ 0, 0, -5 }, 1.0f, red));


    //scene.AddObject(std::make_unique<Sphere>(
    //    glm::vec3{ 0, 0, -5 }, 1.0f, glm::vec3{ 1, 0, 0 }));
    //scene.AddObject(std::make_unique<Sphere>(
    //    glm::vec3{ -1, 0, -3 }, 0.5f, glm::vec3{ 0, 0, 1 }));
    //scene.AddObject(std::make_unique<Sphere>(
    //    glm::vec3{ 2, 0, -6 }, 1.0f, glm::vec3{ 0, 1, 0 }));
    //
    //scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0, -1, 0, }, glm::vec3{ 0, 1, 0 }, glm::vec3{ 0, 1, 1 }));



    // create dielectric materials
    //auto glassMaterial = std::make_shared<Dielectric>(glm::vec3{ 1.0f, 1.0f, 2.0f }, 2.5f);
    //auto coloredGlassMaterial = std::make_shared<Dielectric>(glm::vec3{ 0.5f, 0.8f, 1.0f }, 1.3f);
    //
    //// create emissive materials
    //auto whiteLightMaterial = std::make_shared<Emissive>(glm::vec3{ 1.0f, 1.0f, 1.0f }, 4.0f);
    //auto redLightMaterial = std::make_shared<Emissive>(glm::vec3{ 0.788f, 0.992f, 1.000f }, 3.0f);
    //
    //// add dielectric objects
    //scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -3.0f, 0.0f, -3.0f }, 2.0f, glassMaterial));
    //scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2.0f, 0.0f, -3.0f }, 1.5f, coloredGlassMaterial));
    //
    //// add emissive objects
    //scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, 3.0f, -3.0f }, 1.5f, whiteLightMaterial));
    //scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 3.0f, 1.0f, -3.0f }, 1.0f, redLightMaterial));
    //
    // add ground plane
    auto groundMaterial = std::make_shared<Lambertian>(glm::vec3{ 0.5f, 0.5f, 0.5f });
    scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0.0f, -2.0f, 0.0f }, glm::vec3{ 0.0f, 1.0f, 0.0f }, groundMaterial));
    //
    //
    //// create materials
    //std::shared_ptr<Material> seafoamgreen_material = std::make_shared<Lambertian>(glm::vec3{0.5765f, 0.9137f, 0.7451f});
    //std::shared_ptr<Material> pink_material = std::make_shared<Lambertian>(glm::vec3{ 1.000f, 0.737f, 0.851f });
    //std::shared_ptr<Material> blue_material = std::make_shared<Lambertian>(glm::vec3{ 0.620f, 0.835f, 0.914f });
    //std::shared_ptr<Material> metal_material = std::make_shared<Metal>(glm::vec3{ 1, 1, 1 }, 0.2f);
    //std::shared_ptr<Material> white_material = std::make_shared<Lambertian>(glm::vec3{ 1, 1, 1 });
    //
    //// add scene objects
    //scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0, 2, -5 }, 1.0f, metal_material));
    //scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -2, 0, -7 }, 2.0f, seafoamgreen_material));
    //scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2, 1, -3 }, 1.0f, blue_material));
    //scene.AddObject(std::make_unique<Plane>(glm::vec3{ 4, -1, -6, }, glm::vec3{ 0, 1, 0 }, white_material));

    //// add ground plane
    //auto groundMaterial = std::make_shared<Lambertian>(glm::vec3{ 0.5f, 0.5f, 0.5f });
    //scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0.0f, 0.0f, 0.0f }, glm::vec3{ 0.0f, 1.0f, 0.0f }, groundMaterial));

    for (int a = -11; a < 11; a++)
    {
        for (int b = -11; b < 11; b++)
        {
            glm::vec3 position{ a + 0.9f * Random::GetFloat(), 0.2f, b + 0.9f * Random::GetFloat() };

            glm::vec3 largeSpherePosition{ 4.0f, 0.2f, 0.0f };

            if (glm::length(position - largeSpherePosition) > 0.9f)
            {
                std::shared_ptr<Material> sphereMaterial;

                // use random number for material type
                float chooseMaterial = Random::GetFloat();
                if (chooseMaterial < 0.7f)
                {
                    // diffuse/lambertian material
                    glm::vec3 albedo = glm::rgbColor(glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f });

                    sphereMaterial = std::make_shared<Lambertian>(albedo);
                }
                else if (chooseMaterial < 0.85f)
                {
                    // metal/reflective material
                    glm::vec3 albedo{
                        Random::GetFloat(0.5f, 1.0f),
                        Random::GetFloat(0.5f, 1.0f),
                        Random::GetFloat(0.5f, 1.0f)
                    };

                    float fuzz = Random::GetFloat(0.0f, 0.5f);
                    sphereMaterial = std::make_shared<Metal>(albedo, fuzz);
                }
                else if (chooseMaterial < 0.9f)
                {
                    // dielectric/clear material
                    glm::vec3 albedo = glm::rgbColor(glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f });

                    sphereMaterial = std::make_shared<Dielectric>(albedo, 1.0f);
                }
                else
                {
                    // emissive material (emits light)
                    glm::vec3 albedo = glm::rgbColor(glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f });

                    sphereMaterial = std::make_shared<Emissive>(albedo, Random::GetFloat(2.0f, 5.0f));
                }

                scene.AddObject(std::make_unique<Sphere>(position, 0.2f, sphereMaterial));
            }
        }
    }

    // place large spheres in the scene
    auto material1 = std::make_shared<Dielectric>(glm::vec3{ 1.0f, 1.0f, 1.0f }, 1.5f);
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, 1.0f, 0.0f }, 1.0f, material1));
    
    auto material2 = std::make_shared<Lambertian>(glm::vec3{ 0.4f, 0.2f, 0.1f });
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -4.0f, 1.0f, 0.0f }, 1.0f, material2));
    
    auto material3 = std::make_shared<Metal>(glm::vec3{ 0.7f, 0.6f, 0.5f }, 0.0f);
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 4.0f, 1.0f, 0.0f }, 1.0f, material3));


    scene.Render(framebuffer, camera, 150, 5);

    bool quit = false;
    while (!quit)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                quit = true;

            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.scancode == SDL_SCANCODE_ESCAPE)
                quit = true;
        }

        if (quit)
            break;

        // clear the framebuffer to black. scene is already rendereed, don't clear
        //framebuffer.Clear();


        // upload the pixel data to the SDL texture.
        framebuffer.Update();

        // display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}