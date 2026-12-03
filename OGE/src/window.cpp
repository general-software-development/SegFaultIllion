#include <oge.hpp>

using namespace OGE;

Window::Window() {
    ResourceManager::requestVideo();
    this->name = "Unnamed Application";
    this->window = SDL_CreateWindow(
        this->name.data(),
        dimensions.x,
        dimensions.y,
        (fullscreen ? SDL_WINDOW_FULLSCREEN : 0)
        | (resizeable ? SDL_WINDOW_RESIZABLE : 0)
        | (borderless ? SDL_WINDOW_BORDERLESS : 0)
        | (hidden ? SDL_WINDOW_HIDDEN : 0)
        | (maximised ? SDL_WINDOW_MAXIMIZED : 0)
        | (minimised ? SDL_WINDOW_MINIMIZED : 0)
        | (always_on_top ? SDL_WINDOW_ALWAYS_ON_TOP : 0)
    );
}

Window::~Window() {
    SDL_DestroyWindow(this->window);
}

ErrorOr<void, std::string> Window::RefreshDetails() {
    flag_t success = true;

    success &= SDL_SetWindowTitle(window, name.data());

    success &= SDL_SetWindowSize(
        window,
        static_cast<int>(dimensions.x),
        static_cast<int>(dimensions.y)
    );

    success &= SDL_SetWindowFullscreen(window, fullscreen);
    success &= SDL_SetWindowResizable(window, resizeable);
    success &= SDL_SetWindowBordered(window, !borderless);
    success &= SDL_SetWindowAlwaysOnTop(window, always_on_top);

    if (hidden)
        success &= SDL_HideWindow(window);
    else
        success &= SDL_ShowWindow(window);

    if (maximised)
        success &= SDL_MaximizeWindow(window);
    else if (minimised)
        success &= SDL_MinimizeWindow(window);
    else
        success &= SDL_RestoreWindow(window);

    if (!success) {
        return std::unexpected(Error<std::string>(
            Errno::FailedWindowDetailRefresh,
            "Failed to refresh window details."sv,
            std::string(SDL_GetError())
        ));
    }

    return {};
}

ErrorOr<void, std::string> Window::SyncDetails() {
    name = SDL_GetWindowTitle(window);

    int width, height;

    if (SDL_GetWindowSize(window, &width, &height)) {
        dimensions.x = width;
        dimensions.y = height;
    } else {
        return std::unexpected(Error<std::string>(
            Errno::FailedWindowDetailSync,
            "Failed to sync window details."sv,
            std::string(SDL_GetError())  
        ));
    }

    SDL_WindowFlags flags = SDL_GetWindowFlags(window);

    fullscreen    = (flags & SDL_WINDOW_FULLSCREEN) != 0;
    resizeable    = (flags & SDL_WINDOW_RESIZABLE) != 0;
    borderless    = (flags & SDL_WINDOW_BORDERLESS) != 0;
    hidden        = (flags & SDL_WINDOW_HIDDEN) != 0;
    maximised     = (flags & SDL_WINDOW_MAXIMIZED) != 0;
    minimised     = (flags & SDL_WINDOW_MINIMIZED) != 0;
    always_on_top = (flags & SDL_WINDOW_ALWAYS_ON_TOP) != 0;

    return {};
}
