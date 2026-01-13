/**
 * Chapter 18 - 이벤트 처리
 *
 * SDL2 이벤트 시스템 이해를 위한 예제
 */
#include <iostream>
#include <string>

// SDL2 헤더 (실제 사용 시)
// #include <SDL2/SDL.h>

// 이벤트 타입 (SDL2 스타일)
enum class EventType {
    None,
    Quit,
    KeyDown,
    KeyUp,
    MouseMove,
    MouseButtonDown,
    MouseButtonUp,
    MouseWheel,
    WindowResize
};

// 키 코드 (일부)
enum class KeyCode {
    Unknown,
    A, B, C, D, E, F, G, H, I, J, K, L, M,
    N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
    Num0, Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9,
    Space, Enter, Escape, Tab, Backspace,
    Left, Right, Up, Down,
    LShift, RShift, LCtrl, RCtrl
};

// 마우스 버튼
enum class MouseButton {
    Left,
    Middle,
    Right
};

// 이벤트 데이터
struct Event {
    EventType type = EventType::None;

    // 키보드 이벤트
    KeyCode key = KeyCode::Unknown;

    // 마우스 이벤트
    int mouseX = 0;
    int mouseY = 0;
    MouseButton mouseButton = MouseButton::Left;
    int wheelY = 0;  // 스크롤

    // 윈도우 이벤트
    int windowWidth = 0;
    int windowHeight = 0;
};

// 입력 상태 관리
class InputManager {
private:
    bool keys[256] = {false};
    bool prevKeys[256] = {false};

    int mouseX = 0, mouseY = 0;
    bool mouseButtons[3] = {false};
    bool prevMouseButtons[3] = {false};

public:
    void update() {
        // 이전 상태 저장
        for (int i = 0; i < 256; i++) {
            prevKeys[i] = keys[i];
        }
        for (int i = 0; i < 3; i++) {
            prevMouseButtons[i] = mouseButtons[i];
        }
    }

    void handleEvent(const Event& event) {
        switch (event.type) {
            case EventType::KeyDown:
                keys[static_cast<int>(event.key)] = true;
                break;

            case EventType::KeyUp:
                keys[static_cast<int>(event.key)] = false;
                break;

            case EventType::MouseMove:
                mouseX = event.mouseX;
                mouseY = event.mouseY;
                break;

            case EventType::MouseButtonDown:
                mouseButtons[static_cast<int>(event.mouseButton)] = true;
                break;

            case EventType::MouseButtonUp:
                mouseButtons[static_cast<int>(event.mouseButton)] = false;
                break;

            default:
                break;
        }
    }

    // 키가 눌려있는지
    bool isKeyPressed(KeyCode key) const {
        return keys[static_cast<int>(key)];
    }

    // 키가 방금 눌렸는지 (이번 프레임)
    bool isKeyJustPressed(KeyCode key) const {
        int k = static_cast<int>(key);
        return keys[k] && !prevKeys[k];
    }

    // 키가 방금 떼어졌는지 (이번 프레임)
    bool isKeyJustReleased(KeyCode key) const {
        int k = static_cast<int>(key);
        return !keys[k] && prevKeys[k];
    }

    // 마우스 위치
    int getMouseX() const { return mouseX; }
    int getMouseY() const { return mouseY; }

    // 마우스 버튼
    bool isMousePressed(MouseButton button) const {
        return mouseButtons[static_cast<int>(button)];
    }

    bool isMouseJustPressed(MouseButton button) const {
        int b = static_cast<int>(button);
        return mouseButtons[b] && !prevMouseButtons[b];
    }
};

// 이벤트 처리 예제 함수
void processEvent(const Event& event, InputManager& input) {
    input.handleEvent(event);

    switch (event.type) {
        case EventType::Quit:
            std::cout << "[이벤트] 종료 요청" << std::endl;
            break;

        case EventType::KeyDown:
            std::cout << "[이벤트] 키 누름: " << static_cast<int>(event.key) << std::endl;
            break;

        case EventType::KeyUp:
            std::cout << "[이벤트] 키 뗌: " << static_cast<int>(event.key) << std::endl;
            break;

        case EventType::MouseMove:
            std::cout << "[이벤트] 마우스 이동: (" << event.mouseX << ", " << event.mouseY << ")" << std::endl;
            break;

        case EventType::MouseButtonDown:
            std::cout << "[이벤트] 마우스 클릭: " << static_cast<int>(event.mouseButton) << std::endl;
            break;

        case EventType::WindowResize:
            std::cout << "[이벤트] 윈도우 크기 변경: " << event.windowWidth << "x" << event.windowHeight << std::endl;
            break;

        default:
            break;
    }
}

/*
// 실제 SDL2 이벤트 처리 예제
void processSDLEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                running = false;
                break;

            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    running = false;
                }
                break;

            case SDL_KEYUP:
                break;

            case SDL_MOUSEMOTION:
                mouseX = event.motion.x;
                mouseY = event.motion.y;
                break;

            case SDL_MOUSEBUTTONDOWN:
                if (event.button.button == SDL_BUTTON_LEFT) {
                    // 왼쪽 클릭
                }
                break;

            case SDL_MOUSEWHEEL:
                scrollY = event.wheel.y;
                break;

            case SDL_WINDOWEVENT:
                if (event.window.event == SDL_WINDOWEVENT_RESIZED) {
                    screenWidth = event.window.data1;
                    screenHeight = event.window.data2;
                }
                break;
        }
    }
}
*/

int main() {
    std::cout << "=== SDL2 이벤트 처리 예제 ===" << std::endl;

    InputManager input;

    // 시뮬레이션: 이벤트 생성
    std::cout << "\n--- 이벤트 시뮬레이션 ---" << std::endl;

    // 키 누름
    Event keyDown;
    keyDown.type = EventType::KeyDown;
    keyDown.key = KeyCode::Space;
    processEvent(keyDown, input);

    // 마우스 이동
    Event mouseMove;
    mouseMove.type = EventType::MouseMove;
    mouseMove.mouseX = 400;
    mouseMove.mouseY = 300;
    processEvent(mouseMove, input);

    // 마우스 클릭
    Event mouseClick;
    mouseClick.type = EventType::MouseButtonDown;
    mouseClick.mouseButton = MouseButton::Left;
    processEvent(mouseClick, input);

    // 윈도우 크기 변경
    Event resize;
    resize.type = EventType::WindowResize;
    resize.windowWidth = 1920;
    resize.windowHeight = 1080;
    processEvent(resize, input);

    // 종료
    Event quit;
    quit.type = EventType::Quit;
    processEvent(quit, input);

    std::cout << "\n--- 입력 상태 확인 ---" << std::endl;
    std::cout << "Space 눌림: " << (input.isKeyPressed(KeyCode::Space) ? "예" : "아니오") << std::endl;
    std::cout << "마우스 위치: (" << input.getMouseX() << ", " << input.getMouseY() << ")" << std::endl;
    std::cout << "왼쪽 클릭: " << (input.isMousePressed(MouseButton::Left) ? "예" : "아니오") << std::endl;

    std::cout << "\n=== SDL2 주요 이벤트 타입 ===" << std::endl;
    std::cout << "SDL_QUIT: 종료 (X 버튼 클릭)" << std::endl;
    std::cout << "SDL_KEYDOWN/UP: 키보드 입력" << std::endl;
    std::cout << "SDL_MOUSEMOTION: 마우스 이동" << std::endl;
    std::cout << "SDL_MOUSEBUTTONDOWN/UP: 마우스 클릭" << std::endl;
    std::cout << "SDL_MOUSEWHEEL: 마우스 휠" << std::endl;
    std::cout << "SDL_WINDOWEVENT: 윈도우 이벤트" << std::endl;

    return 0;
}
