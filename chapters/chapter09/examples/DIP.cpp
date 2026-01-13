/**
 * Chapter 09 - DIP (Dependency Inversion Principle)
 * 의존성 역전 원칙: 고수준 모듈이 저수준 모듈에 의존하면 안 된다
 *
 * 컴파일: g++ -o DIP DIP.cpp
 * 실행: ./DIP
 */
#include <iostream>
#include <string>
#include <memory>
#include <vector>

// ❌ 나쁜 예: 고수준 모듈이 저수준 모듈에 직접 의존

class BadFileLogger {
public:
    void log(const std::string& message) {
        std::cout << "[FILE] " << message << std::endl;
    }
};

class BadGameEngine {
    BadFileLogger logger;  // 구체 클래스에 직접 의존!

public:
    void run() {
        logger.log("Game started");
        // 콘솔 로거로 바꾸려면? 코드 수정 필요!
    }
};

// ✅ 좋은 예: 추상화에 의존

// 추상 인터페이스 (고수준)
class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const std::string& message) = 0;
    virtual void error(const std::string& message) = 0;
};

class IRenderer {
public:
    virtual ~IRenderer() = default;
    virtual void clear() = 0;
    virtual void draw(const std::string& sprite, float x, float y) = 0;
    virtual void present() = 0;
};

class IAudioSystem {
public:
    virtual ~IAudioSystem() = default;
    virtual void playSound(const std::string& sound) = 0;
    virtual void playMusic(const std::string& music) = 0;
    virtual void stopMusic() = 0;
};

class IInputHandler {
public:
    virtual ~IInputHandler() = default;
    virtual bool isKeyPressed(int key) = 0;
    virtual void update() = 0;
};

// 구체 구현들 (저수준)

class ConsoleLogger : public ILogger {
public:
    void log(const std::string& message) override {
        std::cout << "[LOG] " << message << std::endl;
    }
    void error(const std::string& message) override {
        std::cout << "[ERROR] " << message << std::endl;
    }
};

class FileLogger : public ILogger {
    std::string filename;
public:
    FileLogger(const std::string& file) : filename(file) {}

    void log(const std::string& message) override {
        std::cout << "[FILE:" << filename << "] " << message << std::endl;
    }
    void error(const std::string& message) override {
        std::cout << "[FILE:" << filename << " ERROR] " << message << std::endl;
    }
};

class SDLRenderer : public IRenderer {
public:
    void clear() override {
        std::cout << "SDL: Clear screen" << std::endl;
    }
    void draw(const std::string& sprite, float x, float y) override {
        std::cout << "SDL: Draw " << sprite << " at (" << x << ", " << y << ")" << std::endl;
    }
    void present() override {
        std::cout << "SDL: Present" << std::endl;
    }
};

class OpenGLRenderer : public IRenderer {
public:
    void clear() override {
        std::cout << "OpenGL: Clear screen" << std::endl;
    }
    void draw(const std::string& sprite, float x, float y) override {
        std::cout << "OpenGL: Draw " << sprite << " at (" << x << ", " << y << ")" << std::endl;
    }
    void present() override {
        std::cout << "OpenGL: Present" << std::endl;
    }
};

class SDLAudio : public IAudioSystem {
public:
    void playSound(const std::string& sound) override {
        std::cout << "SDL Audio: Playing " << sound << std::endl;
    }
    void playMusic(const std::string& music) override {
        std::cout << "SDL Audio: Playing music " << music << std::endl;
    }
    void stopMusic() override {
        std::cout << "SDL Audio: Stop music" << std::endl;
    }
};

class KeyboardInput : public IInputHandler {
public:
    bool isKeyPressed(int key) override {
        std::cout << "Checking key " << key << std::endl;
        return false;
    }
    void update() override {
        std::cout << "Keyboard: Poll events" << std::endl;
    }
};

// 고수준 모듈 - 추상화에만 의존!
class GameEngine {
    std::shared_ptr<ILogger> logger;
    std::shared_ptr<IRenderer> renderer;
    std::shared_ptr<IAudioSystem> audio;
    std::shared_ptr<IInputHandler> input;
    bool running;

public:
    // 의존성 주입 (Dependency Injection)
    GameEngine(
        std::shared_ptr<ILogger> log,
        std::shared_ptr<IRenderer> rend,
        std::shared_ptr<IAudioSystem> aud,
        std::shared_ptr<IInputHandler> inp
    ) : logger(log), renderer(rend), audio(aud), input(inp), running(true) {}

    void run() {
        logger->log("=== Game Engine Started ===");

        audio->playMusic("bgm.mp3");

        // 게임 루프 시뮬레이션
        for (int frame = 0; frame < 3; frame++) {
            logger->log("Frame " + std::to_string(frame));

            input->update();
            renderer->clear();
            renderer->draw("player.png", 100 + frame * 10, 200);
            renderer->draw("enemy.png", 300, 200);
            renderer->present();
        }

        audio->stopMusic();
        logger->log("=== Game Engine Stopped ===");
    }
};

int main() {
    std::cout << "=== DIP (의존성 역전 원칙) ===" << std::endl;

    std::cout << "\n--- 설정 1: SDL + Console Logger ---" << std::endl;
    {
        auto logger = std::make_shared<ConsoleLogger>();
        auto renderer = std::make_shared<SDLRenderer>();
        auto audio = std::make_shared<SDLAudio>();
        auto input = std::make_shared<KeyboardInput>();

        GameEngine game(logger, renderer, audio, input);
        game.run();
    }

    std::cout << "\n--- 설정 2: OpenGL + File Logger ---" << std::endl;
    {
        auto logger = std::make_shared<FileLogger>("game.log");
        auto renderer = std::make_shared<OpenGLRenderer>();  // 렌더러만 바꿈!
        auto audio = std::make_shared<SDLAudio>();
        auto input = std::make_shared<KeyboardInput>();

        GameEngine game(logger, renderer, audio, input);
        game.run();
    }

    std::cout << "\n=== DIP의 장점 ===" << std::endl;
    std::cout << "- 구현체 교체 용이 (SDL <-> OpenGL)" << std::endl;
    std::cout << "- 테스트용 Mock 객체 주입 가능" << std::endl;
    std::cout << "- 모듈 간 결합도 감소" << std::endl;
    std::cout << "- 플러그인 아키텍처 구현 가능" << std::endl;

    return 0;
}
