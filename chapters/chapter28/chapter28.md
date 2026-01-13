# Chapter 28. 구조

> 게임 상태 관리, 씬 전환, ECS 기초

---

## 학습 목표
- 게임 상태 관리 패턴
- 씬(Scene) 시스템 구현
- 엔티티-컴포넌트 시스템(ECS) 기초

---

## 28-1. 게임 상태 관리 (메뉴, 플레이, 일시정지)

### 상태 열거형
```cpp
enum class GameState {
    Menu,
    Playing,
    Paused,
    GameOver
};

class Game {
    GameState currentState = GameState::Menu;

public:
    void update(float dt) {
        switch (currentState) {
            case GameState::Menu:
                updateMenu(dt);
                break;
            case GameState::Playing:
                updateGame(dt);
                break;
            case GameState::Paused:
                // 업데이트 안 함
                break;
            case GameState::GameOver:
                updateGameOver(dt);
                break;
        }
    }

    void handleInput(SDL_Event& event) {
        if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
            if (currentState == GameState::Playing) {
                currentState = GameState::Paused;
            } else if (currentState == GameState::Paused) {
                currentState = GameState::Playing;
            }
        }
    }
};
```

### 상태 패턴
```cpp
class IGameState {
public:
    virtual ~IGameState() = default;
    virtual void enter() = 0;
    virtual void exit() = 0;
    virtual void handleEvent(SDL_Event& event) = 0;
    virtual void update(float dt) = 0;
    virtual void render(SDL_Renderer* renderer) = 0;
};

class PlayingState : public IGameState {
    // 구현
};

class PausedState : public IGameState {
    // 구현
};
```

---

## 28-2. 씬 전환

### SceneManager
```cpp
class Scene {
public:
    virtual ~Scene() = default;
    virtual void init() = 0;
    virtual void cleanup() = 0;
    virtual void handleEvent(SDL_Event& event) = 0;
    virtual void update(float dt) = 0;
    virtual void render(SDL_Renderer* renderer) = 0;
};

class SceneManager {
    std::unordered_map<std::string, std::unique_ptr<Scene>> scenes;
    Scene* currentScene = nullptr;
    std::string nextSceneName;
    bool sceneChangeRequested = false;

public:
    void addScene(const std::string& name, std::unique_ptr<Scene> scene) {
        scenes[name] = std::move(scene);
    }

    void changeScene(const std::string& name) {
        nextSceneName = name;
        sceneChangeRequested = true;
    }

    void update(float dt) {
        if (sceneChangeRequested) {
            if (currentScene) currentScene->cleanup();
            currentScene = scenes[nextSceneName].get();
            currentScene->init();
            sceneChangeRequested = false;
        }

        if (currentScene) {
            currentScene->update(dt);
        }
    }

    void handleEvent(SDL_Event& event) {
        if (currentScene) currentScene->handleEvent(event);
    }

    void render(SDL_Renderer* renderer) {
        if (currentScene) currentScene->render(renderer);
    }
};
```

### 사용 예시
```cpp
// 씬 정의
class TitleScene : public Scene {
    SceneManager* sceneManager;
public:
    void handleEvent(SDL_Event& event) override {
        if (event.type == SDL_KEYDOWN) {
            sceneManager->changeScene("game");
        }
    }
};

class GameScene : public Scene {
    // 게임 로직
};

// 초기화
sceneManager.addScene("title", std::make_unique<TitleScene>());
sceneManager.addScene("game", std::make_unique<GameScene>());
sceneManager.changeScene("title");
```

---

## 28-3. 엔티티-컴포넌트 구조 (ECS 기초)

### 기본 개념
```
Entity (ID만 가진 컨테이너)
  └── Components (데이터)
        ├── Position { x, y }
        ├── Velocity { vx, vy }
        ├── Sprite { texture }
        └── Health { hp, maxHp }

Systems (로직)
  ├── MovementSystem - Position + Velocity 처리
  ├── RenderSystem - Position + Sprite 처리
  └── HealthSystem - Health 처리
```

### 간단한 구현
```cpp
// 컴포넌트
struct Position { float x, y; };
struct Velocity { float vx, vy; };
struct Sprite { SDL_Texture* texture; };
struct Health { int hp, maxHp; };

// 엔티티
using Entity = uint32_t;

// 컴포넌트 저장소
class ComponentManager {
    std::unordered_map<Entity, Position> positions;
    std::unordered_map<Entity, Velocity> velocities;
    std::unordered_map<Entity, Sprite> sprites;

public:
    void addPosition(Entity e, Position p) { positions[e] = p; }
    void addVelocity(Entity e, Velocity v) { velocities[e] = v; }

    Position* getPosition(Entity e) {
        return positions.count(e) ? &positions[e] : nullptr;
    }
    Velocity* getVelocity(Entity e) {
        return velocities.count(e) ? &velocities[e] : nullptr;
    }
};

// 시스템
class MovementSystem {
public:
    void update(ComponentManager& cm, const std::vector<Entity>& entities, float dt) {
        for (Entity e : entities) {
            auto* pos = cm.getPosition(e);
            auto* vel = cm.getVelocity(e);

            if (pos && vel) {
                pos->x += vel->vx * dt;
                pos->y += vel->vy * dt;
            }
        }
    }
};
```

### 사용 예시
```cpp
// 엔티티 생성
Entity player = 0;
cm.addPosition(player, {100, 100});
cm.addVelocity(player, {0, 0});
cm.addSprite(player, {playerTexture});

Entity enemy = 1;
cm.addPosition(enemy, {300, 200});
cm.addVelocity(enemy, {-50, 0});

// 업데이트
movementSystem.update(cm, entities, dt);
renderSystem.render(cm, entities, renderer);
```

---

## 실무 포인트
> ECS는 대규모 게임에 적합, 소규모는 상속 방식도 OK.
> 씬 시스템으로 메뉴/게임/결과 화면 분리.
> 실제 ECS 라이브러리: EnTT, flecs 등.

---

## 예제 파일
- `examples/GameState.cpp` - 게임 상태 관리
- `examples/SceneManager.cpp` - 씬 전환
- `examples/ECSBasic.cpp` - ECS 기초

---

## 다음 단계
→ Chapter 29: 게임 오브젝트
