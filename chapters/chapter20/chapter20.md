# Chapter 20. 스프라이트

> 이미지 로드, 출력, 변환

---

## 학습 목표
- 이미지/텍스처 로드
- 스프라이트 화면에 출력
- 이동, 회전, 크기 조절

---

## 20-1. 이미지/텍스처 로드

### SDL2 (SDL_image 필요)
```cpp
#include <SDL2/SDL_image.h>

// 초기화
IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG);

// 텍스처 로드
SDL_Texture* loadTexture(const std::string& path, SDL_Renderer* renderer) {
    SDL_Surface* surface = IMG_Load(path.c_str());
    if (!surface) {
        std::cerr << "이미지 로드 실패: " << IMG_GetError() << std::endl;
        return nullptr;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);

    return texture;
}

// 사용
SDL_Texture* playerTexture = loadTexture("player.png", renderer);

// 정리
SDL_DestroyTexture(playerTexture);
IMG_Quit();
```

### SFML
```cpp
// 텍스처 로드
sf::Texture texture;
if (!texture.loadFromFile("player.png")) {
    std::cerr << "이미지 로드 실패" << std::endl;
}

// 스프라이트에 텍스처 적용
sf::Sprite sprite;
sprite.setTexture(texture);
```

---

## 20-2. 스프라이트 출력

### SDL2
```cpp
void render() {
    SDL_RenderClear(renderer);

    // 전체 텍스처를 지정 위치에 그리기
    SDL_Rect destRect = {x, y, width, height};
    SDL_RenderCopy(renderer, texture, nullptr, &destRect);

    // 텍스처 일부만 그리기 (스프라이트 시트)
    SDL_Rect srcRect = {0, 0, 32, 32};  // 소스 영역
    SDL_Rect destRect2 = {100, 100, 64, 64};  // 대상 영역
    SDL_RenderCopy(renderer, spriteSheet, &srcRect, &destRect2);

    SDL_RenderPresent(renderer);
}
```

### SFML
```cpp
void render() {
    window.clear();

    // 스프라이트 그리기
    window.draw(sprite);

    // 일부 영역만 그리기
    sprite.setTextureRect(sf::IntRect(0, 0, 32, 32));

    window.display();
}
```

---

## 20-3. 스프라이트 이동/회전/크기 조절

### SDL2
```cpp
// 이동
destRect.x = newX;
destRect.y = newY;

// 크기 조절
destRect.w = newWidth;
destRect.h = newHeight;

// 회전 및 뒤집기
SDL_RenderCopyEx(
    renderer,
    texture,
    nullptr,       // 소스 (전체)
    &destRect,     // 대상
    angle,         // 회전 각도 (도)
    nullptr,       // 회전 중심 (nullptr = 중앙)
    SDL_FLIP_NONE  // 뒤집기
);

// 뒤집기 옵션
SDL_FLIP_NONE
SDL_FLIP_HORIZONTAL  // 좌우 반전
SDL_FLIP_VERTICAL    // 상하 반전
```

### SFML
```cpp
// 이동
sprite.setPosition(x, y);
sprite.move(dx, dy);  // 상대 이동

// 크기 조절
sprite.setScale(2.0f, 2.0f);  // 2배 확대
sprite.setScale(-1.0f, 1.0f);  // 좌우 반전

// 회전
sprite.setRotation(45.0f);  // 45도 회전
sprite.rotate(10.0f);  // 상대 회전

// 원점 설정 (회전/스케일 기준점)
sprite.setOrigin(16, 16);  // 중앙으로 설정
```

### 게임에서의 활용
```cpp
class Sprite {
    SDL_Texture* texture;
    float x, y;
    float width, height;
    float rotation;
    float scaleX, scaleY;

public:
    void render(SDL_Renderer* renderer) {
        SDL_Rect dest = {
            (int)x, (int)y,
            (int)(width * scaleX),
            (int)(height * scaleY)
        };

        SDL_RendererFlip flip = (scaleX < 0) ?
            SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;

        SDL_RenderCopyEx(renderer, texture, nullptr, &dest,
            rotation, nullptr, flip);
    }
};
```

---

## 실무 포인트
> 텍스처는 한 번 로드해서 재사용 (리소스 매니저).
> 스케일 -1로 좌우 반전하면 방향 전환 쉬움.

---

## 예제 파일
- `examples/LoadTexture.cpp` - 텍스처 로드
- `examples/DrawSprite.cpp` - 스프라이트 출력
- `examples/Transform.cpp` - 이동/회전/크기

---

## 다음 단계
→ Chapter 21: 입력 처리
