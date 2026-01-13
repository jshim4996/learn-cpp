/**
 * Chapter 28 - 씬 전환
 *
 * 게임 씬(레벨) 관리 시스템
 *
 * 컴파일: g++ -std=c++17 SceneManager.cpp -o SceneManager
 */
#include <iostream>
#include <string>
#include <memory>
#include <unordered_map>
#include <vector>
#include <functional>

// 전방 선언
class SceneManager;

// 씬 전환 효과
enum class TransitionType {
    None,
    Fade,
    Slide,
    Wipe,
    CrossFade
};

std::string transitionToString(TransitionType type) {
    switch (type) {
        case TransitionType::None: return "None";
        case TransitionType::Fade: return "Fade";
        case TransitionType::Slide: return "Slide";
        case TransitionType::Wipe: return "Wipe";
        case TransitionType::CrossFade: return "CrossFade";
    }
    return "Unknown";
}

// 씬 전환 정보
struct TransitionInfo {
    TransitionType type = TransitionType::Fade;
    float duration = 0.5f;
    float progress = 0;
    bool inProgress = false;
    bool fadingOut = true;  // true: 페이드 아웃, false: 페이드 인
};

// 씬 기본 클래스
class Scene {
protected:
    SceneManager* manager = nullptr;
    std::string name;
    bool loaded = false;

public:
    Scene(const std::string& n) : name(n) {}
    virtual ~Scene() = default;

    void setManager(SceneManager* mgr) { manager = mgr; }
    const std::string& getName() const { return name; }
    bool isLoaded() const { return loaded; }

    // 씬 라이프사이클
    virtual void load() {
        std::cout << "[" << name << "] Loading..." << std::endl;
        loaded = true;
        std::cout << "[" << name << "] Loaded!" << std::endl;
    }

    virtual void unload() {
        std::cout << "[" << name << "] Unloading..." << std::endl;
        loaded = false;
    }

    virtual void enter() {
        std::cout << "[" << name << "] Enter" << std::endl;
    }

    virtual void exit() {
        std::cout << "[" << name << "] Exit" << std::endl;
    }

    // 게임 루프
    virtual void handleInput() {}
    virtual void update(float deltaTime) {}
    virtual void render() {}
};

// 씬 관리자
class SceneManager {
private:
    std::unordered_map<std::string, std::shared_ptr<Scene>> scenes;
    std::shared_ptr<Scene> currentScene;
    std::shared_ptr<Scene> nextScene;

    TransitionInfo transition;

    // 로딩 상태
    bool loading = false;
    std::function<void()> onLoadComplete;

public:
    // 씬 등록
    void registerScene(const std::string& name, std::shared_ptr<Scene> scene) {
        scene->setManager(this);
        scenes[name] = scene;
        std::cout << "Registered scene: " << name << std::endl;
    }

    // 씬 전환 (전환 효과 포함)
    void changeScene(const std::string& name, TransitionType transType = TransitionType::Fade,
                     float duration = 0.5f) {
        if (scenes.find(name) == scenes.end()) {
            std::cout << "Scene not found: " << name << std::endl;
            return;
        }

        if (transition.inProgress) {
            std::cout << "Transition already in progress!" << std::endl;
            return;
        }

        nextScene = scenes[name];

        // 전환 효과 설정
        transition.type = transType;
        transition.duration = duration;
        transition.progress = 0;
        transition.inProgress = true;
        transition.fadingOut = true;

        std::cout << "Starting transition to " << name << " ("
                  << transitionToString(transType) << ", " << duration << "s)" << std::endl;
    }

    // 즉시 전환 (효과 없이)
    void changeSceneImmediate(const std::string& name) {
        if (scenes.find(name) == scenes.end()) return;

        if (currentScene) {
            currentScene->exit();
            currentScene->unload();
        }

        currentScene = scenes[name];
        if (!currentScene->isLoaded()) {
            currentScene->load();
        }
        currentScene->enter();
    }

    // 비동기 로딩
    void loadSceneAsync(const std::string& name, std::function<void()> callback) {
        if (scenes.find(name) == scenes.end()) return;

        loading = true;
        onLoadComplete = callback;

        std::cout << "Starting async load for: " << name << std::endl;
        // 실제 구현에서는 별도 스레드에서 로딩
        scenes[name]->load();

        loading = false;
        if (onLoadComplete) {
            onLoadComplete();
        }
    }

    // 업데이트
    void update(float deltaTime) {
        // 전환 효과 업데이트
        if (transition.inProgress) {
            transition.progress += deltaTime / transition.duration;

            if (transition.fadingOut) {
                // 페이드 아웃 중
                std::cout << "Transition out: " << (transition.progress * 100) << "%" << std::endl;

                if (transition.progress >= 1.0f) {
                    // 페이드 아웃 완료, 씬 전환
                    if (currentScene) {
                        currentScene->exit();
                        currentScene->unload();
                    }

                    currentScene = nextScene;
                    if (!currentScene->isLoaded()) {
                        currentScene->load();
                    }
                    currentScene->enter();

                    // 페이드 인 시작
                    transition.fadingOut = false;
                    transition.progress = 0;
                }
            } else {
                // 페이드 인 중
                std::cout << "Transition in: " << (transition.progress * 100) << "%" << std::endl;

                if (transition.progress >= 1.0f) {
                    // 전환 완료
                    transition.inProgress = false;
                    nextScene = nullptr;
                    std::cout << "Transition complete!" << std::endl;
                }
            }
        }

        // 현재 씬 업데이트
        if (currentScene && !transition.inProgress) {
            currentScene->update(deltaTime);
        }
    }

    void render() {
        if (currentScene) {
            currentScene->render();
        }

        // 전환 효과 렌더링
        if (transition.inProgress) {
            renderTransition();
        }
    }

    Scene* getCurrentScene() { return currentScene.get(); }
    bool isTransitioning() const { return transition.inProgress; }

private:
    void renderTransition() {
        float alpha = transition.fadingOut ? transition.progress : (1.0f - transition.progress);
        std::cout << "  [Transition Overlay: " << (alpha * 100) << "% black]" << std::endl;
    }
};

// 구체적인 씬들
class TitleScene : public Scene {
public:
    TitleScene() : Scene("Title") {}

    void load() override {
        std::cout << "[Title] Loading title assets..." << std::endl;
        loaded = true;
    }

    void render() override {
        std::cout << "  [Title Scene]" << std::endl;
        std::cout << "    GAME TITLE" << std::endl;
        std::cout << "    Press Start" << std::endl;
    }
};

class Stage1Scene : public Scene {
private:
    float playerX = 100;

public:
    Stage1Scene() : Scene("Stage1") {}

    void load() override {
        std::cout << "[Stage1] Loading level data..." << std::endl;
        std::cout << "[Stage1] Loading textures..." << std::endl;
        std::cout << "[Stage1] Loading enemies..." << std::endl;
        loaded = true;
    }

    void update(float deltaTime) override {
        playerX += 50 * deltaTime;
    }

    void render() override {
        std::cout << "  [Stage 1]" << std::endl;
        std::cout << "    Player at x=" << playerX << std::endl;
    }
};

class Stage2Scene : public Scene {
public:
    Stage2Scene() : Scene("Stage2") {}

    void load() override {
        std::cout << "[Stage2] Loading level data..." << std::endl;
        loaded = true;
    }

    void render() override {
        std::cout << "  [Stage 2]" << std::endl;
        std::cout << "    Boss area" << std::endl;
    }
};

int main() {
    std::cout << "=== 씬 전환 ===" << std::endl;

    SceneManager sm;

    // 씬 등록
    std::cout << "\n--- 씬 등록 ---" << std::endl;
    sm.registerScene("Title", std::make_shared<TitleScene>());
    sm.registerScene("Stage1", std::make_shared<Stage1Scene>());
    sm.registerScene("Stage2", std::make_shared<Stage2Scene>());

    // 즉시 전환
    std::cout << "\n--- 즉시 전환 ---" << std::endl;
    sm.changeSceneImmediate("Title");
    sm.render();

    // 페이드 전환
    std::cout << "\n--- 페이드 전환 (Title -> Stage1) ---" << std::endl;
    sm.changeScene("Stage1", TransitionType::Fade, 0.3f);

    // 전환 시뮬레이션
    float dt = 0.1f;
    while (sm.isTransitioning()) {
        sm.update(dt);
        sm.render();
    }

    // Stage1에서 게임 플레이
    std::cout << "\n--- 게임 플레이 ---" << std::endl;
    for (int i = 0; i < 3; i++) {
        sm.update(0.1f);
        sm.render();
    }

    // 슬라이드 전환
    std::cout << "\n--- 슬라이드 전환 (Stage1 -> Stage2) ---" << std::endl;
    sm.changeScene("Stage2", TransitionType::Slide, 0.4f);

    while (sm.isTransitioning()) {
        sm.update(0.15f);
        sm.render();
    }

    std::cout << "\n=== 씬 전환 타입 ===" << std::endl;
    std::cout << "- Fade: 검정으로 페이드 아웃/인" << std::endl;
    std::cout << "- Slide: 슬라이드 효과" << std::endl;
    std::cout << "- Wipe: 와이프 효과" << std::endl;
    std::cout << "- CrossFade: 두 씬 동시 블렌딩" << std::endl;

    std::cout << "\n=== 씬 관리 팁 ===" << std::endl;
    std::cout << "- 무거운 리소스는 비동기 로딩" << std::endl;
    std::cout << "- 로딩 화면 표시" << std::endl;
    std::cout << "- 씬 간 데이터 전달 (싱글톤 또는 매개변수)" << std::endl;
    std::cout << "- 메모리 관리 (사용 안 하는 씬 언로드)" << std::endl;

    return 0;
}
