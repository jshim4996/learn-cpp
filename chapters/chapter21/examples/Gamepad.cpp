/**
 * Chapter 21 - 게임패드 입력
 *
 * SDL2 게임 컨트롤러 입력 처리
 */
#include <iostream>
#include <cmath>
#include <string>

// 게임패드 버튼 (Xbox 스타일)
enum class GamepadButton {
    A, B, X, Y,
    Back, Guide, Start,
    LeftStick, RightStick,
    LeftShoulder, RightShoulder,
    DPadUp, DPadDown, DPadLeft, DPadRight,
    Count
};

// 게임패드 축
enum class GamepadAxis {
    LeftX, LeftY,       // 왼쪽 스틱
    RightX, RightY,     // 오른쪽 스틱
    TriggerLeft,        // L2/LT
    TriggerRight,       // R2/RT
    Count
};

std::string getButtonName(GamepadButton button) {
    static const char* names[] = {
        "A", "B", "X", "Y",
        "Back", "Guide", "Start",
        "L3", "R3",
        "LB", "RB",
        "DPad Up", "DPad Down", "DPad Left", "DPad Right"
    };
    int index = static_cast<int>(button);
    if (index < 15) return names[index];
    return "Unknown";
}

// 게임패드 입력 관리자
class GamepadInput {
private:
    static const int BUTTON_COUNT = 16;
    static const int AXIS_COUNT = 6;

    bool currentButtons[BUTTON_COUNT] = {false};
    bool previousButtons[BUTTON_COUNT] = {false};

    float axisValues[AXIS_COUNT] = {0};
    float deadzone = 0.15f;  // 데드존 (0~1)

    bool connected = false;
    int deviceIndex = 0;
    std::string name = "Unknown Controller";

    // SDL_GameController* controller = nullptr;

public:
    bool init(int index = 0) {
        deviceIndex = index;

        /*
        // SDL2 게임 컨트롤러 초기화
        if (SDL_NumJoysticks() > index) {
            if (SDL_IsGameController(index)) {
                controller = SDL_GameControllerOpen(index);
                if (controller) {
                    name = SDL_GameControllerName(controller);
                    connected = true;
                    return true;
                }
            }
        }
        */

        // 시뮬레이션
        connected = true;
        name = "Xbox Controller";
        std::cout << "Gamepad connected: " << name << std::endl;
        return true;
    }

    void update() {
        // 이전 상태 저장
        for (int i = 0; i < BUTTON_COUNT; i++) {
            previousButtons[i] = currentButtons[i];
        }

        /*
        // SDL2 버튼 상태 읽기
        for (int i = 0; i < SDL_CONTROLLER_BUTTON_MAX; i++) {
            currentButtons[i] = SDL_GameControllerGetButton(controller, (SDL_GameControllerButton)i);
        }

        // 축 값 읽기 (-32768 ~ 32767 -> -1.0 ~ 1.0)
        for (int i = 0; i < SDL_CONTROLLER_AXIS_MAX; i++) {
            int16_t raw = SDL_GameControllerGetAxis(controller, (SDL_GameControllerAxis)i);
            axisValues[i] = raw / 32767.0f;
        }
        */
    }

    // 버튼 상태
    bool isButtonDown(GamepadButton button) const {
        return currentButtons[static_cast<int>(button)];
    }

    bool isButtonPressed(GamepadButton button) const {
        int b = static_cast<int>(button);
        return currentButtons[b] && !previousButtons[b];
    }

    bool isButtonReleased(GamepadButton button) const {
        int b = static_cast<int>(button);
        return !currentButtons[b] && previousButtons[b];
    }

    // 축 값 (데드존 적용)
    float getAxis(GamepadAxis axis) const {
        float value = axisValues[static_cast<int>(axis)];

        // 데드존 적용
        if (std::abs(value) < deadzone) {
            return 0.0f;
        }

        // 데드존 이후 값을 0~1로 정규화
        float sign = (value > 0) ? 1.0f : -1.0f;
        return sign * (std::abs(value) - deadzone) / (1.0f - deadzone);
    }

    // 스틱 값 (2D 벡터)
    void getLeftStick(float& x, float& y) const {
        x = getAxis(GamepadAxis::LeftX);
        y = getAxis(GamepadAxis::LeftY);
    }

    void getRightStick(float& x, float& y) const {
        x = getAxis(GamepadAxis::RightX);
        y = getAxis(GamepadAxis::RightY);
    }

    // 트리거 (0~1)
    float getLeftTrigger() const {
        return std::max(0.0f, getAxis(GamepadAxis::TriggerLeft));
    }

    float getRightTrigger() const {
        return std::max(0.0f, getAxis(GamepadAxis::TriggerRight));
    }

    // 진동 (럼블)
    void rumble(float lowFreq, float highFreq, int durationMs) {
        std::cout << "Rumble: low=" << lowFreq << ", high=" << highFreq
                  << ", duration=" << durationMs << "ms" << std::endl;
        /*
        SDL_GameControllerRumble(controller,
            (Uint16)(lowFreq * 65535),
            (Uint16)(highFreq * 65535),
            durationMs);
        */
    }

    // 연결 상태
    bool isConnected() const { return connected; }
    const std::string& getName() const { return name; }

    void setDeadzone(float dz) { deadzone = dz; }

    // 시뮬레이션용 설정
    void simulateButton(GamepadButton button, bool pressed) {
        currentButtons[static_cast<int>(button)] = pressed;
        if (pressed) {
            std::cout << "[Gamepad] " << getButtonName(button) << " pressed" << std::endl;
        } else {
            std::cout << "[Gamepad] " << getButtonName(button) << " released" << std::endl;
        }
    }

    void simulateAxis(GamepadAxis axis, float value) {
        axisValues[static_cast<int>(axis)] = value;
    }

    void close() {
        // SDL_GameControllerClose(controller);
        connected = false;
    }
};

int main() {
    std::cout << "=== SDL2 게임패드 입력 ===" << std::endl;

    GamepadInput gamepad;

    if (gamepad.init(0)) {
        std::cout << "Controller: " << gamepad.getName() << std::endl;
    }

    // 시뮬레이션
    std::cout << "\n--- 게임패드 입력 시뮬레이션 ---" << std::endl;

    // 프레임 1: A 버튼 누름
    std::cout << "\n[Frame 1]" << std::endl;
    gamepad.update();
    gamepad.simulateButton(GamepadButton::A, true);

    std::cout << "A button down: " << gamepad.isButtonDown(GamepadButton::A) << std::endl;

    // 프레임 2: 스틱 이동
    std::cout << "\n[Frame 2]" << std::endl;
    gamepad.update();
    gamepad.simulateAxis(GamepadAxis::LeftX, 0.8f);
    gamepad.simulateAxis(GamepadAxis::LeftY, -0.5f);

    float lx, ly;
    gamepad.getLeftStick(lx, ly);
    std::cout << "Left stick: (" << lx << ", " << ly << ")" << std::endl;

    // 데드존 테스트
    gamepad.simulateAxis(GamepadAxis::RightX, 0.1f);  // 데드존 내
    float rx, ry;
    gamepad.getRightStick(rx, ry);
    std::cout << "Right stick (in deadzone): (" << rx << ", " << ry << ")" << std::endl;

    // 트리거
    std::cout << "\n[Frame 3]" << std::endl;
    gamepad.update();
    gamepad.simulateAxis(GamepadAxis::TriggerRight, 0.7f);

    std::cout << "Right trigger: " << gamepad.getRightTrigger() << std::endl;

    // 진동
    std::cout << "\n[Rumble Test]" << std::endl;
    gamepad.rumble(0.5f, 0.8f, 200);

    // D-Pad
    std::cout << "\n[Frame 4]" << std::endl;
    gamepad.update();
    gamepad.simulateButton(GamepadButton::DPadUp, true);
    gamepad.simulateButton(GamepadButton::DPadRight, true);

    std::cout << "DPad Up: " << gamepad.isButtonDown(GamepadButton::DPadUp) << std::endl;
    std::cout << "DPad Right: " << gamepad.isButtonDown(GamepadButton::DPadRight) << std::endl;

    std::cout << "\n=== SDL2 게임패드 함수 ===" << std::endl;
    std::cout << "SDL_GameControllerOpen: 컨트롤러 열기" << std::endl;
    std::cout << "SDL_GameControllerGetButton: 버튼 상태" << std::endl;
    std::cout << "SDL_GameControllerGetAxis: 축 값" << std::endl;
    std::cout << "SDL_GameControllerRumble: 진동" << std::endl;
    std::cout << "SDL_GameControllerClose: 컨트롤러 닫기" << std::endl;

    std::cout << "\n=== 버튼 매핑 ===" << std::endl;
    std::cout << "A/B/X/Y: 페이스 버튼" << std::endl;
    std::cout << "LB/RB: 숄더 버튼" << std::endl;
    std::cout << "LT/RT: 트리거 (아날로그)" << std::endl;
    std::cout << "L3/R3: 스틱 클릭" << std::endl;
    std::cout << "Start/Back/Guide: 메뉴 버튼" << std::endl;

    gamepad.close();

    return 0;
}
