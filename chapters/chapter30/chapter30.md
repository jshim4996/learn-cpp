# Chapter 30. 물리 (기초)

> 중력, 점프, 플랫폼 충돌

---

## 학습 목표
- 중력 구현
- 점프 메커닉
- 플랫폼 충돌 처리

---

## 30-1. 중력

### 기본 중력 구현
```cpp
const float GRAVITY = 980.0f;  // 픽셀/초²

class PhysicsBody {
public:
    float x, y;
    float velocityX, velocityY;
    float width, height;
    bool affectedByGravity;

    void applyGravity(float dt) {
        if (affectedByGravity) {
            velocityY += GRAVITY * dt;
        }
    }

    void update(float dt) {
        applyGravity(dt);
        x += velocityX * dt;
        y += velocityY * dt;
    }
};
```

### 최대 낙하 속도 제한
```cpp
const float MAX_FALL_SPEED = 500.0f;

void applyGravity(float dt) {
    if (affectedByGravity) {
        velocityY += GRAVITY * dt;

        // 터미널 속도 제한
        if (velocityY > MAX_FALL_SPEED) {
            velocityY = MAX_FALL_SPEED;
        }
    }
}
```

---

## 30-2. 점프

### 기본 점프
```cpp
const float JUMP_FORCE = 400.0f;

class Player {
    bool onGround;

public:
    void jump() {
        if (onGround) {
            velocityY = -JUMP_FORCE;  // 위로 (Y축 반전)
            onGround = false;
        }
    }
};
```

### 가변 점프 (Variable Jump)
버튼을 오래 누를수록 높이 점프

```cpp
class Player {
    bool isJumping;
    float jumpTime;
    const float MAX_JUMP_TIME = 0.3f;
    const float JUMP_FORCE = 400.0f;

public:
    void startJump() {
        if (onGround) {
            isJumping = true;
            jumpTime = 0;
            velocityY = -JUMP_FORCE;
            onGround = false;
        }
    }

    void updateJump(float dt, bool jumpButtonHeld) {
        if (isJumping && jumpButtonHeld && jumpTime < MAX_JUMP_TIME) {
            jumpTime += dt;
            velocityY = -JUMP_FORCE;  // 계속 위로 힘 유지
        } else {
            isJumping = false;
        }
    }

    void endJump() {
        isJumping = false;
    }
};
```

### 더블 점프
```cpp
class Player {
    int maxJumps = 2;
    int jumpCount = 0;

public:
    void jump() {
        if (jumpCount < maxJumps) {
            velocityY = -JUMP_FORCE;
            jumpCount++;
        }
    }

    void land() {
        onGround = true;
        jumpCount = 0;  // 착지 시 리셋
    }
};
```

### 코요테 타임 (Coyote Time)
절벽에서 떨어진 직후에도 점프 가능

```cpp
class Player {
    float coyoteTime = 0;
    const float COYOTE_DURATION = 0.1f;

public:
    void update(float dt) {
        if (onGround) {
            coyoteTime = COYOTE_DURATION;
        } else {
            coyoteTime -= dt;
        }
    }

    void jump() {
        if (onGround || coyoteTime > 0) {
            velocityY = -JUMP_FORCE;
            onGround = false;
            coyoteTime = 0;
        }
    }
};
```

---

## 30-3. 플랫폼 충돌

### 기본 플랫폼 충돌
```cpp
void resolveCollisionWithPlatform(Player& player, Platform& platform) {
    AABB playerBox = player.getBoundingBox();
    AABB platBox = platform.getBoundingBox();

    if (!checkCollision(playerBox, platBox)) return;

    // 겹침 계산
    float overlapTop = playerBox.bottom() - platBox.top();
    float overlapBottom = platBox.bottom() - playerBox.top();
    float overlapLeft = playerBox.right() - platBox.left();
    float overlapRight = platBox.right() - playerBox.left();

    // 가장 작은 겹침 방향으로 밀어내기
    float minOverlap = std::min({overlapTop, overlapBottom, overlapLeft, overlapRight});

    if (minOverlap == overlapTop && player.velocityY > 0) {
        // 위에서 착지
        player.y = platBox.top() - player.height;
        player.velocityY = 0;
        player.onGround = true;
    } else if (minOverlap == overlapBottom && player.velocityY < 0) {
        // 아래에서 머리 부딪힘
        player.y = platBox.bottom();
        player.velocityY = 0;
    } else if (minOverlap == overlapLeft) {
        // 왼쪽에서 충돌
        player.x = platBox.left() - player.width;
        player.velocityX = 0;
    } else if (minOverlap == overlapRight) {
        // 오른쪽에서 충돌
        player.x = platBox.right();
        player.velocityX = 0;
    }
}
```

### 일방향 플랫폼 (One-Way Platform)
위에서만 착지 가능

```cpp
void resolveOneWayPlatform(Player& player, Platform& platform) {
    AABB playerBox = player.getBoundingBox();
    AABB platBox = platform.getBoundingBox();

    // 아래로 떨어지는 중일 때만 충돌
    if (player.velocityY > 0 &&
        playerBox.bottom() >= platBox.top() &&
        playerBox.bottom() <= platBox.top() + player.velocityY * 0.02f &&  // 이전 프레임 위치
        playerBox.right() > platBox.left() &&
        playerBox.left() < platBox.right()) {

        player.y = platBox.top() - player.height;
        player.velocityY = 0;
        player.onGround = true;
    }
}
```

### 타일맵 충돌
```cpp
void Player::updatePhysics(float dt, Tilemap& tilemap) {
    // 중력
    velocityY += GRAVITY * dt;

    // X축 이동 및 충돌
    float newX = x + velocityX * dt;
    if (!collidesWithMap(newX, y, tilemap)) {
        x = newX;
    } else {
        velocityX = 0;
    }

    // Y축 이동 및 충돌
    float newY = y + velocityY * dt;
    if (!collidesWithMap(x, newY, tilemap)) {
        y = newY;
        onGround = false;
    } else {
        if (velocityY > 0) {
            // 착지
            y = std::floor(newY / TILE_SIZE) * TILE_SIZE;
            onGround = true;
        }
        velocityY = 0;
    }
}
```

---

## 실무 포인트
> 가변 점프와 코요테 타임은 조작감에 큰 영향.
> 일방향 플랫폼은 플랫포머 게임에 필수.
> 물리 업데이트는 고정 타임스텝 권장.

---

## 예제 파일
- `examples/Gravity.cpp` - 중력
- `examples/Jump.cpp` - 점프
- `examples/PlatformCollision.cpp` - 플랫폼 충돌

---

## 다음 단계
→ Chapter 31: 프로젝트 1: 횡스크롤 액션
