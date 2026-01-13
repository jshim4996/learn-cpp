/**
 * Chapter 16 - 폴드 표현식 (C++17)
 *
 * 컴파일: g++ -std=c++17 -o FoldExpression FoldExpression.cpp
 * 실행: ./FoldExpression
 */
#include <iostream>
#include <string>
#include <vector>

// 가변 인자 템플릿 + 폴드 표현식

// 합계 (단항 우측 폴드)
template<typename... Args>
auto sum(Args... args) {
    return (args + ...);  // ((a1 + a2) + a3) + ...
}

// 모두 출력 (단항 좌측 폴드 with comma)
template<typename... Args>
void printAll(Args... args) {
    (std::cout << ... << args) << std::endl;  // ((cout << a1) << a2) << ...
}

// 줄바꿈 구분자로 출력
template<typename... Args>
void printLines(Args... args) {
    ((std::cout << args << '\n'), ...);
}

// 곱셈
template<typename... Args>
auto product(Args... args) {
    return (args * ...);
}

// 논리 AND
template<typename... Args>
bool allTrue(Args... args) {
    return (args && ...);
}

// 논리 OR
template<typename... Args>
bool anyTrue(Args... args) {
    return (args || ...);
}

// 최댓값 (이진 폴드 응용)
template<typename T>
T maxOf(T value) {
    return value;
}

template<typename T, typename... Args>
T maxOf(T first, Args... rest) {
    T restMax = maxOf(rest...);
    return (first > restMax) ? first : restMax;
}

// 컨테이너에 모두 추가
template<typename Container, typename... Args>
void pushAll(Container& container, Args... args) {
    (container.push_back(args), ...);
}

// 게임용: 데미지 합계
template<typename... Args>
int totalDamage(Args... args) {
    return (args + ...);
}

// 게임용: 모든 조건 만족 확인
template<typename... Conditions>
bool checkAllConditions(Conditions... conditions) {
    return (conditions && ...);
}

// 게임용: 하나라도 만족 확인
template<typename... Conditions>
bool checkAnyCondition(Conditions... conditions) {
    return (conditions || ...);
}

// 포맷 문자열 (간단 버전)
template<typename... Args>
std::string concat(Args... args) {
    return (std::string() + ... + std::to_string(args));
}

// 문자열 연결 (특수화 필요)
template<>
std::string concat() {
    return "";
}

std::string concatStrings() {
    return "";
}

template<typename T, typename... Args>
std::string concatStrings(T first, Args... rest) {
    if constexpr (std::is_same_v<T, std::string> || std::is_same_v<T, const char*>) {
        return std::string(first) + concatStrings(rest...);
    } else {
        return std::to_string(first) + concatStrings(rest...);
    }
}

int main() {
    std::cout << "=== 폴드 표현식 기본 ===" << std::endl;

    // 합계
    std::cout << "sum(1, 2, 3, 4, 5) = " << sum(1, 2, 3, 4, 5) << std::endl;
    std::cout << "sum(1.5, 2.5, 3.0) = " << sum(1.5, 2.5, 3.0) << std::endl;

    // 곱셈
    std::cout << "product(1, 2, 3, 4, 5) = " << product(1, 2, 3, 4, 5) << std::endl;

    std::cout << "\n=== 출력 폴드 ===" << std::endl;

    printAll("Hello ", "World ", 2024);
    printAll(1, ", ", 2, ", ", 3);

    std::cout << "\nPrint lines:" << std::endl;
    printLines("Line 1", "Line 2", "Line 3");

    std::cout << "\n=== 논리 폴드 ===" << std::endl;

    std::cout << "allTrue(true, true, true) = " << allTrue(true, true, true) << std::endl;
    std::cout << "allTrue(true, false, true) = " << allTrue(true, false, true) << std::endl;
    std::cout << "anyTrue(false, false, true) = " << anyTrue(false, false, true) << std::endl;
    std::cout << "anyTrue(false, false, false) = " << anyTrue(false, false, false) << std::endl;

    std::cout << "\n=== 컨테이너 추가 ===" << std::endl;

    std::vector<int> numbers;
    pushAll(numbers, 10, 20, 30, 40, 50);

    std::cout << "Vector: ";
    for (int n : numbers) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "\n=== 게임에서 활용 ===" << std::endl;

    // 여러 공격의 총 데미지
    int sword = 50;
    int fire = 30;
    int poison = 15;
    int critical = 25;

    std::cout << "Total damage: " << totalDamage(sword, fire, poison, critical) << std::endl;

    // 조건 확인
    bool hasWeapon = true;
    bool hasAmmo = true;
    bool notStunned = true;
    bool inRange = false;

    bool canAttack = checkAllConditions(hasWeapon, hasAmmo, notStunned, inRange);
    std::cout << "Can attack (all conditions): " << (canAttack ? "yes" : "no") << std::endl;

    bool canDoSomething = checkAnyCondition(hasWeapon, hasAmmo);
    std::cout << "Can do something (any condition): " << (canDoSomething ? "yes" : "no") << std::endl;

    // 최댓값
    std::cout << "Max of (10, 50, 30, 80, 20): " << maxOf(10, 50, 30, 80, 20) << std::endl;

    std::cout << "\n=== 폴드 표현식 종류 ===" << std::endl;
    std::cout << "단항 우측 폴드: (args op ...)" << std::endl;
    std::cout << "  (a op b) op c) op d" << std::endl;
    std::cout << "단항 좌측 폴드: (... op args)" << std::endl;
    std::cout << "  a op (b op (c op d))" << std::endl;
    std::cout << "이진 우측 폴드: (args op ... op init)" << std::endl;
    std::cout << "이진 좌측 폴드: (init op ... op args)" << std::endl;

    std::cout << "\n=== 지원 연산자 ===" << std::endl;
    std::cout << "+ - * / % ^ & | ~ = < > << >> += -= *= /= %= ^=" << std::endl;
    std::cout << "&= |= <<= >>= == != <= >= && || , .* ->*" << std::endl;

    return 0;
}
