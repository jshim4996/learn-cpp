# Chapter 19. 렌더링

> 렌더러, 도형, 색상, 화면 관리

---

## 학습 목표
- 렌더러 생성 및 사용
- 기본 도형 그리기
- 색상 설정
- 화면 클리어와 표시

---

## 19-1. 렌더러 생성

### SDL2
```cpp
// 렌더러 생성
SDL_Renderer* renderer = SDL_CreateRenderer(
    window,
    -1,  // 기본 드라이버
    SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
);

// 렌더러 플래그
// SDL_RENDERER_SOFTWARE - 소프트웨어 렌더링
// SDL_RENDERER_ACCELERATED - 하드웨어 가속
// SDL_RENDERER_PRESENTVSYNC - 수직 동기화
```

### SFML
```cpp
// SFML은 RenderWindow가 렌더러 역할
sf::RenderWindow window(sf::VideoMode(800, 600), "Game");
```

---

## 19-2. 도형 그리기

### SDL2
```cpp
// 점
SDL_RenderDrawPoint(renderer, x, y);

// 선
SDL_RenderDrawLine(renderer, x1, y1, x2, y2);

// 사각형 (외곽선)
SDL_Rect rect = {100, 100, 50, 50};
SDL_RenderDrawRect(renderer, &rect);

// 사각형 (채움)
SDL_RenderFillRect(renderer, &rect);

// 여러 점/선
SDL_Point points[] = {{10, 10}, {20, 20}, {30, 10}};
SDL_RenderDrawLines(renderer, points, 3);
```

### SFML
```cpp
// 사각형
sf::RectangleShape rect(sf::Vector2f(50, 50));
rect.setPosition(100, 100);
window.draw(rect);

// 원
sf::CircleShape circle(25);  // 반지름 25
circle.setPosition(200, 100);
window.draw(circle);

// 선
sf::Vertex line[] = {
    sf::Vertex(sf::Vector2f(10, 10)),
    sf::Vertex(sf::Vector2f(100, 100))
};
window.draw(line, 2, sf::Lines);
```

---

## 19-3. 색상 설정

### SDL2
```cpp
// 렌더 색상 설정 (R, G, B, A)
SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);  // 빨강
SDL_RenderFillRect(renderer, &rect);

SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);  // 초록
SDL_RenderDrawLine(renderer, 0, 0, 100, 100);

// 투명도
SDL_SetRenderDrawColor(renderer, 0, 0, 255, 128);  // 반투명 파랑
```

### SFML
```cpp
// 채우기 색상
rect.setFillColor(sf::Color::Red);
rect.setFillColor(sf::Color(255, 128, 0));  // 주황
rect.setFillColor(sf::Color(0, 255, 0, 128));  // 반투명 초록

// 외곽선
rect.setOutlineColor(sf::Color::White);
rect.setOutlineThickness(2);
```

### 게임에서 자주 쓰는 색상
```cpp
// SDL2
struct Colors {
    static constexpr SDL_Color BLACK = {0, 0, 0, 255};
    static constexpr SDL_Color WHITE = {255, 255, 255, 255};
    static constexpr SDL_Color RED = {255, 0, 0, 255};
    static constexpr SDL_Color GREEN = {0, 255, 0, 255};
    static constexpr SDL_Color BLUE = {0, 0, 255, 255};
};
```

---

## 19-4. 화면 클리어 / 화면 표시

### SDL2
```cpp
void render() {
    // 1. 화면 클리어 (배경색으로)
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);  // 검정
    SDL_RenderClear(renderer);

    // 2. 그리기
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_Rect player = {playerX, playerY, 32, 32};
    SDL_RenderFillRect(renderer, &player);

    // 3. 화면에 표시
    SDL_RenderPresent(renderer);
}
```

### SFML
```cpp
void render() {
    // 1. 화면 클리어
    window.clear(sf::Color::Black);

    // 2. 그리기
    window.draw(playerSprite);
    window.draw(enemySprite);

    // 3. 화면에 표시
    window.display();
}
```

### 더블 버퍼링
```
버퍼 A (화면 표시) ←── 사용자가 보는 화면
버퍼 B (그리기 중) ←── 새 프레임 준비

RenderPresent/display() 호출 시 버퍼 교체
→ 화면 깜빡임 방지
```

---

## 실무 포인트
> 매 프레임 Clear → Draw → Present 순서 지키기.
> 색상은 struct/enum으로 미리 정의해두면 편리.

---

## 예제 파일
- `examples/Renderer.cpp` - 렌더러 생성
- `examples/DrawShapes.cpp` - 도형 그리기
- `examples/Colors.cpp` - 색상 설정

---

## 다음 단계
→ Chapter 20: 스프라이트
