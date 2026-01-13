# Chapter 25. 카메라

> 카메라 개념, 따라가기, 스크롤

---

## 학습 목표
- 카메라 시스템 개념 이해
- 플레이어 따라가는 카메라
- 부드러운 스크롤 구현

---

## 25-1. 카메라 개념

### 카메라란?
게임 월드에서 화면에 보이는 영역

```
┌─────────────────────────────────┐
│          게임 월드              │
│                                 │
│    ┌─────────────┐              │
│    │   카메라    │              │
│    │  (화면)    │              │
│    │   ●플레이어 │              │
│    └─────────────┘              │
│                                 │
└─────────────────────────────────┘
```

### 기본 구조
```cpp
struct Camera {
    float x, y;           // 카메라 위치 (좌상단)
    int width, height;    // 뷰포트 크기

    // 월드 좌표 → 화면 좌표 변환
    float worldToScreenX(float worldX) const {
        return worldX - x;
    }

    float worldToScreenY(float worldY) const {
        return worldY - y;
    }

    // 화면 좌표 → 월드 좌표 변환
    float screenToWorldX(float screenX) const {
        return screenX + x;
    }

    float screenToWorldY(float screenY) const {
        return screenY + y;
    }
};
```

---

## 25-2. 카메라 따라가기

### 즉시 따라가기
```cpp
void Camera::follow(const Entity& target) {
    // 타겟을 화면 중앙에
    x = target.x + target.width / 2 - width / 2;
    y = target.y + target.height / 2 - height / 2;
}
```

### 부드럽게 따라가기 (Lerp)
```cpp
void Camera::smoothFollow(const Entity& target, float smoothness, float dt) {
    float targetX = target.x + target.width / 2 - width / 2;
    float targetY = target.y + target.height / 2 - height / 2;

    // 선형 보간
    x += (targetX - x) * smoothness * dt;
    y += (targetY - y) * smoothness * dt;
}

// 사용
camera.smoothFollow(player, 5.0f, deltaTime);
```

### 데드존 (Dead Zone)
플레이어가 일정 범위 안에 있으면 카메라 이동 안 함

```cpp
void Camera::followWithDeadzone(const Entity& target, float deadzoneW, float deadzoneH) {
    float targetCenterX = target.x + target.width / 2;
    float targetCenterY = target.y + target.height / 2;

    float cameraCenterX = x + width / 2;
    float cameraCenterY = y + height / 2;

    // 수평 데드존
    if (targetCenterX < cameraCenterX - deadzoneW / 2) {
        x = targetCenterX + deadzoneW / 2 - width / 2;
    } else if (targetCenterX > cameraCenterX + deadzoneW / 2) {
        x = targetCenterX - deadzoneW / 2 - width / 2;
    }

    // 수직 데드존
    if (targetCenterY < cameraCenterY - deadzoneH / 2) {
        y = targetCenterY + deadzoneH / 2 - height / 2;
    } else if (targetCenterY > cameraCenterY + deadzoneH / 2) {
        y = targetCenterY - deadzoneH / 2 - height / 2;
    }
}
```

---

## 25-3. 화면 스크롤

### 경계 제한
```cpp
void Camera::clampToWorld(int worldWidth, int worldHeight) {
    // 왼쪽/위 경계
    if (x < 0) x = 0;
    if (y < 0) y = 0;

    // 오른쪽/아래 경계
    if (x > worldWidth - width) x = worldWidth - width;
    if (y > worldHeight - height) y = worldHeight - height;
}
```

### 렌더링에 적용
```cpp
void render() {
    // 타일맵
    tilemap.render(renderer, camera.x, camera.y);

    // 엔티티들
    for (auto& entity : entities) {
        float screenX = camera.worldToScreenX(entity.x);
        float screenY = camera.worldToScreenY(entity.y);

        // 화면 밖이면 스킵 (최적화)
        if (screenX + entity.width < 0 || screenX > camera.width ||
            screenY + entity.height < 0 || screenY > camera.height) {
            continue;
        }

        entity.render(renderer, screenX, screenY);
    }
}
```

### 카메라 흔들림 (Screen Shake)
```cpp
class Camera {
    float shakeIntensity = 0;
    float shakeDuration = 0;

public:
    void shake(float intensity, float duration) {
        shakeIntensity = intensity;
        shakeDuration = duration;
    }

    void update(float dt) {
        if (shakeDuration > 0) {
            shakeDuration -= dt;
        }
    }

    float getShakeOffsetX() {
        if (shakeDuration > 0) {
            return ((rand() % 100) / 100.0f - 0.5f) * 2 * shakeIntensity;
        }
        return 0;
    }

    float getShakeOffsetY() {
        if (shakeDuration > 0) {
            return ((rand() % 100) / 100.0f - 0.5f) * 2 * shakeIntensity;
        }
        return 0;
    }
};

// 피격 시
camera.shake(10.0f, 0.2f);  // 강도 10, 0.2초
```

---

## 실무 포인트
> 부드러운 카메라는 게임 느낌에 큰 영향.
> 데드존으로 불필요한 움직임 방지.
> 카메라 흔들림으로 타격감 향상.

---

## 예제 파일
- `examples/CameraBasic.cpp` - 카메라 기초
- `examples/CameraFollow.cpp` - 카메라 따라가기
- `examples/Scrolling.cpp` - 화면 스크롤

---

## 다음 단계
→ Chapter 26: 오디오
