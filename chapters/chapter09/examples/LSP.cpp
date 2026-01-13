/**
 * Chapter 09 - LSP (Liskov Substitution Principle)
 * 리스코프 치환 원칙: 자식 클래스는 부모 클래스를 대체할 수 있어야 한다
 *
 * 컴파일: g++ -o LSP LSP.cpp
 * 실행: ./LSP
 */
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>

// ❌ 나쁜 예: LSP 위반 - 정사각형은 직사각형이 아니다 (수학적으로는 맞지만 행동이 다름)
class BadRectangle {
protected:
    int width, height;

public:
    BadRectangle(int w, int h) : width(w), height(h) {}

    virtual void setWidth(int w) { width = w; }
    virtual void setHeight(int h) { height = h; }

    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getArea() const { return width * height; }
};

class BadSquare : public BadRectangle {
public:
    BadSquare(int size) : BadRectangle(size, size) {}

    // LSP 위반! 부모의 기대를 깨뜨림
    void setWidth(int w) override {
        width = w;
        height = w;  // 정사각형이니까 높이도 변경
    }

    void setHeight(int h) override {
        width = h;   // 정사각형이니까 너비도 변경
        height = h;
    }
};

// 이 함수는 Rectangle의 행동을 기대함
void testRectangle(BadRectangle& rect) {
    rect.setWidth(5);
    rect.setHeight(10);
    // Rectangle이면 면적이 50이어야 함
    std::cout << "Expected: 50, Got: " << rect.getArea() << std::endl;
}

// ✅ 좋은 예: LSP 준수 - 게임 캐릭터 예제

// 기본 캐릭터 인터페이스
class Character {
protected:
    std::string name;
    int hp;
    int maxHp;

public:
    Character(const std::string& n, int health)
        : name(n), hp(health), maxHp(health) {}
    virtual ~Character() = default;

    virtual void attack() = 0;
    virtual void takeDamage(int damage) {
        hp -= damage;
        if (hp < 0) hp = 0;
        std::cout << name << " took " << damage << " damage. HP: " << hp << "/" << maxHp << std::endl;
    }

    virtual void heal(int amount) {
        hp += amount;
        if (hp > maxHp) hp = maxHp;
        std::cout << name << " healed " << amount << ". HP: " << hp << "/" << maxHp << std::endl;
    }

    bool isAlive() const { return hp > 0; }
    std::string getName() const { return name; }
};

// 전사 - 기본 행동 유지
class Warrior : public Character {
public:
    Warrior(const std::string& n) : Character(n, 150) {}

    void attack() override {
        std::cout << name << " swings sword!" << std::endl;
    }
};

// 마법사 - 기본 행동 유지
class Mage : public Character {
public:
    Mage(const std::string& n) : Character(n, 80) {}

    void attack() override {
        std::cout << name << " casts fireball!" << std::endl;
    }
};

// 힐러 - 기본 행동 유지 + 추가 기능
class Healer : public Character {
public:
    Healer(const std::string& n) : Character(n, 100) {}

    void attack() override {
        std::cout << name << " attacks with staff!" << std::endl;
    }

    // 추가 기능 - 다른 캐릭터 치료
    void healOther(Character& target, int amount) {
        std::cout << name << " heals " << target.getName() << std::endl;
        target.heal(amount);
    }
};

// ❌ 나쁜 예: LSP 위반하는 캐릭터
class Zombie : public Character {
public:
    Zombie(const std::string& n) : Character(n, 100) {}

    void attack() override {
        std::cout << name << " bites!" << std::endl;
    }

    // LSP 위반! 힐이 독이 되버림
    void heal(int amount) override {
        hp -= amount;  // 좀비는 힐을 받으면 데미지!
        std::cout << name << " is hurt by healing! HP: " << hp << "/" << maxHp << std::endl;
    }
};

// 이 함수는 모든 Character가 동일하게 행동할 것을 기대
void healParty(std::vector<Character*>& party, int amount) {
    std::cout << "\n--- Healing party for " << amount << " HP ---" << std::endl;
    for (auto* member : party) {
        member->heal(amount);  // Zombie가 있으면 예상치 못한 결과!
    }
}

int main() {
    std::cout << "=== LSP (리스코프 치환 원칙) ===" << std::endl;

    std::cout << "\n--- 나쁜 예: Rectangle/Square ---" << std::endl;
    BadRectangle rect(5, 10);
    BadSquare square(5);

    std::cout << "Rectangle: ";
    testRectangle(rect);

    std::cout << "Square (LSP 위반): ";
    testRectangle(square);  // 예상과 다른 결과!

    std::cout << "\n--- 좋은 예: Character 계층 ---" << std::endl;
    Warrior warrior("Knight");
    Mage mage("Wizard");
    Healer healer("Priest");

    std::vector<Character*> goodParty = {&warrior, &mage, &healer};

    // 모든 캐릭터가 예상대로 행동
    for (auto* member : goodParty) {
        member->attack();
        member->takeDamage(20);
    }

    healParty(goodParty, 30);

    std::cout << "\n--- LSP 위반 예: Zombie 포함 ---" << std::endl;
    Zombie zombie("Undead");
    std::vector<Character*> badParty = {&warrior, &zombie};

    healParty(badParty, 30);  // Zombie는 힐에 데미지를 받음!

    std::cout << "\n=== LSP의 핵심 ===" << std::endl;
    std::cout << "- 자식은 부모의 계약을 지켜야 함" << std::endl;
    std::cout << "- 예상치 못한 동작 금지" << std::endl;
    std::cout << "- 다형성이 안전하게 동작해야 함" << std::endl;

    return 0;
}
