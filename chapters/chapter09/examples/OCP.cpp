/**
 * Chapter 09 - OCP (Open/Closed Principle)
 * 개방-폐쇄 원칙: 확장에는 열려있고, 수정에는 닫혀있어야 한다
 *
 * 컴파일: g++ -o OCP OCP.cpp
 * 실행: ./OCP
 */
#include <iostream>
#include <string>
#include <vector>
#include <memory>

// ❌ 나쁜 예: 새 타입 추가 시 기존 코드 수정 필요
class BadDamageCalculator {
public:
    int calculate(const std::string& attackType, int baseDamage) {
        // 새로운 공격 타입 추가할 때마다 이 함수를 수정해야 함!
        if (attackType == "normal") {
            return baseDamage;
        } else if (attackType == "fire") {
            return baseDamage * 1.5;
        } else if (attackType == "ice") {
            return baseDamage * 1.2;
        }
        // 새 타입 추가 시 여기에 else if 추가...
        return baseDamage;
    }
};

// ✅ 좋은 예: 확장 가능한 설계

// 추상 기본 클래스 (인터페이스)
class Attack {
public:
    virtual ~Attack() = default;
    virtual int calculateDamage(int baseDamage) const = 0;
    virtual std::string getName() const = 0;
};

// 기본 공격
class NormalAttack : public Attack {
public:
    int calculateDamage(int baseDamage) const override {
        return baseDamage;
    }
    std::string getName() const override { return "Normal"; }
};

// 화염 공격
class FireAttack : public Attack {
public:
    int calculateDamage(int baseDamage) const override {
        return static_cast<int>(baseDamage * 1.5);
    }
    std::string getName() const override { return "Fire"; }
};

// 얼음 공격
class IceAttack : public Attack {
    float slowMultiplier;
public:
    IceAttack(float slow = 0.5f) : slowMultiplier(slow) {}

    int calculateDamage(int baseDamage) const override {
        return static_cast<int>(baseDamage * 1.2);
    }
    std::string getName() const override { return "Ice"; }
};

// 새로운 공격 타입 추가 - 기존 코드 수정 없이 확장!
class LightningAttack : public Attack {
public:
    int calculateDamage(int baseDamage) const override {
        return static_cast<int>(baseDamage * 1.8);
    }
    std::string getName() const override { return "Lightning"; }
};

class PoisonAttack : public Attack {
    int dotDamage;
public:
    PoisonAttack(int dot = 5) : dotDamage(dot) {}

    int calculateDamage(int baseDamage) const override {
        return baseDamage + dotDamage * 3;  // 독 데미지 추가
    }
    std::string getName() const override { return "Poison"; }
};

// 데미지 계산기 - Attack 인터페이스만 알면 됨
class DamageCalculator {
public:
    void performAttack(const Attack& attack, int baseDamage) {
        int damage = attack.calculateDamage(baseDamage);
        std::cout << attack.getName() << " Attack: " << damage << " damage" << std::endl;
    }
};

int main() {
    std::cout << "=== OCP (개방-폐쇄 원칙) ===" << std::endl;

    std::cout << "\n--- 나쁜 예: 타입별 분기 ---" << std::endl;
    BadDamageCalculator badCalc;
    std::cout << "Normal: " << badCalc.calculate("normal", 100) << std::endl;
    std::cout << "Fire: " << badCalc.calculate("fire", 100) << std::endl;
    std::cout << "Ice: " << badCalc.calculate("ice", 100) << std::endl;

    std::cout << "\n--- 좋은 예: 다형성 활용 ---" << std::endl;
    DamageCalculator calculator;

    // 다양한 공격 타입
    std::vector<std::unique_ptr<Attack>> attacks;
    attacks.push_back(std::make_unique<NormalAttack>());
    attacks.push_back(std::make_unique<FireAttack>());
    attacks.push_back(std::make_unique<IceAttack>());
    attacks.push_back(std::make_unique<LightningAttack>());  // 새로 추가된 타입
    attacks.push_back(std::make_unique<PoisonAttack>(10));   // 새로 추가된 타입

    int baseDamage = 100;
    for (const auto& attack : attacks) {
        calculator.performAttack(*attack, baseDamage);
    }

    std::cout << "\n=== OCP의 장점 ===" << std::endl;
    std::cout << "- 새 기능 추가 시 기존 코드 수정 불필요" << std::endl;
    std::cout << "- 버그 발생 위험 감소" << std::endl;
    std::cout << "- 테스트된 코드 유지" << std::endl;
    std::cout << "- 플러그인 시스템 구현 가능" << std::endl;

    return 0;
}
