# Chapter 29. 게임 오브젝트

> 플레이어, 적, 아이템 클래스

---

## 학습 목표
- 플레이어 클래스 구현
- 적 클래스 구현
- 아이템 클래스 구현

---

## 29-1. 플레이어 클래스

```cpp
class Player {
    // 위치 및 크기
    float x, y;
    int width, height;

    // 물리
    float velocityX, velocityY;
    float speed;
    float jumpForce;
    bool onGround;

    // 상태
    int hp, maxHp;
    bool isAttacking;
    float attackCooldown;
    int direction;  // 1: 오른쪽, -1: 왼쪽

    // 그래픽
    SDL_Texture* spriteSheet;
    Animator animator;

public:
    void init(SDL_Texture* texture) {
        x = 100; y = 100;
        width = 32; height = 48;
        velocityX = velocityY = 0;
        speed = 200.0f;
        jumpForce = 400.0f;
        onGround = false;

        hp = maxHp = 100;
        isAttacking = false;
        attackCooldown = 0;
        direction = 1;

        spriteSheet = texture;
        animator.addAnimation("idle", Animation(texture, 32, 48, 0, 3, 0.1f));
        animator.addAnimation("run", Animation(texture, 32, 48, 4, 9, 0.08f));
        animator.addAnimation("jump", Animation(texture, 32, 48, 10, 11, 0.15f, false));
        animator.addAnimation("attack", Animation(texture, 32, 48, 12, 15, 0.05f, false));
    }

    void handleInput(const Uint8* keyState) {
        velocityX = 0;

        if (keyState[SDL_SCANCODE_LEFT]) {
            velocityX = -speed;
            direction = -1;
        }
        if (keyState[SDL_SCANCODE_RIGHT]) {
            velocityX = speed;
            direction = 1;
        }
    }

    void jump() {
        if (onGround) {
            velocityY = -jumpForce;
            onGround = false;
        }
    }

    void attack() {
        if (!isAttacking && attackCooldown <= 0) {
            isAttacking = true;
            attackCooldown = 0.5f;
        }
    }

    void update(float dt) {
        // 쿨다운
        if (attackCooldown > 0) attackCooldown -= dt;

        // 공격 종료 체크
        if (isAttacking && animator.isFinished()) {
            isAttacking = false;
        }

        // 애니메이션 선택
        if (isAttacking) {
            animator.play("attack");
        } else if (!onGround) {
            animator.play("jump");
        } else if (velocityX != 0) {
            animator.play("run");
        } else {
            animator.play("idle");
        }

        animator.update(dt);
    }

    void render(SDL_Renderer* renderer, Camera& camera) {
        SDL_Rect src = animator.getCurrentFrameRect(4);
        SDL_Rect dst = {
            (int)(x - camera.x), (int)(y - camera.y),
            width * 2, height * 2
        };

        SDL_RendererFlip flip = (direction == -1) ?
            SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;

        SDL_RenderCopyEx(renderer, spriteSheet, &src, &dst, 0, nullptr, flip);
    }

    void takeDamage(int damage) {
        hp -= damage;
        if (hp < 0) hp = 0;
    }

    bool isDead() const { return hp <= 0; }
    AABB getBoundingBox() const { return {x, y, (float)width, (float)height}; }
};
```

---

## 29-2. 적 클래스

```cpp
class Enemy {
    float x, y;
    int width, height;
    float velocityX, velocityY;

    int hp;
    int damage;
    float detectionRange;
    float attackRange;

    enum class State { Idle, Patrol, Chase, Attack };
    State state;

    SDL_Texture* spriteSheet;
    Animator animator;

public:
    void init(SDL_Texture* texture, float startX, float startY) {
        x = startX; y = startY;
        width = 32; height = 32;
        hp = 30;
        damage = 10;
        detectionRange = 200.0f;
        attackRange = 40.0f;
        state = State::Patrol;

        // 애니메이션 설정
    }

    void update(float dt, Player& player) {
        float distToPlayer = std::sqrt(
            std::pow(player.x - x, 2) + std::pow(player.y - y, 2)
        );

        // AI 상태 전환
        if (distToPlayer < attackRange) {
            state = State::Attack;
        } else if (distToPlayer < detectionRange) {
            state = State::Chase;
        } else {
            state = State::Patrol;
        }

        // 상태별 행동
        switch (state) {
            case State::Patrol:
                // 좌우 왕복
                break;
            case State::Chase:
                // 플레이어 추적
                if (player.x < x) velocityX = -100;
                else velocityX = 100;
                break;
            case State::Attack:
                // 공격
                velocityX = 0;
                break;
        }

        x += velocityX * dt;
        animator.update(dt);
    }

    void takeDamage(int dmg) {
        hp -= dmg;
    }

    bool isDead() const { return hp <= 0; }
    int getDamage() const { return damage; }
    AABB getBoundingBox() const { return {x, y, (float)width, (float)height}; }
};
```

---

## 29-3. 아이템 클래스

```cpp
enum class ItemType {
    HealthPotion,
    Coin,
    PowerUp
};

class Item {
    float x, y;
    int width, height;
    ItemType type;
    bool collected;

    SDL_Texture* texture;
    float bobOffset;  // 위아래 움직임

public:
    void init(ItemType t, float startX, float startY, SDL_Texture* tex) {
        type = t;
        x = startX; y = startY;
        width = 16; height = 16;
        texture = tex;
        collected = false;
        bobOffset = 0;
    }

    void update(float dt) {
        // 위아래 부유 효과
        bobOffset += dt * 3;
    }

    void render(SDL_Renderer* renderer, Camera& camera) {
        if (collected) return;

        float drawY = y + std::sin(bobOffset) * 4;
        SDL_Rect dst = {
            (int)(x - camera.x), (int)(drawY - camera.y),
            width, height
        };
        SDL_RenderCopy(renderer, texture, nullptr, &dst);
    }

    void onCollect(Player& player) {
        if (collected) return;

        switch (type) {
            case ItemType::HealthPotion:
                player.heal(30);
                break;
            case ItemType::Coin:
                player.addScore(100);
                break;
            case ItemType::PowerUp:
                player.powerUp();
                break;
        }

        collected = true;
    }

    bool isCollected() const { return collected; }
    AABB getBoundingBox() const { return {x, y, (float)width, (float)height}; }
};
```

### 아이템 매니저
```cpp
class ItemManager {
    std::vector<std::unique_ptr<Item>> items;

public:
    void spawn(ItemType type, float x, float y, SDL_Texture* tex) {
        auto item = std::make_unique<Item>();
        item->init(type, x, y, tex);
        items.push_back(std::move(item));
    }

    void update(float dt, Player& player) {
        for (auto& item : items) {
            item->update(dt);

            // 충돌 체크
            if (checkCollision(player.getBoundingBox(), item->getBoundingBox())) {
                item->onCollect(player);
            }
        }

        // 수집된 아이템 제거
        items.erase(
            std::remove_if(items.begin(), items.end(),
                [](const auto& item) { return item->isCollected(); }),
            items.end()
        );
    }

    void render(SDL_Renderer* renderer, Camera& camera) {
        for (auto& item : items) {
            item->render(renderer, camera);
        }
    }
};
```

---

## 실무 포인트
> 게임 오브젝트 기본 클래스를 만들고 상속 활용.
> 적 AI는 상태 머신으로 관리.
> 아이템은 타입별로 효과 다르게.

---

## 예제 파일
- `examples/Player.cpp` - 플레이어 클래스
- `examples/Enemy.cpp` - 적 클래스
- `examples/Item.cpp` - 아이템 클래스

---

## 다음 단계
→ Chapter 30: 물리 (기초)
