# Chapter 21. 입력 처리

> 키보드, 마우스, 게임패드 입력

---

## 학습 목표
- 키보드 입력 처리
- 마우스 입력 처리
- 게임패드 입력 처리

---

## 21-1. 키보드 입력

### SDL2 - 이벤트 방식
```cpp
SDL_Event event;
while (SDL_PollEvent(&event)) {
    if (event.type == SDL_KEYDOWN) {
        switch (event.key.keysym.sym) {
            case SDLK_LEFT:
                player.moveLeft();
                break;
            case SDLK_RIGHT:
                player.moveRight();
                break;
            case SDLK_SPACE:
                player.jump();
                break;
        }
    }
    if (event.type == SDL_KEYUP) {
        // 키 뗌
    }
}
```

### SDL2 - 상태 방식 (지속 입력)
```cpp
const Uint8* keyState = SDL_GetKeyboardState(nullptr);

void update(float dt) {
    if (keyState[SDL_SCANCODE_LEFT]) {
        player.x -= speed * dt;
    }
    if (keyState[SDL_SCANCODE_RIGHT]) {
        player.x += speed * dt;
    }
    if (keyState[SDL_SCANCODE_SPACE]) {
        player.jump();
    }
}
```

### SFML
```cpp
// 이벤트 방식
sf::Event event;
while (window.pollEvent(event)) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Space) {
            player.jump();
        }
    }
}

// 상태 방식
if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
    player.x -= speed * dt;
}
if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
    player.x += speed * dt;
}
```

---

## 21-2. 마우스 입력

### SDL2
```cpp
// 이벤트 방식
if (event.type == SDL_MOUSEBUTTONDOWN) {
    if (event.button.button == SDL_BUTTON_LEFT) {
        int x = event.button.x;
        int y = event.button.y;
        player.attack(x, y);
    }
}

if (event.type == SDL_MOUSEMOTION) {
    int x = event.motion.x;
    int y = event.motion.y;
    cursor.setPosition(x, y);
}

// 상태 방식
int mouseX, mouseY;
Uint32 buttons = SDL_GetMouseState(&mouseX, &mouseY);
if (buttons & SDL_BUTTON(SDL_BUTTON_LEFT)) {
    // 왼쪽 버튼 누르는 중
}
```

### SFML
```cpp
// 이벤트 방식
if (event.type == sf::Event::MouseButtonPressed) {
    if (event.mouseButton.button == sf::Mouse::Left) {
        int x = event.mouseButton.x;
        int y = event.mouseButton.y;
    }
}

if (event.type == sf::Event::MouseMoved) {
    int x = event.mouseMove.x;
    int y = event.mouseMove.y;
}

// 상태 방식
sf::Vector2i pos = sf::Mouse::getPosition(window);
if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
    // 클릭 중
}
```

---

## 21-3. 게임패드 입력

### SDL2
```cpp
// 초기화
SDL_Init(SDL_INIT_GAMECONTROLLER);

// 컨트롤러 열기
SDL_GameController* controller = nullptr;
for (int i = 0; i < SDL_NumJoysticks(); i++) {
    if (SDL_IsGameController(i)) {
        controller = SDL_GameControllerOpen(i);
        break;
    }
}

// 이벤트 처리
if (event.type == SDL_CONTROLLERBUTTONDOWN) {
    if (event.cbutton.button == SDL_CONTROLLER_BUTTON_A) {
        player.jump();
    }
}

// 아날로그 스틱
Sint16 leftX = SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_LEFTX);
Sint16 leftY = SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_LEFTY);

// 데드존 적용
const int DEADZONE = 8000;
if (std::abs(leftX) > DEADZONE) {
    player.x += (leftX / 32768.0f) * speed * dt;
}
```

### SFML
```cpp
// 조이스틱 확인
if (sf::Joystick::isConnected(0)) {
    // 버튼
    if (sf::Joystick::isButtonPressed(0, 0)) {  // 버튼 0
        player.jump();
    }

    // 아날로그 스틱
    float x = sf::Joystick::getAxisPosition(0, sf::Joystick::X);
    float y = sf::Joystick::getAxisPosition(0, sf::Joystick::Y);

    // 데드존
    if (std::abs(x) > 15.0f) {
        player.x += (x / 100.0f) * speed * dt;
    }
}
```

### 입력 추상화
```cpp
class InputManager {
public:
    bool isActionPressed(const std::string& action) {
        if (action == "jump") {
            return keyState[SDL_SCANCODE_SPACE] ||
                   SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_A);
        }
        // ...
    }

    float getAxis(const std::string& axis) {
        if (axis == "horizontal") {
            if (keyState[SDL_SCANCODE_LEFT]) return -1.0f;
            if (keyState[SDL_SCANCODE_RIGHT]) return 1.0f;
            return SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_LEFTX) / 32768.0f;
        }
        return 0.0f;
    }
};
```

---

## 실무 포인트
> 이벤트 방식: 단발성 입력 (점프, 공격)
> 상태 방식: 지속 입력 (이동)
> 입력 추상화로 키보드/게임패드 통합 처리.

---

## 예제 파일
- `examples/Keyboard.cpp` - 키보드 입력
- `examples/Mouse.cpp` - 마우스 입력
- `examples/Gamepad.cpp` - 게임패드 입력

---

## 다음 단계
→ Chapter 22: 애니메이션
