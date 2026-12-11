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

int main(int argc, char* argv[])
{
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;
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



    //// create dielectric materials
    //auto glassMaterial = std::make_shared<Dielectric>(glm::vec3{ 1.0f, 1.0f, 2.0f }, 2.5f);
    //auto coloredGlassMaterial = std::make_shared<Dielectric>(glm::vec3{ 0.5f, 0.8f, 1.0f }, 1.3f);
    //
    //// create emissive materials
    //auto whiteLightMaterial = std::make_shared<Emissive>(glm::vec3{ 1.0f, 1.0f, 1.0f }, 4.0f);
    //auto redLightMaterial = std::make_shared<Emissive>(glm::vec3{ 2.0f, 0.0f, 0.0f }, 3.0f);
    //
    //// add dielectric objects
    //scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -3.0f, 0.0f, -3.0f }, 2.0f, glassMaterial));
    //scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2.0f, 0.0f, 2.0f }, 1.5f, coloredGlassMaterial));
    //
    //// add emissive objects
    //scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, 3.0f, -3.0f }, 1.5f, whiteLightMaterial));
    //scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 3.0f, 1.0f, -1.0f }, 1.0f, redLightMaterial));
    //
    //// add ground plane
    //auto groundMaterial = std::make_shared<Lambertian>(glm::vec3{ 0.5f, 0.5f, 0.5f });
    //scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0.0f, -2.0f, 0.0f }, glm::vec3{ 0.0f, 1.0f, 0.0f }, groundMaterial));


    // create materials
    std::shared_ptr<Material> red_material = std::make_shared<Lambertian>(glm::vec3{ 1, 0, 0 });
    std::shared_ptr<Material> green_material = std::make_shared<Lambertian>(glm::vec3{ 0, 1, 0 });
    std::shared_ptr<Material> blue_material = std::make_shared<Lambertian>(glm::vec3{ 0, 0, 1 });
    std::shared_ptr<Material> metal_material = std::make_shared<Metal>(glm::vec3{ 1, 1, 1 }, 0.2f);
    std::shared_ptr<Material> white_material = std::make_shared<Lambertian>(glm::vec3{ 1, 1, 1 });

    // add scene objects
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0, 0, -5 }, 1.0f, metal_material));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -2, 0, -7 }, 2.0f, red_material));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2, 0, -3 }, 1.0f, blue_material));
    scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0, -1, 0, }, glm::vec3{ 0, 1, 0 }, white_material));


    scene.Render(framebuffer, camera, 32, 2);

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