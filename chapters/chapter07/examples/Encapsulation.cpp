/**
 * Chapter 07 - 캡슐화
 *
 * 컴파일: g++ -o Encapsulation Encapsulation.cpp
 * 실행: ./Encapsulation
 */
#include <iostream>
#include <string>

class Player {
private:
    // private: 외부에서 접근 불가
    std::string name;
    int hp;
    int maxHp;
    int level;
    int exp;

public:
    // public: 외부에서 접근 가능

    // 생성자
    Player(const std::string& n, int maxHealth)
        : name(n), hp(maxHealth), maxHp(maxHealth), level(1), exp(0) {}

    // Getter (읽기)
    std::string getName() const { return name; }
    int getHp() const { return hp; }
    int getMaxHp() const { return maxHp; }
    int getLevel() const { return level; }

    // Setter (쓰기) - 유효성 검사 포함
    void setName(const std::string& n) {
        if (!n.empty()) {
            name = n;
        }
    }

    // 비즈니스 로직
    void takeDamage(int damage) {
        if (damage < 0) return;  // 음수 데미지 무시

        hp -= damage;
        if (hp < 0) hp = 0;

        std::cout << name << " 데미지 " << damage << " → HP: " << hp << "/" << maxHp << std::endl;
    }

    void heal(int amount) {
        if (amount < 0) return;
        if (hp <= 0) {
            std::cout << "사망 상태에서는 회복 불가" << std::endl;
            return;
        }

        hp += amount;
        if (hp > maxHp) hp = maxHp;

        std::cout << name << " 회복 " << amount << " → HP: " << hp << "/" << maxHp << std::endl;
    }

    void gainExp(int amount) {
        exp += amount;
        std::cout << "경험치 +" << amount << " (현재: " << exp << ")" << std::endl;

        // 레벨업 체크
        while (exp >= level * 100) {
            exp -= level * 100;
            level++;
            maxHp += 10;
            hp = maxHp;  // 레벨업 시 체력 회복
            std::cout << "레벨업! Lv." << level << " (최대 HP: " << maxHp << ")" << std::endl;
        }
    }

    bool isAlive() const {
        return hp > 0;
    }

    void printStatus() const {
        std::cout << "=== " << name << " (Lv." << level << ") ===" << std::endl;
        std::cout << "HP: " << hp << "/" << maxHp << std::endl;
        std::cout << "EXP: " << exp << "/" << (level * 100) << std::endl;
    }
};

int main() {
    std::cout << "=== 캡슐화된 Player 클래스 ===" << std::endl;

    Player player("용사", 100);
    player.printStatus();

    std::cout << "\n=== 메서드를 통한 상태 변경 ===" << std::endl;

    player.takeDamage(30);
    player.heal(20);

    // player.hp = 9999;  // 에러! private 접근 불가

    std::cout << "\n=== Getter 사용 ===" << std::endl;
    std::cout << "이름: " << player.getName() << std::endl;
    std::cout << "HP: " << player.getHp() << std::endl;

    std::cout << "\n=== 레벨업 시스템 ===" << std::endl;
    player.gainExp(80);
    player.gainExp(50);  // 레벨업!

    player.printStatus();

    return 0;
}
