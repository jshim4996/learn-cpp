/**
 * Chapter 17 - SDL2/SFML 설치 확인용
 *
 * SDL2 컴파일:
 *   macOS: g++ -std=c++17 -o SetupTest SetupTest.cpp $(sdl2-config --cflags --libs)
 *   Linux: g++ -std=c++17 -o SetupTest SetupTest.cpp -lSDL2
 *   Windows: g++ -std=c++17 -o SetupTest SetupTest.cpp -lSDL2main -lSDL2
 *
 * SFML 컴파일:
 *   g++ -std=c++17 -o SetupTest SetupTest.cpp -lsfml-graphics -lsfml-window -lsfml-system
 *
 * 실행: ./SetupTest
 */
#include <iostream>

// SDL2 테스트
#ifdef USE_SDL2
#include <SDL2/SDL.h>

int main(int argc, char* argv[]) {
    std::cout << "=== SDL2 설치 테스트 ===" << std::endl;

    // SDL 초기화
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        std::cerr << "SDL 초기화 실패: " << SDL_GetError() << std::endl;
        return 1;
    }
    std::cout << "SDL2 초기화 성공!" << std::endl;

    // SDL 버전 확인
    SDL_version compiled;
    SDL_version linked;
    SDL_VERSION(&compiled);
    SDL_GetVersion(&linked);

    std::cout << "컴파일된 SDL 버전: "
              << (int)compiled.major << "."
              << (int)compiled.minor << "."
              << (int)compiled.patch << std::endl;

    std::cout << "링크된 SDL 버전: "
              << (int)linked.major << "."
              << (int)linked.minor << "."
              << (int)linked.patch << std::endl;

    // 윈도우 테스트
    SDL_Window* window = SDL_CreateWindow(
        "SDL2 Setup Test",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        640, 480,
        SDL_WINDOW_SHOWN
    );

    if (window == nullptr) {
        std::cerr << "윈도우 생성 실패: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }
    std::cout << "윈도우 생성 성공!" << std::endl;

    // 렌더러 테스트
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr) {
        std::cerr << "렌더러 생성 실패: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    std::cout << "렌더러 생성 성공!" << std::endl;

    // 화면 그리기 테스트
    SDL_SetRenderDrawColor(renderer, 100, 149, 237, 255);  // 코니플라워 블루
    SDL_RenderClear(renderer);
    SDL_RenderPresent(renderer);

    std::cout << "\n윈도우가 2초간 표시됩니다..." << std::endl;
    SDL_Delay(2000);

    // 정리
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    std::cout << "\n=== SDL2 설치 완료! ===" << std::endl;
    return 0;
}

#else
// SFML 테스트 (기본)
// #include <SFML/Graphics.hpp>

int main() {
    std::cout << "=== 그래픽 라이브러리 설치 테스트 ===" << std::endl;
    std::cout << std::endl;

    std::cout << "이 파일은 SDL2 또는 SFML 설치 확인용입니다." << std::endl;
    std::cout << std::endl;

    std::cout << "=== SDL2 설치 방법 ===" << std::endl;
    std::cout << "macOS:   brew install sdl2 sdl2_image sdl2_ttf sdl2_mixer" << std::endl;
    std::cout << "Ubuntu:  sudo apt install libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev" << std::endl;
    std::cout << "Windows: vcpkg install sdl2 sdl2-image sdl2-ttf sdl2-mixer" << std::endl;
    std::cout << std::endl;

    std::cout << "=== SFML 설치 방법 ===" << std::endl;
    std::cout << "macOS:   brew install sfml" << std::endl;
    std::cout << "Ubuntu:  sudo apt install libsfml-dev" << std::endl;
    std::cout << "Windows: vcpkg install sfml" << std::endl;
    std::cout << std::endl;

    std::cout << "=== 컴파일 방법 ===" << std::endl;
    std::cout << "SDL2로 컴파일: g++ -DUSE_SDL2 -std=c++17 -o SetupTest SetupTest.cpp $(sdl2-config --cflags --libs)" << std::endl;
    std::cout << "SFML로 컴파일: g++ -DUSE_SFML -std=c++17 -o SetupTest SetupTest.cpp -lsfml-graphics -lsfml-window -lsfml-system" << std::endl;
    std::cout << std::endl;

    std::cout << "=== 프로젝트 구조 권장 ===" << std::endl;
    std::cout << "project/" << std::endl;
    std::cout << "├── CMakeLists.txt" << std::endl;
    std::cout << "├── src/" << std::endl;
    std::cout << "│   ├── main.cpp" << std::endl;
    std::cout << "│   ├── Game.cpp" << std::endl;
    std::cout << "│   └── ..." << std::endl;
    std::cout << "├── include/" << std::endl;
    std::cout << "│   ├── Game.h" << std::endl;
    std::cout << "│   └── ..." << std::endl;
    std::cout << "├── assets/" << std::endl;
    std::cout << "│   ├── images/" << std::endl;
    std::cout << "│   ├── sounds/" << std::endl;
    std::cout << "│   └── fonts/" << std::endl;
    std::cout << "└── build/" << std::endl;

    return 0;
}
#endif
