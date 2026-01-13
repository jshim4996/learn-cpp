/**
 * Chapter 18 - 윈도우 생성 (SDL2 의사 코드)
 *
 * 이 파일은 SDL2 없이도 개념을 이해할 수 있도록 작성되었습니다.
 * 실제 SDL2 사용 시 주석을 해제하세요.
 *
 * 컴파일 (SDL2):
 *   g++ -std=c++17 -o CreateWindow CreateWindow.cpp $(sdl2-config --cflags --libs)
 */
#include <iostream>
#include <string>

// SDL2 헤더 (실제 사용 시)
// #include <SDL2/SDL.h>

// 윈도우 설정 구조체
struct WindowConfig {
    std::string title = "My Game";
    int width = 800;
    int height = 600;
    bool fullscreen = false;
    bool vsync = true;
    bool resizable = false;
};

// 게임 윈도우 클래스 (개념)
class GameWindow {
private:
    // SDL_Window* window = nullptr;
    // SDL_Renderer* renderer = nullptr;
    WindowConfig config;
    bool isOpen = false;

public:
    GameWindow() = default;

    ~GameWindow() {
        close();
    }

    bool create(const WindowConfig& cfg) {
        config = cfg;

        std::cout << "=== 윈도우 생성 ===" << std::endl;
        std::cout << "제목: " << config.title << std::endl;
        std::cout << "크기: " << config.width << "x" << config.height << std::endl;
        std::cout << "전체화면: " << (config.fullscreen ? "예" : "아니오") << std::endl;
        std::cout << "VSync: " << (config.vsync ? "켜짐" : "꺼짐") << std::endl;

        /*
        // SDL 초기화
        if (SDL_Init(SDL_INIT_VIDEO) < 0) {
            std::cerr << "SDL 초기화 실패: " << SDL_GetError() << std::endl;
            return false;
        }

        // 윈도우 플래그 설정
        Uint32 flags = SDL_WINDOW_SHOWN;
        if (config.fullscreen) {
            flags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
        }
        if (config.resizable) {
            flags |= SDL_WINDOW_RESIZABLE;
        }

        // 윈도우 생성
        window = SDL_CreateWindow(
            config.title.c_str(),
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            config.width,
            config.height,
            flags
        );

        if (window == nullptr) {
            std::cerr << "윈도우 생성 실패: " << SDL_GetError() << std::endl;
            return false;
        }

        // 렌더러 생성
        Uint32 rendererFlags = SDL_RENDERER_ACCELERATED;
        if (config.vsync) {
            rendererFlags |= SDL_RENDERER_PRESENTVSYNC;
        }

        renderer = SDL_CreateRenderer(window, -1, rendererFlags);
        if (renderer == nullptr) {
            std::cerr << "렌더러 생성 실패: " << SDL_GetError() << std::endl;
            return false;
        }
        */

        isOpen = true;
        std::cout << "윈도우 생성 완료!" << std::endl;
        return true;
    }

    void close() {
        if (!isOpen) return;

        std::cout << "윈도우 닫기" << std::endl;

        /*
        if (renderer) {
            SDL_DestroyRenderer(renderer);
            renderer = nullptr;
        }
        if (window) {
            SDL_DestroyWindow(window);
            window = nullptr;
        }
        SDL_Quit();
        */

        isOpen = false;
    }

    // 화면 크기 변경
    void resize(int width, int height) {
        config.width = width;
        config.height = height;
        std::cout << "윈도우 크기 변경: " << width << "x" << height << std::endl;
        // SDL_SetWindowSize(window, width, height);
    }

    // 전체화면 토글
    void toggleFullscreen() {
        config.fullscreen = !config.fullscreen;
        std::cout << "전체화면: " << (config.fullscreen ? "켜짐" : "꺼짐") << std::endl;
        /*
        if (config.fullscreen) {
            SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP);
        } else {
            SDL_SetWindowFullscreen(window, 0);
        }
        */
    }

    // 제목 변경
    void setTitle(const std::string& title) {
        config.title = title;
        std::cout << "윈도우 제목 변경: " << title << std::endl;
        // SDL_SetWindowTitle(window, title.c_str());
    }

    int getWidth() const { return config.width; }
    int getHeight() const { return config.height; }
    bool isFullscreen() const { return config.fullscreen; }
    bool getIsOpen() const { return isOpen; }
};

int main() {
    std::cout << "=== SDL2 윈도우 생성 예제 ===" << std::endl;

    // 기본 윈도우
    GameWindow window;
    WindowConfig config;
    config.title = "My 2D Game";
    config.width = 1280;
    config.height = 720;
    config.vsync = true;

    if (!window.create(config)) {
        return 1;
    }

    std::cout << "\n=== 윈도우 조작 ===" << std::endl;

    // 제목 변경
    window.setTitle("My 2D Game - Level 1");

    // 크기 변경
    window.resize(1920, 1080);

    // 전체화면 토글
    window.toggleFullscreen();
    window.toggleFullscreen();

    std::cout << "\n=== 윈도우 정보 ===" << std::endl;
    std::cout << "현재 크기: " << window.getWidth() << "x" << window.getHeight() << std::endl;
    std::cout << "전체화면: " << (window.isFullscreen() ? "예" : "아니오") << std::endl;

    // 정리
    window.close();

    std::cout << "\n=== 윈도우 플래그 설명 ===" << std::endl;
    std::cout << "SDL_WINDOW_SHOWN: 윈도우 표시" << std::endl;
    std::cout << "SDL_WINDOW_FULLSCREEN: 전체화면 (해상도 변경)" << std::endl;
    std::cout << "SDL_WINDOW_FULLSCREEN_DESKTOP: 전체화면 (해상도 유지)" << std::endl;
    std::cout << "SDL_WINDOW_RESIZABLE: 크기 조절 가능" << std::endl;
    std::cout << "SDL_WINDOW_BORDERLESS: 테두리 없음" << std::endl;

    return 0;
}
