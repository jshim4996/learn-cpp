/**
 * Chapter 28 - 게임 상태 관리
 *
 * 게임 상태 머신 구현
 *
 * 컴파일: g++ -std=c++17 GameState.cpp -o GameState
 */
#include <iostream>
#include <string>
#include <memory>
#include <stack>
#include <unordered_map>
#include <functional>

// 전방 선언
class GameStateManager;

// 게임 상태 기본 클래스
class GameState {
protected:
    GameStateManager* manager = nullptr;
    std::string name;

public:
    GameState(const std::string& n) : name(n) {}
    virtual ~GameState() = default;

    void setManager(GameStateManager* mgr) { manager = mgr; }
    const std::string& getName() const { return name; }

    // 상태 라이프사이클
    virtual void enter() {
        std::cout << "[" << name << "] Enter" << std::endl;
    }

    virtual void exit() {
        std::cout << "[" << name << "] Exit" << std::endl;
    }

    virtual void pause() {
        std::cout << "[" << name << "] Paused" << std::endl;
    }

    virtual void resume() {
        std::cout << "[" << name << "] Resumed" << std::endl;
    }

    // 게임 루프
    virtual void handleInput() {}
    virtual void update(float deltaTime) {}
    virtual void render() {}
};

// 게임 상태 관리자
class GameStateManager {
private:
    std::stack<std::shared_ptr<GameState>> stateStack;
    std::unordered_map<std::string, std::shared_ptr<GameState>> states;
    bool running = true;

public:
    // 상태 등록
    void registerState(const std::string& name, std::shared_ptr<GameState> state) {
        state->setManager(this);
        states[name] = state;
        std::cout << "Registered state: " << name << std::endl;
    }

    // 상태 변경 (스택 교체)
    void changeState(const std::string& name) {
        if (states.find(name) == states.end()) {
            std::cout << "State not found: " << name << std::endl;
            return;
        }

        // 현재 상태 종료
        if (!stateStack.empty()) {
            stateStack.top()->exit();
            stateStack.pop();
        }

        // 새 상태 시작
        stateStack.push(states[name]);
        stateStack.top()->enter();
    }

    // 상태 푸시 (스택 쌓기)
    void pushState(const std::string& name) {
        if (states.find(name) == states.end()) {
            std::cout << "State not found: " << name << std::endl;
            return;
        }

        // 현재 상태 일시정지
        if (!stateStack.empty()) {
            stateStack.top()->pause();
        }

        // 새 상태 푸시
        stateStack.push(states[name]);
        stateStack.top()->enter();
    }

    // 상태 팝 (이전 상태로)
    void popState() {
        if (stateStack.empty()) return;

        // 현재 상태 종료
        stateStack.top()->exit();
        stateStack.pop();

        // 이전 상태 재개
        if (!stateStack.empty()) {
            stateStack.top()->resume();
        }
    }

    // 현재 상태 가져오기
    GameState* getCurrentState() {
        if (stateStack.empty()) return nullptr;
        return stateStack.top().get();
    }

    // 게임 루프 실행
    void handleInput() {
        if (!stateStack.empty()) {
            stateStack.top()->handleInput();
        }
    }

    void update(float deltaTime) {
        if (!stateStack.empty()) {
            stateStack.top()->update(deltaTime);
        }
    }

    void render() {
        // 모든 스택 상태 렌더링 (투명 오버레이 등)
        std::vector<GameState*> statesToRender;
        std::stack<std::shared_ptr<GameState>> tempStack = stateStack;

        while (!tempStack.empty()) {
            statesToRender.push_back(tempStack.top().get());
            tempStack.pop();
        }

        // 아래부터 위로 렌더링
        for (auto it = statesToRender.rbegin(); it != statesToRender.rend(); ++it) {
            (*it)->render();
        }
    }

    bool isRunning() const { return running; }
    void quit() { running = false; }

    void printStack() const {
        std::cout << "State Stack: ";
        std::stack<std::shared_ptr<GameState>> temp = stateStack;
        std::vector<std::string> names;
        while (!temp.empty()) {
            names.push_back(temp.top()->getName());
            temp.pop();
        }
        for (auto it = names.rbegin(); it != names.rend(); ++it) {
            std::cout << *it;
            if (it + 1 != names.rend()) std::cout << " -> ";
        }
        std::cout << std::endl;
    }
};

// 구체적인 게임 상태들
class TitleState : public GameState {
public:
    TitleState() : GameState("Title") {}

    void enter() override {
        GameState::enter();
        std::cout << "  Press ENTER to start" << std::endl;
    }

    void handleInput() override {
        // 시뮬레이션: Enter 누름
        std::cout << "  [Input: ENTER pressed]" << std::endl;
        manager->changeState("MainMenu");
    }

    void render() override {
        std::cout << "  [Render] Title Screen" << std::endl;
    }
};

class MainMenuState : public GameState {
public:
    MainMenuState() : GameState("MainMenu") {}

    void render() override {
        std::cout << "  [Render] Main Menu" << std::endl;
        std::cout << "    1. New Game" << std::endl;
        std::cout << "    2. Load Game" << std::endl;
        std::cout << "    3. Options" << std::endl;
        std::cout << "    4. Quit" << std::endl;
    }
};

class PlayState : public GameState {
private:
    float gameTime = 0;

public:
    PlayState() : GameState("Play") {}

    void update(float deltaTime) override {
        gameTime += deltaTime;
        std::cout << "  [Update] Game time: " << gameTime << "s" << std::endl;
    }

    void render() override {
        std::cout << "  [Render] Game World" << std::endl;
    }
};

class PauseState : public GameState {
public:
    PauseState() : GameState("Pause") {}

    void render() override {
        std::cout << "  [Render] Pause Overlay" << std::endl;
        std::cout << "    PAUSED" << std::endl;
        std::cout << "    Press ESC to resume" << std::endl;
    }
};

class GameOverState : public GameState {
public:
    GameOverState() : GameState("GameOver") {}

    void render() override {
        std::cout << "  [Render] Game Over Screen" << std::endl;
        std::cout << "    GAME OVER" << std::endl;
        std::cout << "    Score: 12345" << std::endl;
    }
};

int main() {
    std::cout << "=== 게임 상태 관리 ===" << std::endl;

    GameStateManager gsm;

    // 상태 등록
    std::cout << "\n--- 상태 등록 ---" << std::endl;
    gsm.registerState("Title", std::make_shared<TitleState>());
    gsm.registerState("MainMenu", std::make_shared<MainMenuState>());
    gsm.registerState("Play", std::make_shared<PlayState>());
    gsm.registerState("Pause", std::make_shared<PauseState>());
    gsm.registerState("GameOver", std::make_shared<GameOverState>());

    // 게임 시작
    std::cout << "\n--- 게임 시작 ---" << std::endl;
    gsm.changeState("Title");
    gsm.printStack();
    gsm.render();

    // 타이틀 -> 메인 메뉴
    std::cout << "\n--- 타이틀에서 입력 ---" << std::endl;
    gsm.handleInput();
    gsm.printStack();
    gsm.render();

    // 메인 메뉴 -> 플레이
    std::cout << "\n--- 게임 시작 ---" << std::endl;
    gsm.changeState("Play");
    gsm.printStack();

    // 게임 업데이트
    std::cout << "\n--- 게임 루프 ---" << std::endl;
    for (int i = 0; i < 3; i++) {
        gsm.update(0.016f);
    }
    gsm.render();

    // 일시정지 (푸시)
    std::cout << "\n--- 일시정지 (Push) ---" << std::endl;
    gsm.pushState("Pause");
    gsm.printStack();
    gsm.render();

    // 일시정지 해제 (팝)
    std::cout << "\n--- 재개 (Pop) ---" << std::endl;
    gsm.popState();
    gsm.printStack();
    gsm.render();

    // 게임 오버
    std::cout << "\n--- 게임 오버 ---" << std::endl;
    gsm.changeState("GameOver");
    gsm.printStack();
    gsm.render();

    std::cout << "\n=== 상태 관리 패턴 ===" << std::endl;
    std::cout << "- changeState: 완전히 전환" << std::endl;
    std::cout << "- pushState: 스택에 추가 (오버레이)" << std::endl;
    std::cout << "- popState: 이전 상태로 복귀" << std::endl;

    std::cout << "\n=== 일반적인 상태 흐름 ===" << std::endl;
    std::cout << "Title -> MainMenu -> Play" << std::endl;
    std::cout << "Play -> [Push] Pause -> [Pop] Play" << std::endl;
    std::cout << "Play -> GameOver -> MainMenu" << std::endl;

    return 0;
}
