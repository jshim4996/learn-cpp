/**
 * Chapter 07 - 다형성
 *
 * 컴파일: g++ -o Polymorphism Polymorphism.cpp
 * 실행: ./Polymorphism
 */
#include <iostream>
#include <string>
#include <vector>
#include <memory>

// 추상 기본 클래스
class Weapon {
protected:
    std::string name;
    int damage;

public:
    Weapon(const std::string& n, int d) : name(n), damage(d) {}
    virtual ~Weapon() = default;

    // 순수 가상 함수 - 자식에서 반드시 구현
    virtual void attack() = 0;

    // 일반 가상 함수 - 오버라이드 선택적
    virtual void showInfo() {
        std::cout << name << " (데미지: " << damage << ")" << std::endl;
    }

    std::string getName() const { return name; }
    int getDamage() const { return damage; }
};

// 자식 클래스들
class Sword : public Weapon {
public:
    Sword() : Weapon("검", 20) {}

    void attack() override {
        std::cout << "검으로 베기! 데미지: " << damage << std::endl;
    }
};

class Bow : public Weapon {
private:
    int arrowCount;

public:
    Bow() : Weapon("활", 15), arrowCount(30) {}

    void attack() override {
        if (arrowCount > 0) {
            arrowCount--;
            std::cout << "화살 발사! 데미지: " << damage << " (남은 화살: " << arrowCount << ")" << std::endl;
        } else {
            std::cout << "화살이 없습니다!" << std::endl;
        }
    }

    void showInfo() override {
        Weapon::showInfo();  // 부모 메서드 호출
        std::cout << "  화살: " << arrowCount << std::endl;
    }
};

class Staff : public Weapon {
private:
    int mana;
    int maxMana;

public:
    Staff() : Weapon("지팡이", 30), mana(100), maxMana(100) {}

    void attack() override {
        if (mana >= 10) {
            mana -= 10;
            std::cout << "마법 발사! 데미지: " << damage << " (마나: " << mana << "/" << maxMana << ")" << std::endl;
        } else {
            std::cout << "마나가 부족합니다!" << std::endl;
        }
    }

    void showInfo() override {
        Weapon::showInfo();
        std::cout << "  마나: " << mana << "/" << maxMana << std::endl;
    }
};

// 플레이어 클래스
class Player {
    std::string name;
    Weapon* currentWeapon;

public:
    Player(const std::string& n) : name(n), currentWeapon(nullptr) {}

    void equip(Weapon* weapon) {
        currentWeapon = weapon;
        std::cout << name << "이(가) " << weapon->getName() << "을(를) 장착했습니다." << std::endl;
    }

    void attack() {
        if (currentWeapon) {
            std::cout << name << " → ";
            currentWeapon->attack();  // 다형성! 실제 타입의 attack() 호출
        } else {
            std::cout << name << " 맨손 공격!" << std::endl;
        }
    }
};

int main() {
    std::cout << "=== 다형성 예제 ===" << std::endl;

    Sword sword;
    Bow bow;
    Staff staff;

    std::cout << "\n=== 무기 정보 ===" << std::endl;
    sword.showInfo();
    bow.showInfo();
    staff.showInfo();

    std::cout << "\n=== 플레이어 무기 교체 및 공격 ===" << std::endl;

    Player player("용사");

    player.equip(&sword);
    player.attack();

    player.equip(&bow);
    player.attack();
    player.attack();

    player.equip(&staff);
    player.attack();

    std::cout << "\n=== 부모 포인터 배열로 관리 ===" << std::endl;

    std::vector<std::unique_ptr<Weapon>> weapons;
    weapons.push_back(std::make_unique<Sword>());
    weapons.push_back(std::make_unique<Bow>());
    weapons.push_back(std::make_unique<Staff>());

    std::cout << "모든 무기 공격:" << std::endl;
    for (auto& weapon : weapons) {
        weapon->attack();  // 각자의 attack() 호출
    }

    return 0;
}
