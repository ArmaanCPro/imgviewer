#include <iostream>
#include <filesystem>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

static constexpr auto MAX_WIDTH = 1280.0f;
static constexpr auto MAX_HEIGHT = 720.0f;

int main(int argc, char* argv[])
{
    std::filesystem::path image_path;
    if (argc != 2)
    {
        SDL_Log("Enter the image path\n");
        std::cin >> image_path;
    }
    else
    {
        image_path = argv[1];
    }

    SDL_Surface* image_texture = IMG_Load(image_path.c_str());
    if (!image_texture)
    {
        SDL_LogCritical(0, "Failed to load texture: %s. %s", image_path.c_str(), SDL_GetError());
        return -1;
    }

    // keep max dimensions but resized to image's aspect ratio
    auto width = image_texture->w;
    auto height = image_texture->h;
    if (width > static_cast<int>(MAX_WIDTH) || height > static_cast<int>(MAX_HEIGHT))
    {
        const auto wi = static_cast<float>(image_texture->w);
        const auto hi = static_cast<float>(image_texture->h);
        const auto ri = wi / hi; // image aspect ratio
        const auto rs = MAX_WIDTH / MAX_HEIGHT; // screen aspect ratio
        const float scale_factor = rs > ri ? (MAX_HEIGHT / hi) : (MAX_WIDTH / wi);

        width = static_cast<int>(wi * scale_factor);
        height = static_cast<int>(hi * scale_factor);
    }
    SDL_Log("%i, %i", width, height);

    if (SDL_Init(SDL_INIT_VIDEO) == 0)
    {
        SDL_LogCritical(0, "Could not initialize SDL3! %s", SDL_GetError());
        return -1;
    }

    SDL_Window* window = SDL_CreateWindow("imgviewer", width, height, 0 );

    SDL_Surface* surface = SDL_GetWindowSurface(window);

    bool running = true;
    SDL_Event event;
    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                running = false;
            }
        }

        SDL_BlitSurfaceScaled(image_texture, nullptr, surface, nullptr, SDL_SCALEMODE_LINEAR);

        SDL_UpdateWindowSurface(window);
        SDL_Delay(10u);
    }

    SDL_DestroySurface(image_texture);

    SDL_DestroyWindow(window);
    SDL_Quit();
}

