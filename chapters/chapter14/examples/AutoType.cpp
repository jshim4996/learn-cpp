/**
 * Chapter 14 - 형식 연역 (auto)
 *
 * 컴파일: g++ -std=c++17 -o AutoType AutoType.cpp
 * 실행: ./AutoType
 */
#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <typeinfo>

// 리턴 타입 추론 함수 (C++14)
auto add(int a, int b) {
    return a + b;
}

auto getPlayerInfo() {
    return std::make_pair(std::string("Hero"), 100);
}

// 후행 리턴 타입 (C++11)
auto multiply(int a, double b) -> double {
    return a * b;
}

// 템플릿 + auto
template<typename T, typename U>
auto combine(T a, U b) -> decltype(a + b) {
    return a + b;
}

int main() {
    std::cout << "=== auto 기본 ===" << std::endl;

    // 기본 타입
    auto number = 42;       // int
    auto decimal = 3.14;    // double
    auto character = 'A';   // char
    auto flag = true;       // bool

    std::cout << "number: " << number << " (int)" << std::endl;
    std::cout << "decimal: " << decimal << " (double)" << std::endl;
    std::cout << "character: " << character << " (char)" << std::endl;
    std::cout << "flag: " << flag << " (bool)" << std::endl;

    // 문자열은 주의!
    auto str1 = "Hello";                    // const char*
    auto str2 = std::string("Hello");       // std::string
    std::cout << "\n\"Hello\" is const char*" << std::endl;
    std::cout << "std::string(\"Hello\") is std::string" << std::endl;

    std::cout << "\n=== 컨테이너와 auto ===" << std::endl;

    std::vector<int> scores = {100, 85, 92, 78, 95};
    std::map<std::string, int> inventory = {{"Sword", 1}, {"Potion", 5}};

    // 반복자 타입이 길 때 유용
    // std::vector<int>::iterator it = scores.begin();  // 기존 방식
    auto it = scores.begin();  // auto 사용

    // 범위 기반 for에서 auto
    std::cout << "Scores: ";
    for (auto score : scores) {           // 값 복사
        std::cout << score << " ";
    }
    std::cout << std::endl;

    std::cout << "Inventory:" << std::endl;
    for (const auto& [item, count] : inventory) {   // 참조 (구조적 바인딩)
        std::cout << "  " << item << ": " << count << std::endl;
    }

    std::cout << "\n=== auto& vs auto vs const auto& ===" << std::endl;

    int value = 10;

    auto copy = value;          // int (복사)
    auto& ref = value;          // int& (참조)
    const auto& constRef = value;  // const int& (상수 참조)

    ref = 20;
    std::cout << "After ref = 20: value = " << value << std::endl;

    // constRef = 30;  // 에러! 상수 참조

    // 포인터
    int* ptr = &value;
    auto autoPtr = ptr;         // int*
    auto* explicitPtr = ptr;    // int* (명시적)

    std::cout << "\n=== 함수 리턴 타입 auto ===" << std::endl;

    auto sum = add(10, 20);
    std::cout << "add(10, 20) = " << sum << std::endl;

    auto [name, hp] = getPlayerInfo();
    std::cout << "Player: " << name << ", HP: " << hp << std::endl;

    auto product = multiply(5, 3.5);
    std::cout << "multiply(5, 3.5) = " << product << std::endl;

    auto combined = combine(10, 3.5);
    std::cout << "combine(10, 3.5) = " << combined << std::endl;

    std::cout << "\n=== decltype ===" << std::endl;

    int x = 10;
    decltype(x) y = 20;  // y는 int 타입

    std::vector<int> vec;
    decltype(vec)::value_type z = 30;  // z는 int 타입

    std::cout << "x: " << x << ", y: " << y << ", z: " << z << std::endl;

    // 표현식 타입 알아내기
    auto result = 10 + 3.14;
    std::cout << "10 + 3.14 type: " << typeid(result).name() << std::endl;

    std::cout << "\n=== 게임에서 활용 ===" << std::endl;

    // 복잡한 타입 간소화
    std::map<int, std::vector<std::string>> levelEnemies;
    levelEnemies[1] = {"Slime", "Goblin"};
    levelEnemies[2] = {"Orc", "Troll"};

    // 기존: std::map<int, std::vector<std::string>>::iterator
    for (auto& [level, enemies] : levelEnemies) {
        std::cout << "Level " << level << " enemies: ";
        for (const auto& enemy : enemies) {
            std::cout << enemy << " ";
        }
        std::cout << std::endl;
    }

    // 람다와 auto
    auto calculateDamage = [](auto baseDamage, auto multiplier) {
        return baseDamage * multiplier;
    };

    std::cout << "Damage (int): " << calculateDamage(100, 2) << std::endl;
    std::cout << "Damage (float): " << calculateDamage(100.0f, 1.5f) << std::endl;

    std::cout << "\n=== auto 사용 가이드 ===" << std::endl;
    std::cout << "- 반복자 등 긴 타입에 사용" << std::endl;
    std::cout << "- 람다 표현식 저장 시 필수" << std::endl;
    std::cout << "- 구조적 바인딩과 함께 사용" << std::endl;
    std::cout << "- 타입이 명확할 때만 사용 (가독성)" << std::endl;

    return 0;
}
