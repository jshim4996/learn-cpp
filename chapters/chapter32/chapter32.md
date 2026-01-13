# Chapter 32. 프로젝트 2: 홍화 (2D RPG/횡스크롤)

> 맵 탐험, NPC, 대화, 전투, 인벤토리

---

## 학습 목표
- RPG 시스템 설계
- NPC 및 대화 시스템
- 전투 시스템
- 인벤토리 시스템

---

## 32-1. 프로젝트 구조 설계

```
HongHwaRPG/
├── CMakeLists.txt
├── assets/
│   ├── images/
│   ├── sounds/
│   ├── music/
│   ├── maps/
│   └── data/
│       ├── dialogues.json
│       ├── items.json
│       └── enemies.json
├── src/
│   ├── main.cpp
│   ├── Game.h / Game.cpp
│   ├── Player.h / Player.cpp
│   ├── NPC.h / NPC.cpp
│   ├── DialogueSystem.h / DialogueSystem.cpp
│   ├── CombatSystem.h / CombatSystem.cpp
│   ├── Inventory.h / Inventory.cpp
│   └── ...
└── build/
```

---

## 32-2. 맵 탐험

### 월드 맵 구조
```cpp
class World {
    std::unordered_map<std::string, std::unique_ptr<Map>> maps;
    Map* currentMap;

public:
    void loadMap(const std::string& name) {
        if (maps.find(name) == maps.end()) {
            maps[name] = std::make_unique<Map>();
            maps[name]->load("maps/" + name + ".tmx");
        }
        currentMap = maps[name].get();
    }

    void update(float dt, Player& player) {
        currentMap->update(dt);

        // 맵 전환 트리거 체크
        auto* portal = currentMap->checkPortal(player.getPosition());
        if (portal) {
            loadMap(portal->targetMap);
            player.setPosition(portal->targetPosition);
        }
    }
};
```

---

## 32-3. NPC와 대화

### NPC 클래스
```cpp
class NPC {
    float x, y;
    std::string name;
    std::string dialogueId;
    SDL_Texture* sprite;
    bool interactable;

public:
    void interact(DialogueSystem& dialogue, Player& player) {
        if (interactable) {
            dialogue.startDialogue(dialogueId);
        }
    }
};
```

### 대화 시스템
```cpp
struct DialogueLine {
    std::string speaker;
    std::string text;
    std::vector<std::string> choices;  // 선택지 (선택형일 때)
};

class DialogueSystem {
    std::vector<DialogueLine> currentDialogue;
    int currentIndex;
    bool active;

    // UI
    SDL_Rect dialogueBox;
    TextRenderer* textRenderer;

public:
    void startDialogue(const std::string& dialogueId) {
        currentDialogue = loadDialogue(dialogueId);
        currentIndex = 0;
        active = true;
    }

    void advance() {
        currentIndex++;
        if (currentIndex >= currentDialogue.size()) {
            active = false;
        }
    }

    void render(SDL_Renderer* renderer) {
        if (!active) return;

        // 대화창 배경
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200);
        SDL_RenderFillRect(renderer, &dialogueBox);

        // 텍스트
        auto& line = currentDialogue[currentIndex];
        textRenderer->render(line.speaker + ":", 20, 420, {255, 255, 0, 255});
        textRenderer->render(line.text, 20, 450, {255, 255, 255, 255});

        // 선택지
        for (int i = 0; i < line.choices.size(); i++) {
            textRenderer->render(line.choices[i], 40, 500 + i * 30, {200, 200, 200, 255});
        }
    }
};
```

---

## 32-4. 전투 시스템

### 턴제 전투
```cpp
enum class CombatState {
    PlayerTurn,
    EnemyTurn,
    Victory,
    Defeat
};

class CombatSystem {
    CombatState state;
    Player* player;
    std::vector<Enemy*> enemies;
    int selectedAction;
    int selectedTarget;

public:
    void startCombat(Player* p, std::vector<Enemy*> e) {
        player = p;
        enemies = e;
        state = CombatState::PlayerTurn;
    }

    void playerAction(int action) {
        switch (action) {
            case 0:  // 공격
                enemies[selectedTarget]->takeDamage(player->getAttack());
                break;
            case 1:  // 스킬
                // 스킬 처리
                break;
            case 2:  // 아이템
                // 인벤토리 열기
                break;
            case 3:  // 도망
                // 도망 시도
                break;
        }

        checkBattleEnd();
        if (state == CombatState::PlayerTurn) {
            state = CombatState::EnemyTurn;
        }
    }

    void enemyTurn() {
        for (auto* enemy : enemies) {
            if (!enemy->isDead()) {
                player->takeDamage(enemy->getAttack());
            }
        }
        checkBattleEnd();
        state = CombatState::PlayerTurn;
    }

    void checkBattleEnd() {
        bool allDead = true;
        for (auto* enemy : enemies) {
            if (!enemy->isDead()) allDead = false;
        }
        if (allDead) state = CombatState::Victory;
        if (player->isDead()) state = CombatState::Defeat;
    }
};
```

---

## 32-5. 인벤토리

### Item 구조체
```cpp
struct Item {
    int id;
    std::string name;
    std::string description;
    ItemType type;  // Consumable, Equipment, KeyItem
    int value;      // 효과 수치
    int price;
    SDL_Texture* icon;
};
```

### Inventory 클래스
```cpp
class Inventory {
    std::vector<std::pair<Item*, int>> items;  // 아이템, 수량
    int maxSlots;
    int gold;

public:
    bool addItem(Item* item, int count = 1) {
        // 이미 있으면 수량 증가
        for (auto& [i, c] : items) {
            if (i->id == item->id) {
                c += count;
                return true;
            }
        }

        // 새 슬롯
        if (items.size() < maxSlots) {
            items.push_back({item, count});
            return true;
        }

        return false;  // 인벤토리 가득 참
    }

    bool useItem(int index, Player& player) {
        if (index >= items.size()) return false;

        auto& [item, count] = items[index];

        if (item->type == ItemType::Consumable) {
            // 효과 적용
            player.heal(item->value);
            count--;

            if (count <= 0) {
                items.erase(items.begin() + index);
            }
            return true;
        }

        return false;
    }

    void render(SDL_Renderer* renderer) {
        // 인벤토리 UI 그리기
        // 아이템 아이콘, 이름, 수량 표시
    }
};
```

---

## 32-6. 완성 및 테스트

### 게임 플로우
```
타이틀 화면
    ↓
마을 맵 (NPC, 상점)
    ↓
필드 맵 (적 조우 → 전투)
    ↓
던전 맵 (퍼즐, 보스)
    ↓
엔딩
```

### 테스트 체크리스트
- [ ] 맵 이동 및 전환
- [ ] NPC 대화
- [ ] 전투 (공격, 스킬, 아이템)
- [ ] 인벤토리 관리
- [ ] 상점 (구매/판매)
- [ ] 세이브/로드
- [ ] 퀘스트 시스템
- [ ] 보스 전투

---

## 실무 포인트
> RPG는 데이터 중심 - JSON/XML로 관리.
> 상태 저장/불러오기 구현 필수.
> 밸런스 테스트 중요.

---

## 예제 파일
- `examples/main.cpp` - 메인 진입점
- `examples/Game.cpp` - 게임 클래스
- `examples/Map.cpp` - 맵 시스템
- `examples/NPC.cpp` - NPC/대화
- `examples/Combat.cpp` - 전투 시스템
- `examples/Inventory.cpp` - 인벤토리

---

## 축하합니다!

C++ 2D 게임 개발 커리큘럼을 모두 완료했습니다.

이제 직접 게임을 만들어보세요!
