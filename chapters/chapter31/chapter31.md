# Chapter 31. 프로젝트 1: 횡스크롤 액션 (산나비 스타일)

> 플레이어 이동, 점프, 공격, 적, 스테이지

---

## 학습 목표
- 완성된 게임 프로젝트 구조 설계
- 지금까지 배운 내용 통합
- 횡스크롤 액션 게임 완성

---

## 31-1. 프로젝트 구조 설계

```
SideScrollerGame/
├── CMakeLists.txt
├── assets/
│   ├── images/
│   │   ├── player.png
│   │   ├── enemy.png
│   │   ├── tileset.png
│   │   └── items.png
│   ├── sounds/
│   │   ├── jump.wav
│   │   ├── attack.wav
│   │   └── hit.wav
│   ├── music/
│   │   └── stage1.mp3
│   └── maps/
│       └── stage1.csv
├── src/
│   ├── main.cpp
│   ├── Game.h / Game.cpp
│   ├── Player.h / Player.cpp
│   ├── Enemy.h / Enemy.cpp
│   ├── Tilemap.h / Tilemap.cpp
│   ├── Camera.h / Camera.cpp
│   ├── Animation.h / Animation.cpp
│   └── Utils.h / Utils.cpp
└── build/
```

---

## 31-2. 플레이어 이동/점프/공격

### Game 클래스
```cpp
class Game {
    SDL_Window* window;
    SDL_Renderer* renderer;
    bool running;

    Player player;
    std::vector<Enemy> enemies;
    Tilemap tilemap;
    Camera camera;
    AudioManager audio;

public:
    bool init();
    void run();
    void cleanup();

private:
    void handleEvents();
    void update(float dt);
    void render();
};
```

### Player 통합
```cpp
void Player::update(float dt, Tilemap& tilemap) {
    // 입력 처리
    handleInput();

    // 물리 (중력, 이동)
    applyGravity(dt);

    // 타일맵 충돌
    resolveMapCollision(tilemap);

    // 애니메이션 업데이트
    updateAnimation(dt);

    // 공격 처리
    updateAttack(dt);
}
```

---

## 31-3. 적 구현

### EnemyManager
```cpp
class EnemyManager {
    std::vector<std::unique_ptr<Enemy>> enemies;

public:
    void spawn(float x, float y, EnemyType type);
    void update(float dt, Player& player, Tilemap& tilemap);
    void render(SDL_Renderer* renderer, Camera& camera);

    void checkPlayerCollision(Player& player);
    void checkPlayerAttack(Player& player);
};

void EnemyManager::update(float dt, Player& player, Tilemap& tilemap) {
    for (auto& enemy : enemies) {
        enemy->update(dt, player, tilemap);
    }

    // 죽은 적 제거
    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(),
            [](const auto& e) { return e->isDead(); }),
        enemies.end()
    );
}
```

---

## 31-4. 스테이지 구현

### Stage 클래스
```cpp
class Stage {
    Tilemap tilemap;
    EnemyManager enemies;
    ItemManager items;
    std::string nextStageName;

public:
    void load(const std::string& mapFile) {
        tilemap.load(mapFile);

        // 맵에서 적/아이템 위치 읽기
        for (auto& spawn : tilemap.getSpawnPoints()) {
            if (spawn.type == "enemy") {
                enemies.spawn(spawn.x, spawn.y, EnemyType::Goblin);
            } else if (spawn.type == "item") {
                items.spawn(spawn.x, spawn.y, ItemType::Coin);
            }
        }
    }

    void update(float dt, Player& player) {
        enemies.update(dt, player, tilemap);
        items.update(dt, player);

        // 골 도달 체크
        if (player.reachedGoal(tilemap.getGoalRect())) {
            // 다음 스테이지로
        }
    }
};
```

---

## 31-5. 완성 및 테스트

### main.cpp
```cpp
int main(int argc, char* argv[]) {
    Game game;

    if (!game.init()) {
        std::cerr << "게임 초기화 실패" << std::endl;
        return -1;
    }

    game.run();
    game.cleanup();

    return 0;
}
```

### Game::run()
```cpp
void Game::run() {
    Uint32 lastTime = SDL_GetTicks();

    while (running) {
        Uint32 currentTime = SDL_GetTicks();
        float deltaTime = (currentTime - lastTime) / 1000.0f;
        lastTime = currentTime;

        // 프레임 제한
        deltaTime = std::min(deltaTime, 0.05f);

        handleEvents();
        update(deltaTime);
        render();

        SDL_Delay(1);  // CPU 사용량 줄이기
    }
}
```

### 테스트 체크리스트
- [ ] 플레이어 이동 (좌/우)
- [ ] 점프 (싱글/더블)
- [ ] 공격 및 적 피해
- [ ] 적 AI (추적, 공격)
- [ ] 타일맵 충돌
- [ ] 카메라 따라가기
- [ ] 아이템 획득
- [ ] 사운드 재생
- [ ] 게임 오버 / 클리어

---

## 실무 포인트
> 작은 단위로 테스트하며 개발.
> 하드코딩 피하고 설정 파일 사용.
> 버전 관리(Git) 필수.

---

## 예제 파일
- `examples/main.cpp` - 메인 진입점
- `examples/Game.cpp` - 게임 클래스
- `examples/Player.cpp` - 플레이어
- `examples/Enemy.cpp` - 적
- `examples/Stage.cpp` - 스테이지

---

## 다음 단계
→ Chapter 32: 프로젝트 2: 홍화 (2D RPG/횡스크롤)
