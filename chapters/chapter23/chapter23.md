# Chapter 23. 충돌 처리

> AABB, 원형 충돌 검사

---

## 학습 목표
- AABB 충돌 검사 구현
- 원형 충돌 검사 구현
- 충돌 응답 처리

---

## 23-1. AABB 충돌

### AABB란?
Axis-Aligned Bounding Box - 축에 정렬된 경계 상자

```
    ┌─────────┐
    │         │
    │   A     │
    │         │
    └─────────┘
         ∩
    ┌─────────┐
    │         │
    │   B     │
    │         │
    └─────────┘
```

### 구현
```cpp
struct AABB {
    float x, y;        // 좌상단 좌표
    float width, height;

    float left() const { return x; }
    float right() const { return x + width; }
    float top() const { return y; }
    float bottom() const { return y + height; }

    float centerX() const { return x + width / 2; }
    float centerY() const { return y + height / 2; }
};

bool checkCollision(const AABB& a, const AABB& b) {
    return a.left() < b.right() &&
           a.right() > b.left() &&
           a.top() < b.bottom() &&
           a.bottom() > b.top();
}
```

### SDL_Rect 사용
```cpp
bool checkCollision(const SDL_Rect& a, const SDL_Rect& b) {
    return SDL_HasIntersection(&a, &b);
}

// 겹치는 영역 구하기
SDL_Rect result;
if (SDL_IntersectRect(&a, &b, &result)) {
    // result에 교차 영역
}
```

### 게임에서 활용
```cpp
void checkPlayerEnemyCollision() {
    AABB playerBox = player.getBoundingBox();

    for (auto& enemy : enemies) {
        AABB enemyBox = enemy.getBoundingBox();

        if (checkCollision(playerBox, enemyBox)) {
            player.takeDamage(enemy.damage);
            enemy.onHitPlayer();
        }
    }
}
```

---

## 23-2. 원형 충돌

### 구현
```cpp
struct Circle {
    float x, y;      // 중심
    float radius;
};

bool checkCollision(const Circle& a, const Circle& b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float distance = std::sqrt(dx * dx + dy * dy);

    return distance < (a.radius + b.radius);
}

// 제곱근 피하기 (최적화)
bool checkCollisionFast(const Circle& a, const Circle& b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float distanceSquared = dx * dx + dy * dy;
    float radiusSum = a.radius + b.radius;

    return distanceSquared < (radiusSum * radiusSum);
}
```

### AABB와 원 충돌
```cpp
bool checkCollision(const Circle& circle, const AABB& rect) {
    // 원의 중심에서 가장 가까운 사각형 위의 점 찾기
    float closestX = std::max(rect.left(),
                     std::min(circle.x, rect.right()));
    float closestY = std::max(rect.top(),
                     std::min(circle.y, rect.bottom()));

    // 거리 계산
    float dx = circle.x - closestX;
    float dy = circle.y - closestY;

    return (dx * dx + dy * dy) < (circle.radius * circle.radius);
}
```

### 충돌 응답 (밀어내기)
```cpp
void resolveCollision(Entity& a, Entity& b) {
    AABB boxA = a.getBoundingBox();
    AABB boxB = b.getBoundingBox();

    if (!checkCollision(boxA, boxB)) return;

    // 겹침 계산
    float overlapX = std::min(boxA.right() - boxB.left(),
                              boxB.right() - boxA.left());
    float overlapY = std::min(boxA.bottom() - boxB.top(),
                              boxB.bottom() - boxA.top());

    // 작은 쪽으로 밀어내기
    if (overlapX < overlapY) {
        if (boxA.centerX() < boxB.centerX()) {
            a.x -= overlapX;
        } else {
            a.x += overlapX;
        }
    } else {
        if (boxA.centerY() < boxB.centerY()) {
            a.y -= overlapY;
        } else {
            a.y += overlapY;
        }
    }
}
```

### 레이어 기반 충돌
```cpp
enum class CollisionLayer {
    Player = 1 << 0,
    Enemy = 1 << 1,
    PlayerBullet = 1 << 2,
    EnemyBullet = 1 << 3,
    Wall = 1 << 4
};

// 충돌 매트릭스
bool shouldCollide(CollisionLayer a, CollisionLayer b) {
    // Player는 Enemy, EnemyBullet, Wall과 충돌
    // PlayerBullet은 Enemy, Wall과 충돌
    // ...
}
```

---

## 실무 포인트
> AABB는 단순하고 빠름 - 대부분의 경우 충분.
> 원형은 캐릭터, 탄막 등에 적합.
> 충돌 레이어로 불필요한 검사 줄이기.

---

## 예제 파일
- `examples/AABB.cpp` - AABB 충돌
- `examples/CircleCollision.cpp` - 원형 충돌

---

## 다음 단계
→ Chapter 24: 타일맵
