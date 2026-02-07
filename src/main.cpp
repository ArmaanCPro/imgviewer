#include <print>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        std::println("Usage: imgviewer <path to image>");
        return -1;
    }

    SDL_Surface* image_texture = IMG_Load(argv[1]);
    if (!image_texture)
    {
        std::println("Failed to load texture: {}. {}", argv[1], SDL_GetError());
        return -1;
    }

    const auto width = std::min(image_texture->w, 1280);
    const auto height = std::min(image_texture->h, 720);

    if (SDL_Init(SDL_INIT_VIDEO) == 0)
    {
        std::println("Could not initialize SDL3! {}", SDL_GetError());
        return -1;
    }

    SDL_Window* window = SDL_CreateWindow("imgviewer", width, height, 0 );

    SDL_Surface* surface = SDL_GetWindowSurface(window);

    SDL_Rect erase_rect = { 0, 0, width, height };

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

        SDL_FillSurfaceRect(surface, &erase_rect, 0x0);

        SDL_BlitSurfaceScaled(image_texture, nullptr, surface, nullptr, SDL_SCALEMODE_LINEAR);

        SDL_UpdateWindowSurface(window);
        SDL_Delay(10u);
    }

    SDL_DestroySurface(image_texture);

    SDL_DestroyWindow(window);
    SDL_Quit();
}

