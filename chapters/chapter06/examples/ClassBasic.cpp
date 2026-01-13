/**
 * Chapter 06 - 클래스 기본
 *
 * 컴파일: g++ -o ClassBasic ClassBasic.cpp
 * 실행: ./ClassBasic
 */
#include <iostream>
#include <string>

// 기본 클래스 정의
class Player {
public:
    // 멤버 변수
    std::string name;
    int hp;
    int maxHp;
    float x, y;

    // 멤버 함수
    void move(float dx, float dy) {
        x += dx;
        y += dy;
        std::cout << name << " 이동 → (" << x << ", " << y << ")" << std::endl;
    }

    void takeDamage(int damage) {
        hp -= damage;
        if (hp < 0) hp = 0;
        std::cout << name << " 데미지! HP: " << hp << "/" << maxHp << std::endl;
    }

    void heal(int amount) {
        hp += amount;
        if (hp > maxHp) hp = maxHp;
        std::cout << name << " 회복! HP: " << hp << "/" << maxHp << std::endl;
    }

    void printStatus() {
        std::cout << "=== " << name << " ===" << std::endl;
        std::cout << "HP: " << hp << "/" << maxHp << std::endl;
        std::cout << "위치: (" << x << ", " << y << ")" << std::endl;
    }
};

// 게임 아이템 클래스
class Item {
public:
    std::string name;
    int value;
    std::string type;  // "weapon", "potion", etc.

    void use() {
        std::cout << name << " 사용! (효과: " << value << ")" << std::endl;
    }
};

int main() {
    std::cout << "=== 클래스 인스턴스 생성 ===" << std::endl;

    // 객체 생성 및 초기화
    Player player;
    player.name = "용사";
    player.hp = 100;
    player.maxHp = 100;
    player.x = 0;
    player.y = 0;

    player.printStatus();

    std::cout << "\n=== 멤버 함수 호출 ===" << std::endl;

    player.move(10, 5);
    player.takeDamage(30);
    player.heal(15);

    std::cout << "\n=== 여러 객체 생성 ===" << std::endl;

    Player enemy;
    enemy.name = "고블린";
    enemy.hp = 50;
    enemy.maxHp = 50;
    enemy.x = 100;
    enemy.y = 100;

    player.printStatus();
    enemy.printStatus();

    std::cout << "\n=== 아이템 클래스 ===" << std::endl;

    Item potion;
    potion.name = "빨간 물약";
    potion.value = 30;
    potion.type = "potion";

    potion.use();

    return 0;
}
