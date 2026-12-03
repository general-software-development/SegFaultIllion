#include <string>
#include <string_view>
#include <memory>
#include <expected>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <utility>

using u64 = uint64_t;
using flag_t = unsigned char;

namespace OGE {
    enum class Errno : u64 {
        VideoInitFailed = 1,
        FailedWindowDetailRefresh = 2,
        FailedWindowDetailSync = 3
    };
    
    template <typename T = void>
    class Error {
        public:
        const Errno no;
        std::string message;
        T data;
        inline Error(const Errno no, std::string message, T&& data)
        : no(no), message(message), data(std::forward<T>(data))
        {}
        inline Error(const Errno no, std::string_view message, T&& data)
        : no(no), message(message), data(std::forward<T>(data))
        {}
    };

    template <>
    class Error<void> {
        public:
        const Errno no;
        std::string message;
        inline Error(const Errno no, std::string message)
        : no(no), message(message)
        {}
        inline Error(const Errno no, std::string_view message)
        : no(no), message(message)
        {}
    };

    template <typename T, typename E = void>
    using ErrorOr = std::expected<T, Error<E>>;

    template <typename T, typename E = void>
    T MUST(ErrorOr<T, E> result) {
        if (!result.has_value()) {
            throw std::move(result).error();
        }
        if constexpr (!std::is_void_v<T>)
            return std::move(result.value());
    }

    template <typename T = double>
    class Vec2 {
        public:
        T x;
        T y;

        Vec2(T x, T y) {
            this->x = x;
            this->y = y;
        }

        Vec2<T> operator+ (Vec2<T> other) {
            return Vec2<T>{x + other.x, y + other.y};
        }
        Vec2<T> operator- (Vec2<T> other) {
            return Vec2<T>{x - other.x, y - other.y};
        }
    };

    class Window {
        public:
        std::string_view name;
        Vec2<u64> dimensions { 800, 600 };
        flag_t fullscreen = false;
        flag_t resizeable = true;
        flag_t borderless = false;
        flag_t hidden = false;
        flag_t maximised = false;
        flag_t minimised = false;
        flag_t always_on_top = false;
        
        Window();
        ~Window();
        ErrorOr<void, std::string> RefreshDetails();
        ErrorOr<void, std::string> SyncDetails();

        private:
        SDL_Window* window;
    };

    class ResourceManager {
        public:
        static ErrorOr<void> requestVideo();

        private:
        flag_t video_init = false;
    };
}

inline constexpr std::string_view operator ""sv(const char* msg, u64 length) {
    return std::string_view(msg, length);
}
