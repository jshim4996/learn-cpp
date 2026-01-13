/**
 * Chapter 15 - 튜플과 구조적 바인딩
 *
 * 컴파일: g++ -std=c++17 -o Tuple Tuple.cpp
 * 실행: ./Tuple
 */
#include <iostream>
#include <tuple>
#include <string>
#include <vector>
#include <map>

// 여러 값 반환
std::tuple<bool, std::string, int> loadPlayerData() {
    // 시뮬레이션: 성공 시
    return {true, "Hero", 100};

    // 실패 시
    // return {false, "", 0};
}

// 게임 좌표 반환
std::tuple<float, float, float> getPlayerPosition() {
    return {100.5f, 200.0f, 0.0f};  // x, y, z
}

// 전투 결과 반환
std::tuple<int, int, bool> calculateDamage(int attack, int defense) {
    int damage = std::max(0, attack - defense);
    int actualDamage = damage;
    bool isCritical = (rand() % 100) < 20;

    if (isCritical) {
        actualDamage *= 2;
    }

    return {damage, actualDamage, isCritical};
}

int main() {
    std::cout << "=== std::tuple 기본 ===" << std::endl;

    // 튜플 생성
    std::tuple<int, std::string, float> player(1, "Hero", 100.0f);

    // make_tuple
    auto enemy = std::make_tuple(2, "Goblin", 50.0f);

    // 요소 접근 (get)
    std::cout << "Player ID: " << std::get<0>(player) << std::endl;
    std::cout << "Player Name: " << std::get<1>(player) << std::endl;
    std::cout << "Player HP: " << std::get<2>(player) << std::endl;

    // 타입으로 접근 (타입이 유일해야 함)
    std::tuple<int, std::string, double> data(42, "test", 3.14);
    std::cout << "String value: " << std::get<std::string>(data) << std::endl;

    std::cout << "\n=== 구조적 바인딩 (C++17) ===" << std::endl;

    // 튜플 분해
    auto [id, name, hp] = player;
    std::cout << "Unpacked: " << id << ", " << name << ", " << hp << std::endl;

    // 함수 반환값 분해
    auto [success, playerName, level] = loadPlayerData();
    if (success) {
        std::cout << "Loaded: " << playerName << ", Level " << level << std::endl;
    }

    // 좌표 분해
    auto [x, y, z] = getPlayerPosition();
    std::cout << "Position: (" << x << ", " << y << ", " << z << ")" << std::endl;

    std::cout << "\n=== pair와 구조적 바인딩 ===" << std::endl;

    std::pair<std::string, int> item{"Sword", 100};
    auto [itemName, price] = item;
    std::cout << "Item: " << itemName << ", Price: " << price << std::endl;

    // map 순회
    std::map<std::string, int> inventory = {
        {"Potion", 5},
        {"Gold", 100},
        {"Key", 1}
    };

    std::cout << "\nInventory:" << std::endl;
    for (const auto& [key, value] : inventory) {
        std::cout << "  " << key << ": " << value << std::endl;
    }

    std::cout << "\n=== 게임에서 활용 ===" << std::endl;

    // 전투 결과
    int attack = 50;
    int defense = 20;
    auto [baseDamage, actualDamage, critical] = calculateDamage(attack, defense);

    std::cout << "Attack: " << attack << ", Defense: " << defense << std::endl;
    std::cout << "Base damage: " << baseDamage << std::endl;
    std::cout << "Actual damage: " << actualDamage;
    if (critical) std::cout << " (CRITICAL!)";
    std::cout << std::endl;

    // 여러 적 정보
    std::vector<std::tuple<std::string, int, float>> enemies = {
        {"Goblin", 30, 5.0f},
        {"Orc", 80, 12.0f},
        {"Troll", 150, 20.0f}
    };

    std::cout << "\nEnemies:" << std::endl;
    for (const auto& [enemyName, enemyHp, distance] : enemies) {
        std::cout << "  " << enemyName << " HP:" << enemyHp << " Dist:" << distance << std::endl;
    }

    std::cout << "\n=== tie와 ignore ===" << std::endl;

    // 기존 변수에 할당
    std::string existingName;
    int existingHp;
    std::tie(std::ignore, existingName, existingHp) = loadPlayerData();
    std::cout << "Using tie: " << existingName << ", " << existingHp << std::endl;

    // 일부만 필요한 경우
    auto [_, onlyName, __] = loadPlayerData();
    std::cout << "Only name: " << onlyName << std::endl;

    std::cout << "\n=== 튜플 비교와 연산 ===" << std::endl;

    auto t1 = std::make_tuple(1, "A", 3.14);
    auto t2 = std::make_tuple(1, "A", 3.14);
    auto t3 = std::make_tuple(2, "B", 2.71);

    std::cout << "t1 == t2: " << (t1 == t2 ? "true" : "false") << std::endl;
    std::cout << "t1 < t3: " << (t1 < t3 ? "true" : "false") << std::endl;

    // 튜플 연결
    auto combined = std::tuple_cat(
        std::make_tuple(1, 2),
        std::make_tuple("hello"),
        std::make_tuple(3.14)
    );
    std::cout << "Combined tuple size: " << std::tuple_size_v<decltype(combined)> << std::endl;

    std::cout << "\n=== 배열/구조체 바인딩 ===" << std::endl;

    // 배열 분해
    int arr[] = {10, 20, 30};
    auto [a, b, c] = arr;
    std::cout << "Array: " << a << ", " << b << ", " << c << std::endl;

    // 구조체 분해
    struct Point { float px; float py; };
    Point p{100.0f, 200.0f};
    auto [px, py] = p;
    std::cout << "Point: (" << px << ", " << py << ")" << std::endl;

    return 0;
}
