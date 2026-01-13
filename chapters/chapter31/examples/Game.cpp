/**
 * Chapter 31 - 횡스크롤 액션 게임
 *
 * 게임 클래스 구현 (헤더 포함)
 *
 * 이 파일은 Game.h를 포함하며, 시뮬레이션용 독립 실행 가능
 * 컴파일: g++ -std=c++17 Game.cpp -o GameTest
 */
#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include <chrono>

// ========== Game.h 내용 ==========
#ifndef GAME_H
#define GAME_H

// 게임 상태
enum class GameState {
    Title,
    Playing,
    Paused,
    GameOver,
    StageComplete
};

// 게임 설정
struct GameConfig {
    int screenWidth = 800;
    int screenHeight = 600;
    std::string title = "Side Scroll Action";
    bool fullscreen = false;
    float targetFPS = 60.0f;
};

// 게임 클래스
class Game {
private:
    GameConfig config;
    GameState state = GameState::Title;
    bool running = false;

    // 게임 시간
    float totalTime = 0;
    float deltaTime = 0;
    int frameCount = 0;

    // 스테이지
    int currentStage = 1;
    int maxStages = 3;

    // 점수
    int score = 0;
    int lives = 3;

public:
    bool init(const std::string& title, int width, int height);
    void run();
    void quit();

    // 게임 루프
    void handleInput();
    void update(float dt);
    void render();

    // 상태 전환
    void changeState(GameState newState);
    void startGame();
    void pauseGame();
    void resumeGame();
    void gameOver();
    void stageComplete();
    void nextStage();

    // Getters
    GameState getState() const { return state; }
    int getScore() const { return score; }
    int getLives() const { return lives; }
    bool isRunning() const { return running; }

private:
    void updateTitle(float dt);
    void updatePlaying(float dt);
    void updatePaused(float dt);
    void updateGameOver(float dt);

    void renderTitle();
    void renderPlaying();
    void renderPaused();
    void renderGameOver();
    void renderHUD();
};

#endif // GAME_H
// ========== Game.h 끝 ==========

// ========== Game.cpp 구현 ==========

bool Game::init(const std::string& title, int width, int height) {
    config.title = title;
    config.screenWidth = width;
    config.screenHeight = height;

    std::cout << "Initializing game: " << title << std::endl;
    std::cout << "Resolution: " << width << "x" << height << std::endl;

    // 실제로는 SDL/SFML 초기화
    // SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    // window = SDL_CreateWindow(...);
    // renderer = SDL_CreateRenderer(...);

    // 리소스 로드
    std::cout << "Loading resources..." << std::endl;
    std::cout << "  - Loading sprites..." << std::endl;
    std::cout << "  - Loading sounds..." << std::endl;
    std::cout << "  - Loading stages..." << std::endl;

    running = true;
    state = GameState::Title;

    return true;
}

void Game::run() {
    std::cout << "\n=== Game Loop Start ===" << std::endl;

    // 시뮬레이션: 몇 프레임만 실행
    float dt = 1.0f / 60.0f;
    int maxFrames = 100;

    while (running && frameCount < maxFrames) {
        handleInput();
        update(dt);
        render();

        frameCount++;
        totalTime += dt;

        // 시뮬레이션용 상태 변경
        if (frameCount == 20 && state == GameState::Title) {
            startGame();
        }
        if (frameCount == 50 && state == GameState::Playing) {
            score += 1000;
            stageComplete();
        }
        if (frameCount == 70 && state == GameState::StageComplete) {
            nextStage();
        }
        if (frameCount == 90) {
            quit();
        }
    }

    std::cout << "\n=== Game Loop End ===" << std::endl;
    std::cout << "Total frames: " << frameCount << std::endl;
    std::cout << "Final score: " << score << std::endl;
}

void Game::quit() {
    running = false;
    std::cout << "Game quit requested" << std::endl;
}

void Game::handleInput() {
    // 실제로는 SDL_PollEvent 등으로 입력 처리
    // 시뮬레이션에서는 생략
}

void Game::update(float dt) {
    deltaTime = dt;

    switch (state) {
        case GameState::Title:
            updateTitle(dt);
            break;
        case GameState::Playing:
            updatePlaying(dt);
            break;
        case GameState::Paused:
            updatePaused(dt);
            break;
        case GameState::GameOver:
        case GameState::StageComplete:
            updateGameOver(dt);
            break;
    }
}

void Game::render() {
    // 화면 클리어
    // SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    // SDL_RenderClear(renderer);

    switch (state) {
        case GameState::Title:
            renderTitle();
            break;
        case GameState::Playing:
            renderPlaying();
            renderHUD();
            break;
        case GameState::Paused:
            renderPlaying();
            renderPaused();
            break;
        case GameState::GameOver:
        case GameState::StageComplete:
            renderGameOver();
            break;
    }

    // 화면 표시
    // SDL_RenderPresent(renderer);
}

void Game::changeState(GameState newState) {
    std::cout << "State change -> ";
    switch (newState) {
        case GameState::Title: std::cout << "Title"; break;
        case GameState::Playing: std::cout << "Playing"; break;
        case GameState::Paused: std::cout << "Paused"; break;
        case GameState::GameOver: std::cout << "GameOver"; break;
        case GameState::StageComplete: std::cout << "StageComplete"; break;
    }
    std::cout << std::endl;

    state = newState;
}

void Game::startGame() {
    score = 0;
    lives = 3;
    currentStage = 1;
    changeState(GameState::Playing);
    std::cout << "Starting Stage " << currentStage << std::endl;
}

void Game::pauseGame() {
    if (state == GameState::Playing) {
        changeState(GameState::Paused);
    }
}

void Game::resumeGame() {
    if (state == GameState::Paused) {
        changeState(GameState::Playing);
    }
}

void Game::gameOver() {
    changeState(GameState::GameOver);
    std::cout << "GAME OVER! Final Score: " << score << std::endl;
}

void Game::stageComplete() {
    changeState(GameState::StageComplete);
    std::cout << "Stage " << currentStage << " Complete! Score: " << score << std::endl;
}

void Game::nextStage() {
    currentStage++;
    if (currentStage > maxStages) {
        std::cout << "All stages cleared! YOU WIN!" << std::endl;
        changeState(GameState::GameOver);
    } else {
        std::cout << "Starting Stage " << currentStage << std::endl;
        changeState(GameState::Playing);
    }
}

void Game::updateTitle(float dt) {
    // 타이틀 애니메이션 등
}

void Game::updatePlaying(float dt) {
    // 플레이어 업데이트
    // 적 업데이트
    // 충돌 체크
    // 스테이지 업데이트

    // 시뮬레이션: 점수 증가
    score += 10;
}

void Game::updatePaused(float dt) {
    // 일시정지 메뉴 업데이트
}

void Game::updateGameOver(float dt) {
    // 게임오버/스테이지 완료 애니메이션
}

void Game::renderTitle() {
    if (frameCount % 20 == 0) {
        std::cout << "[Render] Title Screen" << std::endl;
    }
}

void Game::renderPlaying() {
    if (frameCount % 20 == 0) {
        std::cout << "[Render] Stage " << currentStage << " - Playing" << std::endl;
    }
}

void Game::renderPaused() {
    std::cout << "[Render] PAUSED" << std::endl;
}

void Game::renderGameOver() {
    if (frameCount % 20 == 0) {
        std::cout << "[Render] Game Over / Stage Complete" << std::endl;
    }
}

void Game::renderHUD() {
    if (frameCount % 20 == 0) {
        std::cout << "[HUD] Score: " << score << " Lives: " << lives << std::endl;
    }
}

// 테스트용 main (Game.cpp 단독 실행 시)
#ifndef GAME_MAIN_EXISTS
int main() {
    std::cout << "=== Game Class Test ===" << std::endl;

    Game game;
    game.init("Side Scroll Action", 800, 600);
    game.run();

    return 0;
}
#endif
