/**
 * Chapter 03 - 구조체
 *
 * 컴파일: g++ -o Structs Structs.cpp
 * 실행: ./Structs
 */
#include <iostream>
#include <string>

// 기본 구조체
struct Player {
    std::string name;
    int hp;
    int maxHp;
    float x, y;
};

// 멤버 함수가 있는 구조체
struct Enemy {
    std::string type;
    int hp;
    int damage;
    float x, y;

    void attack() {
        std::cout << type << "이(가) 공격! 데미지: " << damage << std::endl;
    }

    bool isDead() {
        return hp <= 0;
    }
};

// 중첩 구조체
struct Vector2 {
    float x, y;
};

struct GameObject {
    std::string name;
    Vector2 position;
    Vector2 velocity;
};

int main() {
    std::cout << "=== 기본 구조체 ===" << std::endl;

    // 초기화 방법 1: 멤버별 할당
    Player player1;
    player1.name = "용사";
    player1.hp = 100;
    player1.maxHp = 100;
    player1.x = 0;
    player1.y = 0;

    // 초기화 방법 2: 중괄호 초기화
    Player player2 = {"마법사", 80, 80, 10.0f, 20.0f};

    std::cout << player1.name << " HP: " << player1.hp << "/" << player1.maxHp << std::endl;
    std::cout << player2.name << " HP: " << player2.hp << "/" << player2.maxHp << std::endl;

    std::cout << "\n=== 구조체 포인터 ===" << std::endl;

    Player* pPlayer = &player1;
    std::cout << "포인터로 접근: " << pPlayer->name << std::endl;
    pPlayer->hp -= 30;
    std::cout << "데미지 후 HP: " << player1.hp << std::endl;

    std::cout << "\n=== 멤버 함수 ===" << std::endl;

    Enemy goblin = {"고블린", 50, 10, 100.0f, 100.0f};
    goblin.attack();
    goblin.hp = 0;
    std::cout << "고블린 사망 여부: " << (goblin.isDead() ? "예" : "아니오") << std::endl;

    std::cout << "\n=== 중첩 구조체 ===" << std::endl;

    GameObject obj;
    obj.name = "총알";
    obj.position = {100.0f, 200.0f};
    obj.velocity = {5.0f, 0.0f};

    std::cout << obj.name << " 위치: (" << obj.position.x << ", " << obj.position.y << ")" << std::endl;
    std::cout << "속도: (" << obj.velocity.x << ", " << obj.velocity.y << ")" << std::endl;

    return 0;
}
