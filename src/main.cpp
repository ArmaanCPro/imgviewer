#include <print>

#include <SDL3/SDL.h>

static constexpr auto HEIGHT = 800;
static constexpr auto WIDTH = 800;

int main(int argc, char* argv[])
{
    if (SDL_Init(SDL_INIT_VIDEO) == 0)
    {
        std::println("Could not initialize SDL3! {}", SDL_GetError());
    }

    SDL_Window* window = SDL_CreateWindow("imgviewer", WIDTH, HEIGHT, 0 );

    SDL_Surface* surface = SDL_GetWindowSurface(window);

    SDL_Rect erase_rect = { 0, 0, WIDTH, HEIGHT };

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

        SDL_UpdateWindowSurface(window);
        SDL_Delay(10u);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
}

