/**
 * Chapter 21 - 마우스 입력
 *
 * SDL2 마우스 입력 처리
 */
#include <iostream>
#include <cmath>

// 마우스 버튼
enum class MouseButton {
    Left = 1,
    Middle = 2,
    Right = 3,
    X1 = 4,
    X2 = 5
};

// 마우스 입력 관리자
class MouseInput {
private:
    int currentX = 0, currentY = 0;
    int previousX = 0, previousY = 0;
    int deltaX = 0, deltaY = 0;

    bool currentButtons[6] = {false};
    bool previousButtons[6] = {false};

    int scrollX = 0, scrollY = 0;

public:
    // 매 프레임 시작 시 호출
    void update() {
        previousX = currentX;
        previousY = currentY;

        for (int i = 0; i < 6; i++) {
            previousButtons[i] = currentButtons[i];
        }

        // 스크롤 리셋
        scrollX = 0;
        scrollY = 0;

        /*
        // SDL2 마우스 상태
        Uint32 buttons = SDL_GetMouseState(&currentX, &currentY);
        currentButtons[1] = buttons & SDL_BUTTON(SDL_BUTTON_LEFT);
        currentButtons[2] = buttons & SDL_BUTTON(SDL_BUTTON_MIDDLE);
        currentButtons[3] = buttons & SDL_BUTTON(SDL_BUTTON_RIGHT);
        */

        deltaX = currentX - previousX;
        deltaY = currentY - previousY;
    }

    // 이벤트 처리
    void handleMouseMove(int x, int y) {
        currentX = x;
        currentY = y;
        deltaX = currentX - previousX;
        deltaY = currentY - previousY;
        std::cout << "[MouseMove] (" << x << ", " << y << ")" << std::endl;
    }

    void handleMouseDown(MouseButton button, int x, int y) {
        currentButtons[static_cast<int>(button)] = true;
        currentX = x;
        currentY = y;
        std::cout << "[MouseDown] Button " << static_cast<int>(button) << " at (" << x << ", " << y << ")" << std::endl;
    }

    void handleMouseUp(MouseButton button, int x, int y) {
        currentButtons[static_cast<int>(button)] = false;
        currentX = x;
        currentY = y;
        std::cout << "[MouseUp] Button " << static_cast<int>(button) << " at (" << x << ", " << y << ")" << std::endl;
    }

    void handleMouseWheel(int x, int y) {
        scrollX = x;
        scrollY = y;
        std::cout << "[MouseWheel] (" << x << ", " << y << ")" << std::endl;
    }

    // 현재 위치
    int getX() const { return currentX; }
    int getY() const { return currentY; }

    // 이동량
    int getDeltaX() const { return deltaX; }
    int getDeltaY() const { return deltaY; }

    // 스크롤
    int getScrollX() const { return scrollX; }
    int getScrollY() const { return scrollY; }

    // 버튼 상태
    bool isButtonDown(MouseButton button) const {
        return currentButtons[static_cast<int>(button)];
    }

    bool isButtonPressed(MouseButton button) const {
        int b = static_cast<int>(button);
        return currentButtons[b] && !previousButtons[b];
    }

    bool isButtonReleased(MouseButton button) const {
        int b = static_cast<int>(button);
        return !currentButtons[b] && previousButtons[b];
    }

    // 사각형 내 클릭 확인
    bool isClickInRect(int rx, int ry, int rw, int rh) const {
        return currentX >= rx && currentX < rx + rw &&
               currentY >= ry && currentY < ry + rh &&
               isButtonPressed(MouseButton::Left);
    }

    // 두 점 사이 거리
    float distanceTo(float x, float y) const {
        float dx = currentX - x;
        float dy = currentY - y;
        return std::sqrt(dx * dx + dy * dy);
    }
};

// UI 버튼 예제
class Button {
public:
    int x, y, width, height;
    std::string text;
    bool hovered = false;
    bool pressed = false;

    Button(int x, int y, int w, int h, const std::string& text)
        : x(x), y(y), width(w), height(h), text(text) {}

    void update(const MouseInput& mouse) {
        // 호버 체크
        int mx = mouse.getX();
        int my = mouse.getY();
        hovered = (mx >= x && mx < x + width && my >= y && my < y + height);

        // 클릭 체크
        if (hovered && mouse.isButtonPressed(MouseButton::Left)) {
            pressed = true;
            std::cout << "Button '" << text << "' clicked!" << std::endl;
        } else {
            pressed = false;
        }
    }

    void draw() const {
        std::cout << "Button '" << text << "' at (" << x << "," << y << ") "
                  << width << "x" << height;
        if (hovered) std::cout << " [HOVERED]";
        if (pressed) std::cout << " [PRESSED]";
        std::cout << std::endl;
    }
};

int main() {
    std::cout << "=== SDL2 마우스 입력 ===" << std::endl;

    MouseInput mouse;

    // 시뮬레이션
    std::cout << "\n--- 마우스 입력 시뮬레이션 ---" << std::endl;

    // 프레임 1: 마우스 이동
    std::cout << "\n[Frame 1]" << std::endl;
    mouse.update();
    mouse.handleMouseMove(100, 150);

    std::cout << "Position: (" << mouse.getX() << ", " << mouse.getY() << ")" << std::endl;
    std::cout << "Delta: (" << mouse.getDeltaX() << ", " << mouse.getDeltaY() << ")" << std::endl;

    // 프레임 2: 클릭
    std::cout << "\n[Frame 2]" << std::endl;
    mouse.update();
    mouse.handleMouseDown(MouseButton::Left, 120, 180);

    std::cout << "Left button down: " << mouse.isButtonDown(MouseButton::Left) << std::endl;
    std::cout << "Left button pressed: " << mouse.isButtonPressed(MouseButton::Left) << std::endl;

    // 프레임 3: 드래그
    std::cout << "\n[Frame 3]" << std::endl;
    mouse.update();
    mouse.handleMouseMove(150, 200);

    std::cout << "Dragging: " << (mouse.isButtonDown(MouseButton::Left) ? "yes" : "no") << std::endl;
    std::cout << "Delta: (" << mouse.getDeltaX() << ", " << mouse.getDeltaY() << ")" << std::endl;

    // 프레임 4: 릴리즈
    std::cout << "\n[Frame 4]" << std::endl;
    mouse.update();
    mouse.handleMouseUp(MouseButton::Left, 150, 200);

    std::cout << "Left button released: " << mouse.isButtonReleased(MouseButton::Left) << std::endl;

    // 프레임 5: 스크롤
    std::cout << "\n[Frame 5]" << std::endl;
    mouse.update();
    mouse.handleMouseWheel(0, 3);

    std::cout << "Scroll Y: " << mouse.getScrollY() << std::endl;

    // 버튼 테스트
    std::cout << "\n--- UI 버튼 테스트 ---" << std::endl;

    Button startButton(100, 200, 150, 50, "Start Game");
    Button exitButton(100, 270, 150, 50, "Exit");

    mouse.update();
    mouse.handleMouseMove(150, 220);  // 버튼 위로

    startButton.update(mouse);
    exitButton.update(mouse);

    startButton.draw();
    exitButton.draw();

    // 버튼 클릭
    mouse.update();
    mouse.handleMouseDown(MouseButton::Left, 150, 220);
    startButton.update(mouse);
    startButton.draw();

    std::cout << "\n=== SDL2 마우스 함수 ===" << std::endl;
    std::cout << "SDL_GetMouseState: 마우스 위치와 버튼 상태" << std::endl;
    std::cout << "SDL_MOUSEMOTION: 마우스 이동 이벤트" << std::endl;
    std::cout << "SDL_MOUSEBUTTONDOWN: 버튼 누름 이벤트" << std::endl;
    std::cout << "SDL_MOUSEBUTTONUP: 버튼 뗌 이벤트" << std::endl;
    std::cout << "SDL_MOUSEWHEEL: 스크롤 이벤트" << std::endl;
    std::cout << "SDL_WarpMouseInWindow: 마우스 위치 설정" << std::endl;
    std::cout << "SDL_ShowCursor: 커서 표시/숨김" << std::endl;

    return 0;
}
