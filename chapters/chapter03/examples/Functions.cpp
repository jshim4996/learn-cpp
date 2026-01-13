/**
 * Chapter 03 - 함수
 *
 * 컴파일: g++ -o Functions Functions.cpp
 * 실행: ./Functions
 */
#include <iostream>

// 기본 함수
int add(int a, int b) {
    return a + b;
}

// void 함수
void greet(const std::string& name) {
    std::cout << "안녕하세요, " << name << "님!" << std::endl;
}

// 값에 의한 전달 (복사)
void modifyByValue(int x) {
    x = 100;
    std::cout << "함수 내부 x: " << x << std::endl;
}

// 포인터에 의한 전달
void modifyByPointer(int* x) {
    *x = 100;
    std::cout << "함수 내부 *x: " << *x << std::endl;
}

// 레퍼런스에 의한 전달
void modifyByReference(int& x) {
    x = 100;
    std::cout << "함수 내부 x: " << x << std::endl;
}

// 게임에서 활용: 데미지 계산
int calculateDamage(int baseDamage, float multiplier, bool isCritical) {
    int damage = static_cast<int>(baseDamage * multiplier);
    if (isCritical) {
        damage *= 2;
    }
    return damage;
}

// 기본 매개변수
void attack(int damage = 10) {
    std::cout << "공격! 데미지: " << damage << std::endl;
}

int main() {
    std::cout << "=== 기본 함수 ===" << std::endl;
    std::cout << "add(3, 5) = " << add(3, 5) << std::endl;
    greet("플레이어");

    std::cout << "\n=== 값 전달 방식 비교 ===" << std::endl;

    int num = 42;

    std::cout << "원본 num: " << num << std::endl;

    std::cout << "\n값에 의한 전달:" << std::endl;
    modifyByValue(num);
    std::cout << "호출 후 num: " << num << " (변경 안 됨)" << std::endl;

    std::cout << "\n포인터에 의한 전달:" << std::endl;
    modifyByPointer(&num);
    std::cout << "호출 후 num: " << num << " (변경됨)" << std::endl;

    num = 42;  // 리셋
    std::cout << "\n레퍼런스에 의한 전달:" << std::endl;
    modifyByReference(num);
    std::cout << "호출 후 num: " << num << " (변경됨)" << std::endl;

    std::cout << "\n=== 게임에서 활용 ===" << std::endl;
    int damage = calculateDamage(50, 1.5f, true);
    std::cout << "크리티컬 데미지: " << damage << std::endl;

    std::cout << "\n=== 기본 매개변수 ===" << std::endl;
    attack();      // 기본값 사용
    attack(25);    // 값 지정

    return 0;
}
