# Chapter 27. UI

> 텍스트, 체력바, 메뉴

---

## 학습 목표
- 텍스트/폰트 출력
- 체력바, 점수 등 HUD
- 메뉴 화면 구현

---

## 27-1. 텍스트 출력 (폰트)

### SDL2_ttf
```cpp
#include <SDL2/SDL_ttf.h>

// 초기화
TTF_Init();

// 폰트 로드
TTF_Font* font = TTF_OpenFont("fonts/arial.ttf", 24);

// 텍스트 렌더링
SDL_Color white = {255, 255, 255, 255};
SDL_Surface* surface = TTF_RenderUTF8_Blended(font, "Hello, World!", white);
SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
SDL_FreeSurface(surface);

// 출력
SDL_Rect dst = {x, y, surface->w, surface->h};
SDL_QueryTexture(texture, nullptr, nullptr, &dst.w, &dst.h);
SDL_RenderCopy(renderer, texture, nullptr, &dst);

// 해제
SDL_DestroyTexture(texture);
TTF_CloseFont(font);
TTF_Quit();
```

### SFML
```cpp
// 폰트 로드
sf::Font font;
font.loadFromFile("fonts/arial.ttf");

// 텍스트 생성
sf::Text text;
text.setFont(font);
text.setString("Hello, World!");
text.setCharacterSize(24);
text.setFillColor(sf::Color::White);
text.setPosition(100, 100);

// 출력
window.draw(text);
```

### TextRenderer 클래스
```cpp
class TextRenderer {
    TTF_Font* font;
    SDL_Renderer* renderer;

public:
    TextRenderer(SDL_Renderer* r, const std::string& fontPath, int size) {
        renderer = r;
        font = TTF_OpenFont(fontPath.c_str(), size);
    }

    void render(const std::string& text, int x, int y, SDL_Color color) {
        SDL_Surface* surface = TTF_RenderUTF8_Blended(font, text.c_str(), color);
        SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

        SDL_Rect dst = {x, y, surface->w, surface->h};
        SDL_RenderCopy(renderer, texture, nullptr, &dst);

        SDL_FreeSurface(surface);
        SDL_DestroyTexture(texture);
    }

    ~TextRenderer() {
        TTF_CloseFont(font);
    }
};
```

---

## 27-2. 체력바, 점수 등

### 체력바
```cpp
class HealthBar {
    int x, y;
    int width, height;
    float* currentHp;
    float* maxHp;

public:
    HealthBar(int x, int y, int w, int h, float* current, float* max)
        : x(x), y(y), width(w), height(h), currentHp(current), maxHp(max) {}

    void render(SDL_Renderer* renderer) {
        // 배경 (회색)
        SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
        SDL_Rect bgRect = {x, y, width, height};
        SDL_RenderFillRect(renderer, &bgRect);

        // 체력 (빨강/초록)
        float ratio = *currentHp / *maxHp;
        int barWidth = (int)(width * ratio);

        SDL_Color color = (ratio > 0.3f) ?
            SDL_Color{0, 255, 0, 255} : SDL_Color{255, 0, 0, 255};

        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
        SDL_Rect hpRect = {x, y, barWidth, height};
        SDL_RenderFillRect(renderer, &hpRect);

        // 테두리
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDrawRect(renderer, &bgRect);
    }
};
```

### 점수 표시
```cpp
class ScoreDisplay {
    TextRenderer* textRenderer;
    int* score;

public:
    void render(int x, int y) {
        std::string text = "Score: " + std::to_string(*score);
        textRenderer->render(text, x, y, {255, 255, 255, 255});
    }
};
```

---

## 27-3. 메뉴 화면

### 버튼 클래스
```cpp
class Button {
    SDL_Rect rect;
    std::string text;
    std::function<void()> onClick;
    bool hovered = false;

public:
    Button(int x, int y, int w, int h, const std::string& txt,
           std::function<void()> callback)
        : rect{x, y, w, h}, text(txt), onClick(callback) {}

    void handleEvent(SDL_Event& event) {
        if (event.type == SDL_MOUSEMOTION) {
            int mx = event.motion.x;
            int my = event.motion.y;
            hovered = (mx >= rect.x && mx <= rect.x + rect.w &&
                      my >= rect.y && my <= rect.y + rect.h);
        }

        if (event.type == SDL_MOUSEBUTTONDOWN && hovered) {
            if (onClick) onClick();
        }
    }

    void render(SDL_Renderer* renderer, TextRenderer* text) {
        // 배경
        SDL_Color bg = hovered ? SDL_Color{100, 100, 100, 255}
                               : SDL_Color{50, 50, 50, 255};
        SDL_SetRenderDrawColor(renderer, bg.r, bg.g, bg.b, 255);
        SDL_RenderFillRect(renderer, &rect);

        // 텍스트 (중앙 정렬은 별도 계산 필요)
        text->render(this->text, rect.x + 10, rect.y + 10, {255, 255, 255, 255});
    }
};
```

### 메뉴 화면
```cpp
class MenuScene {
    std::vector<Button> buttons;
    TextRenderer* textRenderer;

public:
    void init() {
        buttons.push_back(Button(300, 200, 200, 50, "Start Game", []() {
            // 게임 시작
        }));

        buttons.push_back(Button(300, 270, 200, 50, "Options", []() {
            // 옵션 화면
        }));

        buttons.push_back(Button(300, 340, 200, 50, "Exit", []() {
            // 종료
        }));
    }

    void handleEvent(SDL_Event& event) {
        for (auto& button : buttons) {
            button.handleEvent(event);
        }
    }

    void render(SDL_Renderer* renderer) {
        // 타이틀
        textRenderer->render("My Game", 300, 100, {255, 255, 0, 255});

        // 버튼들
        for (auto& button : buttons) {
            button.render(renderer, textRenderer);
        }
    }
};
```

---

## 실무 포인트
> 텍스트 렌더링은 비용이 크므로 캐싱 권장.
> UI는 카메라와 별개로 화면 좌표에 고정.
> 메뉴는 상태 패턴이나 씬 시스템으로 관리.

---

## 예제 파일
- `examples/TextRender.cpp` - 텍스트 출력
- `examples/HealthBar.cpp` - 체력바/점수
- `examples/MenuScreen.cpp` - 메뉴 화면

---

## 다음 단계
→ Chapter 28: 구조
