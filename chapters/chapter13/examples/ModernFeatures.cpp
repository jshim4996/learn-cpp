/**
 * Chapter 13 - 모던 C++ 기능 개요
 *
 * 컴파일: g++ -std=c++20 -o ModernFeatures ModernFeatures.cpp
 * 실행: ./ModernFeatures
 */
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <array>
#include <thread>
#include <chrono>

int main() {
    std::cout << "=== C++11 주요 기능 ===" << std::endl;

    // auto 키워드
    auto number = 42;
    auto pi = 3.14159;
    auto name = std::string("Player");
    std::cout << "auto: " << number << ", " << pi << ", " << name << std::endl;

    // 범위 기반 for
    std::vector<int> scores = {100, 85, 92, 78, 95};
    std::cout << "Range-based for: ";
    for (const auto& score : scores) {
        std::cout << score << " ";
    }
    std::cout << std::endl;

    // nullptr
    int* ptr = nullptr;
    if (ptr == nullptr) {
        std::cout << "nullptr works!" << std::endl;
    }

    // 초기화 리스트
    std::vector<std::string> items{"Sword", "Shield", "Potion"};
    std::cout << "Initializer list: " << items.size() << " items" << std::endl;

    // 람다 표현식
    auto multiply = [](int a, int b) { return a * b; };
    std::cout << "Lambda: 5 * 3 = " << multiply(5, 3) << std::endl;

    // 스마트 포인터
    auto player = std::make_unique<std::string>("Hero");
    std::cout << "Smart pointer: " << *player << std::endl;

    // static_assert
    static_assert(sizeof(int) >= 4, "int must be at least 4 bytes");

    std::cout << "\n=== C++14 주요 기능 ===" << std::endl;

    // 제네릭 람다
    auto add = [](auto a, auto b) { return a + b; };
    std::cout << "Generic lambda: " << add(10, 20) << ", " << add(1.5, 2.5) << std::endl;

    // 리턴 타입 추론
    auto getSquare = [](int n) { return n * n; };
    std::cout << "Return type deduction: 5^2 = " << getSquare(5) << std::endl;

    // 이진 리터럴
    int binary = 0b1010;  // 10
    std::cout << "Binary literal 0b1010 = " << binary << std::endl;

    // 숫자 구분자
    int million = 1'000'000;
    std::cout << "Digit separator: " << million << std::endl;

    std::cout << "\n=== C++17 주요 기능 ===" << std::endl;

    // 구조적 바인딩
    std::pair<std::string, int> playerData{"Warrior", 100};
    auto [playerName, playerHP] = playerData;
    std::cout << "Structured binding: " << playerName << ", HP: " << playerHP << std::endl;

    // if 초기화 구문
    std::vector<int> data = {1, 2, 3, 4, 5};
    if (auto it = std::find(data.begin(), data.end(), 3); it != data.end()) {
        std::cout << "If with init: found " << *it << std::endl;
    }

    // std::optional (헤더 필요)
    // std::optional<int> opt = 42;

    // 폴드 표현식 (variadic templates)
    auto sum = [](auto... args) { return (args + ...); };
    std::cout << "Fold expression sum: " << sum(1, 2, 3, 4, 5) << std::endl;

    // constexpr if (템플릿 내에서 유용)

    std::cout << "\n=== C++20 주요 기능 ===" << std::endl;

    // 콘셉트 (Concepts) - 타입 제약
    // 레인지 (Ranges) - 범위 라이브러리
    // 코루틴 (Coroutines)
    // 모듈 (Modules)

    // 3방향 비교 연산자 (Spaceship operator)
    int a = 5, b = 10;
    auto result = a <=> b;
    if (result < 0) std::cout << "Spaceship: a < b" << std::endl;

    // designated initializers
    struct Point { float x; float y; };
    Point p{.x = 100, .y = 200};
    std::cout << "Designated init: (" << p.x << ", " << p.y << ")" << std::endl;

    std::cout << "\n=== 게임에서 유용한 기능들 ===" << std::endl;

    // constexpr - 컴파일 타임 계산
    constexpr int TILE_SIZE = 32;
    constexpr int MAP_WIDTH = 20;
    constexpr int TOTAL_WIDTH = TILE_SIZE * MAP_WIDTH;
    std::cout << "Constexpr map width: " << TOTAL_WIDTH << std::endl;

    // std::array - 고정 크기 배열
    std::array<int, 4> keys = {65, 68, 87, 83};  // ADWS
    std::cout << "std::array size: " << keys.size() << std::endl;

    // 이동 시맨틱
    std::vector<std::string> inventory;
    std::string item = "Rare Sword";
    inventory.push_back(std::move(item));
    std::cout << "After move, item is: \"" << item << "\" (empty)" << std::endl;

    // 시간 리터럴
    using namespace std::chrono_literals;
    auto frameTime = 16ms;  // 16 밀리초
    std::cout << "Frame time: " << frameTime.count() << "ms" << std::endl;

    // 문자열 리터럴
    auto raw = R"(Line1
Line2
Line3)";
    std::cout << "Raw string:\n" << raw << std::endl;

    std::cout << "\n=== 버전별 권장 사용법 ===" << std::endl;
    std::cout << "- C++11: auto, 범위for, 스마트포인터, 람다" << std::endl;
    std::cout << "- C++14: 제네릭 람다, 리턴타입 추론" << std::endl;
    std::cout << "- C++17: 구조적 바인딩, if init, std::optional" << std::endl;
    std::cout << "- C++20: Concepts, Ranges, Coroutines" << std::endl;

    return 0;
}
