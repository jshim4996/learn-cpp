/**
 * Chapter 05 - 예외 던지기
 *
 * 컴파일: g++ -o ThrowException ThrowException.cpp
 * 실행: ./ThrowException
 */
#include <iostream>
#include <stdexcept>
#include <string>

// 사용자 정의 예외 클래스
class GameException : public std::exception {
    std::string message;
public:
    GameException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

class PlayerDeadException : public GameException {
public:
    PlayerDeadException() : GameException("플레이어가 사망했습니다!") {}
};

// 예외를 던지는 함수
int divide(int a, int b) {
    if (b == 0) {
        throw std::invalid_argument("0으로 나눌 수 없습니다");
    }
    return a / b;
}

// noexcept: 이 함수는 예외를 던지지 않음을 보장
int safeAdd(int a, int b) noexcept {
    return a + b;
}

// 게임 예시: 플레이어 클래스
class Player {
    int hp;
    int maxHp;

public:
    Player(int maxHp) : hp(maxHp), maxHp(maxHp) {}

    void takeDamage(int damage) {
        if (damage < 0) {
            throw std::invalid_argument("데미지는 음수가 될 수 없습니다");
        }

        hp -= damage;
        std::cout << "데미지 " << damage << " → HP: " << hp << "/" << maxHp << std::endl;

        if (hp <= 0) {
            hp = 0;
            throw PlayerDeadException();
        }
    }

    void heal(int amount) {
        if (hp <= 0) {
            throw GameException("사망한 플레이어는 회복할 수 없습니다");
        }

        hp = std::min(hp + amount, maxHp);
        std::cout << "회복 " << amount << " → HP: " << hp << "/" << maxHp << std::endl;
    }

    bool isAlive() const noexcept { return hp > 0; }
};

int main() {
    std::cout << "=== throw로 예외 던지기 ===" << std::endl;

    try {
        int result = divide(10, 2);
        std::cout << "10 / 2 = " << result << std::endl;

        result = divide(10, 0);  // 예외 발생
        std::cout << "이 줄은 실행되지 않음" << std::endl;

    } catch (const std::invalid_argument& e) {
        std::cout << "예외 처리: " << e.what() << std::endl;
    }

    std::cout << "\n=== 사용자 정의 예외 ===" << std::endl;

    Player player(100);

    try {
        player.takeDamage(30);
        player.heal(20);
        player.takeDamage(50);
        player.takeDamage(50);  // 사망

    } catch (const PlayerDeadException& e) {
        std::cout << "게임 오버: " << e.what() << std::endl;
    } catch (const GameException& e) {
        std::cout << "게임 예외: " << e.what() << std::endl;
    }

    std::cout << "\n=== 예외 다시 던지기 ===" << std::endl;

    auto wrapperFunction = []() {
        try {
            throw std::runtime_error("원본 에러");
        } catch (const std::exception& e) {
            std::cout << "내부에서 처리: " << e.what() << std::endl;
            throw;  // 다시 던지기
        }
    };

    try {
        wrapperFunction();
    } catch (const std::exception& e) {
        std::cout << "외부에서 처리: " << e.what() << std::endl;
    }

    return 0;
}
