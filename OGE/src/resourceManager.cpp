#include <oge.hpp>

using namespace OGE;

ErrorOr<void, void> ResourceManager::requestVideo() {
    if (!SDL_Init(SDL_INIT_VIDEO))
        return std::unexpected(Error<void>(
            Errno::VideoInitFailed,
            std::string(SDL_GetError())
        ));
    
    return {};
}
