/**
 * Chapter 07 - 상속
 *
 * 컴파일: g++ -o Inheritance Inheritance.cpp
 * 실행: ./Inheritance
 */
#include <iostream>
#include <string>

// 부모 클래스 (기본 클래스)
class Entity {
protected:
    std::string name;
    int hp;
    int maxHp;
    float x, y;

public:
    Entity(const std::string& n, int maxHealth)
        : name(n), hp(maxHealth), maxHp(maxHealth), x(0), y(0) {}

    virtual ~Entity() = default;  // 가상 소멸자

    virtual void update() {
        std::cout << name << " 업데이트" << std::endl;
    }

    void move(float dx, float dy) {
        x += dx;
        y += dy;
    }

    void takeDamage(int damage) {
        hp -= damage;
        if (hp < 0) hp = 0;
        std::cout << name << " HP: " << hp << "/" << maxHp << std::endl;
    }

    bool isAlive() const { return hp > 0; }
    std::string getName() const { return name; }
};

// 자식 클래스 - Player
class Player : public Entity {
private:
    int level;
    int exp;

public:
    Player(const std::string& n)
        : Entity(n, 100), level(1), exp(0) {}

    void update() override {
        std::cout << name << " (플레이어) 입력 처리 및 업데이트" << std::endl;
    }

    void attack() {
        std::cout << name << " 공격!" << std::endl;
    }

    void gainExp(int amount) {
        exp += amount;
        if (exp >= 100) {
            level++;
            exp -= 100;
            maxHp += 10;
            hp = maxHp;
            std::cout << name << " 레벨업! Lv." << level << std::endl;
        }
    }
};

// 자식 클래스 - Enemy
class Enemy : public Entity {
private:
    int damage;
    float detectionRange;

public:
    Enemy(const std::string& n, int maxHealth, int dmg)
        : Entity(n, maxHealth), damage(dmg), detectionRange(100.0f) {}

    void update() override {
        std::cout << name << " (적) AI 업데이트" << std::endl;
    }

    void attack(Entity& target) {
        std::cout << name << " → " << target.getName() << " 공격! (데미지: " << damage << ")" << std::endl;
        target.takeDamage(damage);
    }
};

// 자식 클래스 - NPC
class NPC : public Entity {
private:
    std::string dialogue;

public:
    NPC(const std::string& n, const std::string& dlg)
        : Entity(n, 999), dialogue(dlg) {}

    void update() override {
        // NPC는 특별한 업데이트 없음
    }

    void talk() {
        std::cout << name << ": \"" << dialogue << "\"" << std::endl;
    }
};

int main() {
    std::cout << "=== 상속 예제 ===" << std::endl;

    Player player("용사");
    Enemy goblin("고블린", 30, 5);
    NPC merchant("상인", "무엇을 도와드릴까요?");

    std::cout << "\n=== 각 클래스의 update() ===" << std::endl;
    player.update();
    goblin.update();
    merchant.update();

    std::cout << "\n=== 고유 메서드 ===" << std::endl;
    player.attack();
    goblin.attack(player);
    merchant.talk();

    std::cout << "\n=== 상속받은 메서드 ===" << std::endl;
    player.move(10, 5);
    std::cout << "플레이어 이동 완료" << std::endl;

    std::cout << "\n=== 다형성 (부모 포인터로 자식 다루기) ===" << std::endl;
    Entity* entities[] = {&player, &goblin, &merchant};

    for (Entity* e : entities) {
        e->update();  // 각자의 update() 호출 (가상 함수)
    }

    return 0;
}
