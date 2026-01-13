/**
 * Chapter 11 - 유틸리티 함수
 *
 * 컴파일: g++ -std=c++17 -o UtilityFunctions UtilityFunctions.cpp
 * 실행: ./UtilityFunctions
 */
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <random>
#include <chrono>
#include <thread>
#include <numeric>
#include <algorithm>
#include <vector>
#include <optional>
#include <utility>

int main() {
    std::cout << "=== 수학 함수 (cmath) ===" << std::endl;

    // 기본 수학 함수
    std::cout << "abs(-5) = " << std::abs(-5) << std::endl;
    std::cout << "sqrt(16) = " << std::sqrt(16) << std::endl;
    std::cout << "pow(2, 10) = " << std::pow(2, 10) << std::endl;

    // 삼각함수 (라디안)
    double angle = M_PI / 4;  // 45도
    std::cout << "sin(45°) = " << std::sin(angle) << std::endl;
    std::cout << "cos(45°) = " << std::cos(angle) << std::endl;

    // 반올림
    std::cout << "floor(3.7) = " << std::floor(3.7) << std::endl;
    std::cout << "ceil(3.2) = " << std::ceil(3.2) << std::endl;
    std::cout << "round(3.5) = " << std::round(3.5) << std::endl;

    // 게임용 거리 계산
    double x1 = 0, y1 = 0;
    double x2 = 3, y2 = 4;
    double distance = std::sqrt(std::pow(x2-x1, 2) + std::pow(y2-y1, 2));
    std::cout << "Distance (0,0) to (3,4) = " << distance << std::endl;

    std::cout << "\n=== 난수 생성 ===" << std::endl;

    // C 스타일 (권장하지 않음)
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    std::cout << "C-style rand: " << std::rand() % 100 << std::endl;

    // C++ 모던 난수 (권장)
    std::random_device rd;  // 시드
    std::mt19937 gen(rd()); // 메르센 트위스터 엔진

    // 정수 범위
    std::uniform_int_distribution<> diceRoll(1, 6);
    std::cout << "Dice roll: " << diceRoll(gen) << std::endl;

    // 실수 범위
    std::uniform_real_distribution<> damage(10.0, 25.0);
    std::cout << "Damage: " << damage(gen) << std::endl;

    // 확률 (0.0 ~ 1.0)
    std::uniform_real_distribution<> chance(0.0, 1.0);
    float critChance = 0.2f;  // 20%
    bool isCrit = chance(gen) < critChance;
    std::cout << "Critical hit: " << (isCrit ? "YES!" : "no") << std::endl;

    // 가우시안 분포 (정규 분포)
    std::normal_distribution<> normalDist(100.0, 15.0);
    std::cout << "Normal dist: " << normalDist(gen) << std::endl;

    std::cout << "\n=== 시간 측정 (chrono) ===" << std::endl;

    // 현재 시간
    auto now = std::chrono::system_clock::now();
    auto epoch = now.time_since_epoch();
    auto millis = std::chrono::duration_cast<std::chrono::milliseconds>(epoch).count();
    std::cout << "Milliseconds since epoch: " << millis << std::endl;

    // 실행 시간 측정
    auto start = std::chrono::high_resolution_clock::now();

    // 시뮬레이션: 작업 수행
    volatile int sum = 0;
    for (int i = 0; i < 1000000; i++) {
        sum += i;
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << "Loop execution time: " << duration.count() << " microseconds" << std::endl;

    // 딜레이 (게임 타이밍용)
    std::cout << "Sleeping for 100ms..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "Awake!" << std::endl;

    std::cout << "\n=== std::pair와 std::tuple ===" << std::endl;

    // pair
    std::pair<std::string, int> playerScore("Hero", 5000);
    std::cout << "Player: " << playerScore.first << ", Score: " << playerScore.second << std::endl;

    // make_pair
    auto position = std::make_pair(100.0f, 200.0f);
    std::cout << "Position: (" << position.first << ", " << position.second << ")" << std::endl;

    // tuple
    std::tuple<std::string, int, float> character("Warrior", 100, 85.5f);
    std::cout << "Character: " << std::get<0>(character)
              << ", Level: " << std::get<1>(character)
              << ", HP: " << std::get<2>(character) << std::endl;

    // 구조적 바인딩 (C++17)
    auto [name, level, hp] = character;
    std::cout << "Unpacked: " << name << ", " << level << ", " << hp << std::endl;

    std::cout << "\n=== std::optional (C++17) ===" << std::endl;

    // 값이 없을 수 있는 경우
    auto findItem = [](const std::string& itemName) -> std::optional<int> {
        if (itemName == "sword") return 100;
        if (itemName == "shield") return 50;
        return std::nullopt;  // 아이템 없음
    };

    auto itemValue = findItem("sword");
    if (itemValue.has_value()) {
        std::cout << "Sword value: " << itemValue.value() << std::endl;
    }

    auto noItem = findItem("banana");
    std::cout << "Banana found: " << (noItem.has_value() ? "yes" : "no") << std::endl;

    // value_or - 기본값 제공
    int value = findItem("unknown").value_or(0);
    std::cout << "Unknown item value (default 0): " << value << std::endl;

    std::cout << "\n=== 게임에서 활용 ===" << std::endl;

    // 게임 프레임 타이밍
    auto lastFrame = std::chrono::high_resolution_clock::now();

    // 시뮬레이션: 프레임 처리
    std::this_thread::sleep_for(std::chrono::milliseconds(16));  // ~60fps

    auto currentFrame = std::chrono::high_resolution_clock::now();
    float deltaTime = std::chrono::duration<float>(currentFrame - lastFrame).count();
    std::cout << "Delta time: " << deltaTime << " seconds" << std::endl;

    // 랜덤 아이템 드롭
    std::vector<std::pair<std::string, float>> lootTable = {
        {"Gold", 0.5f},
        {"Potion", 0.3f},
        {"Rare Item", 0.15f},
        {"Epic Item", 0.05f}
    };

    float roll = std::uniform_real_distribution<>(0.0, 1.0)(gen);
    float cumulative = 0.0f;
    for (const auto& [item, dropChance] : lootTable) {
        cumulative += dropChance;
        if (roll <= cumulative) {
            std::cout << "Dropped: " << item << " (roll: " << roll << ")" << std::endl;
            break;
        }
    }

    return 0;
}
