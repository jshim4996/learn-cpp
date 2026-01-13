/**
 * Chapter 14 - 열거형 클래스 (enum class)
 *
 * 컴파일: g++ -std=c++17 -o EnumClass EnumClass.cpp
 * 실행: ./EnumClass
 */
#include <iostream>
#include <string>
#include <map>

// 기존 enum (C 스타일) - 문제점 있음
enum OldColor {
    RED,    // 전역 스코프 오염
    GREEN,
    BLUE
};

// enum class (C++11) - 권장
enum class Color {
    Red,
    Green,
    Blue,
    Yellow
};

// 게임 상태
enum class GameState {
    MainMenu,
    Playing,
    Paused,
    GameOver,
    Loading
};

// 플레이어 상태
enum class PlayerState {
    Idle,
    Walking,
    Running,
    Jumping,
    Attacking,
    Dead
};

// 기본 타입 지정
enum class Direction : uint8_t {
    Up = 0,
    Down = 1,
    Left = 2,
    Right = 3
};

// 비트 플래그용
enum class ItemFlag : unsigned int {
    None        = 0,
    Stackable   = 1 << 0,  // 1
    Consumable  = 1 << 1,  // 2
    Equipable   = 1 << 2,  // 4
    QuestItem   = 1 << 3,  // 8
    Tradeable   = 1 << 4   // 16
};

// 비트 연산자 오버로딩
ItemFlag operator|(ItemFlag a, ItemFlag b) {
    return static_cast<ItemFlag>(
        static_cast<unsigned int>(a) | static_cast<unsigned int>(b)
    );
}

ItemFlag operator&(ItemFlag a, ItemFlag b) {
    return static_cast<ItemFlag>(
        static_cast<unsigned int>(a) & static_cast<unsigned int>(b)
    );
}

bool hasFlag(ItemFlag flags, ItemFlag flag) {
    return (flags & flag) == flag;
}

// enum to string 변환
std::string gameStateToString(GameState state) {
    switch (state) {
        case GameState::MainMenu: return "Main Menu";
        case GameState::Playing:  return "Playing";
        case GameState::Paused:   return "Paused";
        case GameState::GameOver: return "Game Over";
        case GameState::Loading:  return "Loading";
        default: return "Unknown";
    }
}

std::string playerStateToString(PlayerState state) {
    static const std::map<PlayerState, std::string> stateNames = {
        {PlayerState::Idle, "Idle"},
        {PlayerState::Walking, "Walking"},
        {PlayerState::Running, "Running"},
        {PlayerState::Jumping, "Jumping"},
        {PlayerState::Attacking, "Attacking"},
        {PlayerState::Dead, "Dead"}
    };

    auto it = stateNames.find(state);
    return (it != stateNames.end()) ? it->second : "Unknown";
}

int main() {
    std::cout << "=== enum class 기본 ===" << std::endl;

    // 기존 enum 문제점
    OldColor oldColor = RED;  // RED가 전역 스코프
    int num = GREEN;  // 암시적 int 변환 (위험)
    std::cout << "Old enum: RED = " << RED << std::endl;

    // enum class 사용
    Color color = Color::Red;
    // int num2 = Color::Red;  // 에러! 암시적 변환 안 됨
    int colorInt = static_cast<int>(Color::Red);  // 명시적 변환 필요

    std::cout << "enum class: Color::Red = " << colorInt << std::endl;

    std::cout << "\n=== 게임 상태 관리 ===" << std::endl;

    GameState currentState = GameState::MainMenu;
    std::cout << "Current state: " << gameStateToString(currentState) << std::endl;

    // 상태 전환
    currentState = GameState::Loading;
    std::cout << "After transition: " << gameStateToString(currentState) << std::endl;

    currentState = GameState::Playing;
    std::cout << "After transition: " << gameStateToString(currentState) << std::endl;

    std::cout << "\n=== switch와 enum class ===" << std::endl;

    PlayerState playerState = PlayerState::Running;

    switch (playerState) {
        case PlayerState::Idle:
            std::cout << "Player is standing still" << std::endl;
            break;
        case PlayerState::Walking:
            std::cout << "Player is walking" << std::endl;
            break;
        case PlayerState::Running:
            std::cout << "Player is running fast!" << std::endl;
            break;
        case PlayerState::Jumping:
            std::cout << "Player is in the air" << std::endl;
            break;
        case PlayerState::Attacking:
            std::cout << "Player is attacking!" << std::endl;
            break;
        case PlayerState::Dead:
            std::cout << "Player is dead..." << std::endl;
            break;
    }

    std::cout << "\n=== 기본 타입 지정 ===" << std::endl;

    Direction dir = Direction::Up;
    std::cout << "Direction size: " << sizeof(Direction) << " bytes" << std::endl;
    std::cout << "Direction::Up = " << static_cast<int>(dir) << std::endl;

    // 방향 전환 로직
    dir = Direction::Right;
    int dx = 0, dy = 0;
    switch (dir) {
        case Direction::Up:    dy = -1; break;
        case Direction::Down:  dy = 1;  break;
        case Direction::Left:  dx = -1; break;
        case Direction::Right: dx = 1;  break;
    }
    std::cout << "Movement delta: (" << dx << ", " << dy << ")" << std::endl;

    std::cout << "\n=== 비트 플래그 ===" << std::endl;

    // 아이템 속성 조합
    ItemFlag potionFlags = ItemFlag::Stackable | ItemFlag::Consumable | ItemFlag::Tradeable;
    ItemFlag swordFlags = ItemFlag::Equipable | ItemFlag::Tradeable;
    ItemFlag questKeyFlags = ItemFlag::QuestItem;

    std::cout << "Potion flags:" << std::endl;
    std::cout << "  Stackable: " << (hasFlag(potionFlags, ItemFlag::Stackable) ? "yes" : "no") << std::endl;
    std::cout << "  Consumable: " << (hasFlag(potionFlags, ItemFlag::Consumable) ? "yes" : "no") << std::endl;
    std::cout << "  Equipable: " << (hasFlag(potionFlags, ItemFlag::Equipable) ? "yes" : "no") << std::endl;

    std::cout << "\nQuest key flags:" << std::endl;
    std::cout << "  Tradeable: " << (hasFlag(questKeyFlags, ItemFlag::Tradeable) ? "yes" : "no") << std::endl;
    std::cout << "  QuestItem: " << (hasFlag(questKeyFlags, ItemFlag::QuestItem) ? "yes" : "no") << std::endl;

    std::cout << "\n=== enum class 장점 ===" << std::endl;
    std::cout << "- 타입 안전성 (암시적 int 변환 안 됨)" << std::endl;
    std::cout << "- 스코프 격리 (이름 충돌 방지)" << std::endl;
    std::cout << "- 기본 타입 지정 가능" << std::endl;
    std::cout << "- 전방 선언 가능" << std::endl;

    return 0;
}
