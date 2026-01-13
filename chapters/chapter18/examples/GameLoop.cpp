/**
 * Chapter 18 - 게임 루프
 *
 * 게임 루프의 기본 구조와 패턴
 */
#include <iostream>
#include <chrono>
#include <thread>

// 게임 루프 패턴
class Game {
private:
    bool running = false;
    int frameCount = 0;
    float fps = 0.0f;

    // 게임 상태 (시뮬레이션)
    float playerX = 0.0f;
    float playerY = 0.0f;
    int score = 0;

public:
    void init() {
        std::cout << "=== 게임 초기화 ===" << std::endl;
        running = true;
        playerX = 100.0f;
        playerY = 100.0f;
        score = 0;
    }

    void handleEvents() {
        // 이벤트 처리
        // SDL_PollEvent() 등으로 입력 처리

        // 시뮬레이션: 10 프레임 후 종료
        if (frameCount >= 10) {
            running = false;
        }
    }

    void update(float deltaTime) {
        // 게임 로직 업데이트
        std::cout << "[Frame " << frameCount << "] Update (dt=" << deltaTime << "s)" << std::endl;

        // 플레이어 이동 (시뮬레이션)
        playerX += 5.0f * deltaTime;
        score += 10;

        frameCount++;
    }

    void render() {
        // 화면 그리기
        std::cout << "  Render: Player at (" << playerX << ", " << playerY << "), Score: " << score << std::endl;

        /*
        // SDL2 렌더링
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // 게임 오브젝트 그리기
        // ...

        SDL_RenderPresent(renderer);
        */
    }

    void cleanup() {
        std::cout << "\n=== 게임 종료 ===" << std::endl;
        std::cout << "총 프레임: " << frameCount << std::endl;
        std::cout << "최종 점수: " << score << std::endl;
    }

    bool isRunning() const { return running; }
    void quit() { running = false; }
};

// 기본 게임 루프
void basicGameLoop() {
    std::cout << "\n===== 기본 게임 루프 =====" << std::endl;

    Game game;
    game.init();

    auto lastTime = std::chrono::high_resolution_clock::now();

    while (game.isRunning()) {
        // 델타 타임 계산
        auto currentTime = std::chrono::high_resolution_clock::now();
        float deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();
        lastTime = currentTime;

        // 게임 루프 3단계
        game.handleEvents();
        game.update(deltaTime);
        game.render();

        // 프레임 간격 (시뮬레이션용)
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    game.cleanup();
}

// 고정 타임스텝 게임 루프
void fixedTimestepLoop() {
    std::cout << "\n===== 고정 타임스텝 게임 루프 =====" << std::endl;

    const float FIXED_DT = 1.0f / 60.0f;  // 60fps
    float accumulator = 0.0f;
    int frame = 0;

    auto lastTime = std::chrono::high_resolution_clock::now();

    while (frame < 10) {  // 시뮬레이션: 10 물리 업데이트
        auto currentTime = std::chrono::high_resolution_clock::now();
        float frameTime = std::chrono::duration<float>(currentTime - lastTime).count();
        lastTime = currentTime;

        // 너무 큰 프레임 시간 제한
        if (frameTime > 0.25f) {
            frameTime = 0.25f;
        }

        accumulator += frameTime;

        // 고정 타임스텝으로 물리/로직 업데이트
        while (accumulator >= FIXED_DT) {
            std::cout << "  Physics Update #" << frame << " (dt=" << FIXED_DT << ")" << std::endl;
            // game.fixedUpdate(FIXED_DT);
            accumulator -= FIXED_DT;
            frame++;
        }

        // 보간값 계산 (부드러운 렌더링용)
        float alpha = accumulator / FIXED_DT;
        std::cout << "  Render (interpolation: " << alpha << ")" << std::endl;
        // game.render(alpha);

        std::this_thread::sleep_for(std::chrono::milliseconds(30));  // 시뮬레이션
    }
}

// 프레임 제한 게임 루프
void frameRateLimitedLoop() {
    std::cout << "\n===== 프레임 제한 게임 루프 =====" << std::endl;

    const int TARGET_FPS = 60;
    const float TARGET_FRAME_TIME = 1.0f / TARGET_FPS;

    for (int frame = 0; frame < 5; frame++) {
        auto frameStart = std::chrono::high_resolution_clock::now();

        // 게임 로직
        std::cout << "Frame " << frame << " - Update & Render" << std::endl;

        // 프레임 시간 계산
        auto frameEnd = std::chrono::high_resolution_clock::now();
        float frameTime = std::chrono::duration<float>(frameEnd - frameStart).count();

        // 남은 시간만큼 대기
        float sleepTime = TARGET_FRAME_TIME - frameTime;
        if (sleepTime > 0) {
            std::cout << "  Sleeping for " << (sleepTime * 1000) << "ms" << std::endl;
            std::this_thread::sleep_for(std::chrono::duration<float>(sleepTime));
        }
    }
}

int main() {
    std::cout << "=== 게임 루프 패턴 ===" << std::endl;

    // 기본 게임 루프
    basicGameLoop();

    // 고정 타임스텝
    fixedTimestepLoop();

    // 프레임 제한
    frameRateLimitedLoop();

    std::cout << "\n=== 게임 루프 요약 ===" << std::endl;
    std::cout << "1. 기본 루프: while(running) { input, update, render }" << std::endl;
    std::cout << "2. 고정 타임스텝: 물리 연산의 일관성 보장" << std::endl;
    std::cout << "3. 가변 타임스텝: deltaTime으로 프레임 독립적 이동" << std::endl;
    std::cout << "4. 프레임 제한: 목표 FPS 유지" << std::endl;

    return 0;
}
