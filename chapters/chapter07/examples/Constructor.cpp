/**
 * Chapter 07 - 생성자/소멸자
 *
 * 컴파일: g++ -o Constructor Constructor.cpp
 * 실행: ./Constructor
 */
#include <iostream>
#include <string>

class GameObject {
private:
    std::string name;
    int* data;  // 동적 할당 예시

public:
    // 기본 생성자
    GameObject() : name("Unknown"), data(nullptr) {
        std::cout << "기본 생성자: " << name << std::endl;
        data = new int[10];
    }

    // 매개변수 생성자
    GameObject(const std::string& n) : name(n), data(nullptr) {
        std::cout << "매개변수 생성자: " << name << std::endl;
        data = new int[10];
    }

    // 복사 생성자
    GameObject(const GameObject& other) : name(other.name + "_복사"), data(nullptr) {
        std::cout << "복사 생성자: " << name << std::endl;
        data = new int[10];
        for (int i = 0; i < 10; i++) {
            data[i] = other.data[i];
        }
    }

    // 이동 생성자 (C++11)
    GameObject(GameObject&& other) noexcept : name(std::move(other.name)), data(other.data) {
        std::cout << "이동 생성자: " << name << std::endl;
        other.data = nullptr;
    }

    // 소멸자
    ~GameObject() {
        std::cout << "소멸자: " << name << std::endl;
        delete[] data;
    }

    // 복사 대입 연산자
    GameObject& operator=(const GameObject& other) {
        std::cout << "복사 대입: " << name << " = " << other.name << std::endl;
        if (this != &other) {
            name = other.name + "_대입";
            delete[] data;
            data = new int[10];
            for (int i = 0; i < 10; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    std::string getName() const { return name; }
};

// 위임 생성자 예제
class Player {
    std::string name;
    int hp, maxHp;
    int level;

public:
    // 주 생성자
    Player(const std::string& n, int health, int lv)
        : name(n), hp(health), maxHp(health), level(lv) {
        std::cout << "Player 생성: " << name << std::endl;
    }

    // 위임 생성자 - 다른 생성자 호출
    Player(const std::string& n) : Player(n, 100, 1) {}

    // 기본 생성자 - 위임
    Player() : Player("Player", 100, 1) {}

    void print() const {
        std::cout << name << " Lv." << level << " HP:" << hp << "/" << maxHp << std::endl;
    }
};

int main() {
    std::cout << "=== 생성자 종류 ===" << std::endl;
    {
        GameObject obj1;                        // 기본 생성자
        GameObject obj2("적");                  // 매개변수 생성자
        GameObject obj3 = obj2;                 // 복사 생성자
        GameObject obj4 = std::move(obj1);      // 이동 생성자
    }
    std::cout << "스코프 종료 (소멸자 호출)\n" << std::endl;

    std::cout << "=== 위임 생성자 ===" << std::endl;
    Player p1;
    Player p2("용사");
    Player p3("마법사", 80, 5);

    p1.print();
    p2.print();
    p3.print();

    std::cout << "\n=== 초기화 리스트 vs 대입 ===" << std::endl;
    std::cout << "초기화 리스트가 더 효율적 (직접 초기화)" << std::endl;
    std::cout << "대입은 기본 초기화 후 값 변경" << std::endl;

    return 0;
}
