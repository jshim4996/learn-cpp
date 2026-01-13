/**
 * Chapter 21 - 키보드 입력
 *
 * SDL2 키보드 입력 처리
 */
#include <iostream>
#include <string>
#include <unordered_map>

// 키 코드 (SDL2 스타일)
enum class Key {
    Unknown = 0,
    A = 4, B, C, D, E, F, G, H, I, J, K, L, M,
    N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
    Num1 = 30, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9, Num0,
    Return = 40,
    Escape = 41,
    Backspace = 42,
    Tab = 43,
    Space = 44,
    Right = 79,
    Left = 80,
    Down = 81,
    Up = 82,
    LShift = 225,
    LCtrl = 224,
    LAlt = 226
};

// 키 이름
std::string getKeyName(Key key) {
    static std::unordered_map<Key, std::string> names = {
        {Key::A, "A"}, {Key::B, "B"}, {Key::C, "C"}, {Key::D, "D"},
        {Key::W, "W"}, {Key::S, "S"},
        {Key::Space, "Space"}, {Key::Escape, "Escape"},
        {Key::Up, "Up"}, {Key::Down, "Down"}, {Key::Left, "Left"}, {Key::Right, "Right"},
        {Key::LShift, "LShift"}, {Key::LCtrl, "LCtrl"}
    };

    auto it = names.find(key);
    return (it != names.end()) ? it->second : "Unknown";
}

// 키보드 입력 관리자
class KeyboardInput {
private:
    static const int MAX_KEYS = 256;
    bool currentKeys[MAX_KEYS] = {false};
    bool previousKeys[MAX_KEYS] = {false};

public:
    // 매 프레임 시작 시 호출
    void update() {
        // 이전 상태 저장
        for (int i = 0; i < MAX_KEYS; i++) {
            previousKeys[i] = currentKeys[i];
        }

        /*
        // SDL2 키보드 상태 가져오기
        const Uint8* state = SDL_GetKeyboardState(nullptr);
        for (int i = 0; i < MAX_KEYS; i++) {
            currentKeys[i] = state[i];
        }
        */
    }

    // 이벤트 처리 (SDL_PollEvent에서 호출)
    void handleKeyDown(Key key) {
        int code = static_cast<int>(key);
        if (code < MAX_KEYS) {
            currentKeys[code] = true;
            std::cout << "[KeyDown] " << getKeyName(key) << std::endl;
        }
    }

    void handleKeyUp(Key key) {
        int code = static_cast<int>(key);
        if (code < MAX_KEYS) {
            currentKeys[code] = false;
            std::cout << "[KeyUp] " << getKeyName(key) << std::endl;
        }
    }

    // 키가 현재 눌려있는지
    bool isKeyDown(Key key) const {
        int code = static_cast<int>(key);
        return (code < MAX_KEYS) && currentKeys[code];
    }

    // 키가 이번 프레임에 눌렸는지 (처음 눌림)
    bool isKeyPressed(Key key) const {
        int code = static_cast<int>(key);
        return (code < MAX_KEYS) && currentKeys[code] && !previousKeys[code];
    }

    // 키가 이번 프레임에 떼어졌는지
    bool isKeyReleased(Key key) const {
        int code = static_cast<int>(key);
        return (code < MAX_KEYS) && !currentKeys[code] && previousKeys[code];
    }

    // 수평 축 입력 (-1, 0, 1)
    int getHorizontalAxis() const {
        int axis = 0;
        if (isKeyDown(Key::Left) || isKeyDown(Key::A)) axis -= 1;
        if (isKeyDown(Key::Right) || isKeyDown(Key::D)) axis += 1;
        return axis;
    }

    // 수직 축 입력 (-1, 0, 1)
    int getVerticalAxis() const {
        int axis = 0;
        if (isKeyDown(Key::Up) || isKeyDown(Key::W)) axis -= 1;
        if (isKeyDown(Key::Down) || isKeyDown(Key::S)) axis += 1;
        return axis;
    }
};

// 플레이어 입력 처리 예제
class Player {
public:
    float x = 100, y = 100;
    float speed = 200;  // 픽셀/초

    void handleInput(const KeyboardInput& input, float deltaTime) {
        // 이동
        int dx = input.getHorizontalAxis();
        int dy = input.getVerticalAxis();

        x += dx * speed * deltaTime;
        y += dy * speed * deltaTime;

        // 점프 (Space가 처음 눌렸을 때만)
        if (input.isKeyPressed(Key::Space)) {
            std::cout << "Jump!" << std::endl;
        }

        // 달리기 (Shift 누르고 있을 때)
        if (input.isKeyDown(Key::LShift)) {
            x += dx * speed * 0.5f * deltaTime;  // 추가 속도
            y += dy * speed * 0.5f * deltaTime;
        }

        // ESC로 일시정지
        if (input.isKeyPressed(Key::Escape)) {
            std::cout << "Pause menu!" << std::endl;
        }
    }
};

int main() {
    std::cout << "=== SDL2 키보드 입력 ===" << std::endl;

    KeyboardInput keyboard;
    Player player;

    // 시뮬레이션: 키 입력
    std::cout << "\n--- 키 입력 시뮬레이션 ---" << std::endl;

    // 프레임 1: 오른쪽 키 누름
    std::cout << "\n[Frame 1]" << std::endl;
    keyboard.update();
    keyboard.handleKeyDown(Key::Right);
    keyboard.handleKeyDown(Key::LShift);

    std::cout << "Right key down: " << keyboard.isKeyDown(Key::Right) << std::endl;
    std::cout << "Right key pressed: " << keyboard.isKeyPressed(Key::Right) << std::endl;
    std::cout << "H-Axis: " << keyboard.getHorizontalAxis() << std::endl;

    player.handleInput(keyboard, 0.016f);
    std::cout << "Player position: (" << player.x << ", " << player.y << ")" << std::endl;

    // 프레임 2: 키 계속 누름
    std::cout << "\n[Frame 2]" << std::endl;
    keyboard.update();
    // 키 상태 유지 (시뮬레이션을 위해 다시 설정)
    keyboard.handleKeyDown(Key::Right);
    keyboard.handleKeyDown(Key::LShift);

    std::cout << "Right key down: " << keyboard.isKeyDown(Key::Right) << std::endl;
    std::cout << "Right key pressed: " << keyboard.isKeyPressed(Key::Right) << std::endl;

    player.handleInput(keyboard, 0.016f);
    std::cout << "Player position: (" << player.x << ", " << player.y << ")" << std::endl;

    // 프레임 3: Space 점프
    std::cout << "\n[Frame 3]" << std::endl;
    keyboard.update();
    keyboard.handleKeyDown(Key::Space);

    player.handleInput(keyboard, 0.016f);

    // 프레임 4: 키 떼기
    std::cout << "\n[Frame 4]" << std::endl;
    keyboard.update();
    keyboard.handleKeyUp(Key::Right);
    keyboard.handleKeyUp(Key::Space);

    std::cout << "Right key released: " << keyboard.isKeyReleased(Key::Right) << std::endl;

    std::cout << "\n=== SDL2 키보드 함수 ===" << std::endl;
    std::cout << "SDL_GetKeyboardState: 키보드 상태 배열" << std::endl;
    std::cout << "SDL_KEYDOWN: 키 누름 이벤트" << std::endl;
    std::cout << "SDL_KEYUP: 키 뗌 이벤트" << std::endl;
    std::cout << "event.key.keysym.scancode: 물리적 키 코드" << std::endl;
    std::cout << "event.key.keysym.sym: 논리적 키 코드 (SDLK_*)" << std::endl;
    std::cout << "event.key.repeat: 키 반복 여부" << std::endl;

    return 0;
}
