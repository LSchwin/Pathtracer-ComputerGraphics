#include "Scene.h"
#include "Sphere.h"
#include "Plane.h"
#include "Renderer.h"
#include "Camera.h"
#include "Framebuffer.h"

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

    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 0, 0, -5 }, 1.0f, glm::vec3{ 1, 0, 0 }));
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ -1, 0, -3 }, 0.5f, glm::vec3{ 0, 0, 1 }));
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 2, 0, -6 }, 1.0f, glm::vec3{ 0, 1, 0 }));

    scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0, -1, 0, }, glm::vec3{ 0, 1, 0 }, glm::vec3{ 0, 1, 1 }));

    scene.Render(framebuffer, camera, 32, 1);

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