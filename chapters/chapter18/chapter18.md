# Chapter 18. 기본

> 윈도우 생성, 이벤트 처리, 게임 루프

---

## 학습 목표
- 윈도우 생성 및 관리
- 이벤트 처리 (키보드, 마우스, 종료)
- 게임 루프 구조 이해
- Delta Time으로 프레임 레이트 제어

---

## 18-1. 윈도우 생성

### SDL2
```cpp
#include <SDL2/SDL.h>

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow(
        "My Game",              // 제목
        SDL_WINDOWPOS_CENTERED, // X 위치
        SDL_WINDOWPOS_CENTERED, // Y 위치
        800, 600,               // 크기
        SDL_WINDOW_SHOWN        // 플래그
    );

    // 게임 루프...

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
```

### SFML
```cpp
#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(
        sf::VideoMode(800, 600),
        "My Game"
    );

    // 게임 루프...

    return 0;
}
```

---

## 18-2. 이벤트 처리

### SDL2
```cpp
bool running = true;
SDL_Event event;

while (running) {
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                running = false;
                break;
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    running = false;
                }
                break;
        }
    }
}
```

### SFML
```cpp
while (window.isOpen()) {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Escape) {
                window.close();
            }
        }
    }
}
```

---

## 18-3. 게임 루프 구조

### 기본 게임 루프
```cpp
bool running = true;

while (running) {
    // 1. 입력 처리
    processInput();

    // 2. 게임 로직 업데이트
    update();

    // 3. 렌더링
    render();
}
```

### 전체 예제 (SDL2)
```cpp
class Game {
    SDL_Window* window;
    SDL_Renderer* renderer;
    bool running;

public:
    bool init() {
        SDL_Init(SDL_INIT_VIDEO);
        window = SDL_CreateWindow("Game", SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_SHOWN);
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
        running = true;
        return true;
    }

    void handleEvents() {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
        }
    }

    void update() {
        // 게임 로직
    }

    void render() {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        // 그리기...
        SDL_RenderPresent(renderer);
    }

    void run() {
        while (running) {
            handleEvents();
            update();
            render();
        }
    }

    void cleanup() {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }
};
```

---

## 18-4. 프레임 레이트 제어 (Delta Time)

### Delta Time 개념
프레임 간 경과 시간으로 일정한 게임 속도 유지

```cpp
// Delta Time 없이 (프레임 의존)
player.x += 5;  // 60fps: 초당 300, 30fps: 초당 150

// Delta Time 사용 (시간 의존)
player.x += 300 * deltaTime;  // 항상 초당 300
```

### SDL2 구현
```cpp
Uint32 lastTime = SDL_GetTicks();
float deltaTime = 0.0f;

while (running) {
    Uint32 currentTime = SDL_GetTicks();
    deltaTime = (currentTime - lastTime) / 1000.0f;  // 초 단위
    lastTime = currentTime;

    handleEvents();
    update(deltaTime);
    render();

    // 프레임 제한 (선택)
    SDL_Delay(16);  // ~60fps
}

void update(float deltaTime) {
    player.x += player.speed * deltaTime;
}
```

### SFML 구현
```cpp
sf::Clock clock;

while (window.isOpen()) {
    float deltaTime = clock.restart().asSeconds();

    handleEvents();
    update(deltaTime);
    render();
}
```

---

## 실무 포인트
> 게임 루프는 게임의 심장 - 잘 설계해야 함.
> Delta Time은 필수 - 없으면 기기마다 게임 속도 달라짐.

---

## 예제 파일
- `examples/CreateWindow.cpp` - 윈도우 생성
- `examples/EventHandling.cpp` - 이벤트 처리
- `examples/GameLoop.cpp` - 게임 루프
- `examples/DeltaTime.cpp` - 프레임 레이트 제어

---

## 다음 단계
→ Chapter 19: 렌더링
