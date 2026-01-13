# Chapter 22. 애니메이션

> 스프라이트 시트, 프레임 애니메이션, 상태 관리

---

## 학습 목표
- 스프라이트 시트 이해
- 프레임 애니메이션 구현
- 애니메이션 상태 관리

---

## 22-1. 스프라이트 시트

### 스프라이트 시트란?
여러 프레임을 하나의 이미지로 합친 것

```
┌────┬────┬────┬────┐
│ 0  │ 1  │ 2  │ 3  │  ← Idle 애니메이션
├────┼────┼────┼────┤
│ 4  │ 5  │ 6  │ 7  │  ← Run 애니메이션
├────┼────┼────┼────┤
│ 8  │ 9  │ 10 │ 11 │  ← Attack 애니메이션
└────┴────┴────┴────┘
```

### 프레임 추출
```cpp
// 각 프레임 크기
const int FRAME_WIDTH = 32;
const int FRAME_HEIGHT = 32;

// n번째 프레임의 소스 영역 계산
SDL_Rect getFrameRect(int frameIndex, int columns) {
    int col = frameIndex % columns;
    int row = frameIndex / columns;

    return {
        col * FRAME_WIDTH,
        row * FRAME_HEIGHT,
        FRAME_WIDTH,
        FRAME_HEIGHT
    };
}
```

---

## 22-2. 프레임 애니메이션

### 기본 구현
```cpp
class Animation {
    SDL_Texture* spriteSheet;
    int frameWidth, frameHeight;
    int startFrame, endFrame;
    int currentFrame;
    float frameDuration;  // 프레임당 시간
    float elapsedTime;
    bool loop;

public:
    Animation(SDL_Texture* sheet, int fw, int fh,
              int start, int end, float duration, bool looping = true)
        : spriteSheet(sheet), frameWidth(fw), frameHeight(fh),
          startFrame(start), endFrame(end), currentFrame(start),
          frameDuration(duration), elapsedTime(0), loop(looping) {}

    void update(float dt) {
        elapsedTime += dt;

        if (elapsedTime >= frameDuration) {
            elapsedTime = 0;
            currentFrame++;

            if (currentFrame > endFrame) {
                currentFrame = loop ? startFrame : endFrame;
            }
        }
    }

    SDL_Rect getCurrentFrameRect(int columns) {
        int col = currentFrame % columns;
        int row = currentFrame / columns;
        return {col * frameWidth, row * frameHeight, frameWidth, frameHeight};
    }

    void reset() {
        currentFrame = startFrame;
        elapsedTime = 0;
    }

    bool isFinished() {
        return !loop && currentFrame == endFrame;
    }
};
```

### 사용 예시
```cpp
// 생성 (스프라이트시트, 프레임크기, 시작, 끝, 프레임당 시간)
Animation idleAnim(spriteSheet, 32, 32, 0, 3, 0.1f);
Animation runAnim(spriteSheet, 32, 32, 4, 7, 0.08f);
Animation attackAnim(spriteSheet, 32, 32, 8, 11, 0.05f, false);

// 업데이트
currentAnim->update(deltaTime);

// 렌더링
SDL_Rect src = currentAnim->getCurrentFrameRect(4);  // 4열
SDL_Rect dst = {playerX, playerY, 64, 64};
SDL_RenderCopy(renderer, spriteSheet, &src, &dst);
```

---

## 22-3. 애니메이션 상태 관리

### Animator 클래스
```cpp
class Animator {
    std::unordered_map<std::string, Animation> animations;
    Animation* currentAnimation;
    std::string currentState;

public:
    void addAnimation(const std::string& name, Animation anim) {
        animations[name] = anim;
        if (!currentAnimation) {
            currentAnimation = &animations[name];
            currentState = name;
        }
    }

    void play(const std::string& name) {
        if (currentState != name) {
            currentState = name;
            currentAnimation = &animations[name];
            currentAnimation->reset();
        }
    }

    void update(float dt) {
        if (currentAnimation) {
            currentAnimation->update(dt);
        }
    }

    SDL_Rect getCurrentFrameRect(int columns) {
        return currentAnimation->getCurrentFrameRect(columns);
    }

    bool isFinished() {
        return currentAnimation && currentAnimation->isFinished();
    }
};
```

### Player에서 사용
```cpp
class Player {
    Animator animator;
    enum class State { Idle, Running, Jumping, Attacking };
    State state = State::Idle;

public:
    void init(SDL_Texture* sheet) {
        animator.addAnimation("idle", Animation(sheet, 32, 32, 0, 3, 0.1f));
        animator.addAnimation("run", Animation(sheet, 32, 32, 4, 7, 0.08f));
        animator.addAnimation("jump", Animation(sheet, 32, 32, 8, 9, 0.15f, false));
        animator.addAnimation("attack", Animation(sheet, 32, 32, 10, 13, 0.05f, false));
    }

    void update(float dt) {
        // 상태 전환
        if (state == State::Attacking && animator.isFinished()) {
            state = State::Idle;
        }

        // 애니메이션 선택
        switch (state) {
            case State::Idle:    animator.play("idle"); break;
            case State::Running: animator.play("run"); break;
            case State::Jumping: animator.play("jump"); break;
            case State::Attacking: animator.play("attack"); break;
        }

        animator.update(dt);
    }

    void attack() {
        if (state != State::Attacking) {
            state = State::Attacking;
        }
    }
};
```

---

## 실무 포인트
> 스프라이트 시트는 드로우콜 최소화로 성능 향상.
> 상태 머신으로 애니메이션 전환 관리.
> 공격 같은 단발성 애니메이션은 loop = false.

---

## 예제 파일
- `examples/SpriteSheet.cpp` - 스프라이트 시트
- `examples/FrameAnimation.cpp` - 프레임 애니메이션
- `examples/AnimationState.cpp` - 애니메이션 상태 관리

---

## 다음 단계
→ Chapter 23: 충돌 처리
