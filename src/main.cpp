#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <oge.hpp>

int main(int argc, char* argv[])
{
    {
        OGE::Window window = OGE::Window();
        window.name = "SegFaultillion";
        window.dimensions.x = 800;
        window.dimensions.y = 600;
        window.resizeable = true;
        OGE::MUST(window.RefreshDetails());

        bool running = true;
        SDL_Event event;

        while (running)
        {
            while (SDL_PollEvent(&event))
            {
                if (event.type == SDL_EVENT_QUIT)
                    running = false;
            }

            SDL_Delay(1000/60ULL);
        }
    }

    SDL_Quit();

    return 0;
}
