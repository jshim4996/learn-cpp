/**
 * Chapter 16 - 3방향 비교 연산자 (C++20)
 *
 * 컴파일: g++ -std=c++20 -o SpaceshipOp SpaceshipOp.cpp
 * 실행: ./SpaceshipOp
 */
#include <iostream>
#include <compare>
#include <string>
#include <vector>
#include <algorithm>

// 기존 방식: 모든 비교 연산자 개별 구현
class OldPoint {
public:
    int x, y;

    OldPoint(int x, int y) : x(x), y(y) {}

    bool operator==(const OldPoint& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const OldPoint& other) const {
        return !(*this == other);
    }

    bool operator<(const OldPoint& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }

    bool operator<=(const OldPoint& other) const {
        return *this < other || *this == other;
    }

    bool operator>(const OldPoint& other) const {
        return !(*this <= other);
    }

    bool operator>=(const OldPoint& other) const {
        return !(*this < other);
    }
};

// C++20 방식: spaceship 연산자 하나로 모두 해결
class Point {
public:
    int x, y;

    Point(int x, int y) : x(x), y(y) {}

    // 3방향 비교 연산자 (==, !=, <, <=, >, >= 모두 자동 생성)
    auto operator<=>(const Point& other) const = default;
};

// 게임 오브젝트: 커스텀 비교
class Enemy {
public:
    std::string name;
    int hp;
    int level;

    Enemy(const std::string& n, int h, int l) : name(n), hp(h), level(l) {}

    // HP 기준 비교
    auto operator<=>(const Enemy& other) const {
        return hp <=> other.hp;
    }

    // ==는 별도로 정의 (모든 필드 비교)
    bool operator==(const Enemy& other) const {
        return name == other.name && hp == other.hp && level == other.level;
    }
};

// 아이템: 복합 비교
class Item {
public:
    std::string name;
    int rarity;   // 희귀도 (높을수록 좋음)
    int value;    // 가치

    Item(const std::string& n, int r, int v) : name(n), rarity(r), value(v) {}

    // 희귀도 우선, 같으면 가치로 비교
    auto operator<=>(const Item& other) const {
        if (auto cmp = rarity <=> other.rarity; cmp != 0) {
            return cmp;
        }
        return value <=> other.value;
    }

    bool operator==(const Item& other) const = default;
};

// 버전 번호
class Version {
public:
    int major, minor, patch;

    Version(int maj, int min, int pat) : major(maj), minor(min), patch(pat) {}

    auto operator<=>(const Version& other) const = default;
};

int main() {
    std::cout << "=== 3방향 비교 기본 ===" << std::endl;

    int a = 5, b = 10;

    // 기본 타입에서 spaceship
    auto result = a <=> b;

    if (result < 0) {
        std::cout << a << " < " << b << std::endl;
    } else if (result > 0) {
        std::cout << a << " > " << b << std::endl;
    } else {
        std::cout << a << " == " << b << std::endl;
    }

    std::cout << "\n=== std::strong_ordering ===" << std::endl;

    // 정수 비교: strong_ordering
    auto intResult = 10 <=> 20;
    std::cout << "10 <=> 20:" << std::endl;
    std::cout << "  is less: " << (intResult == std::strong_ordering::less) << std::endl;
    std::cout << "  is equal: " << (intResult == std::strong_ordering::equal) << std::endl;
    std::cout << "  is greater: " << (intResult == std::strong_ordering::greater) << std::endl;

    std::cout << "\n=== Point 클래스 비교 ===" << std::endl;

    Point p1(3, 4);
    Point p2(3, 5);
    Point p3(3, 4);

    std::cout << "p1(3,4) == p3(3,4): " << (p1 == p3 ? "true" : "false") << std::endl;
    std::cout << "p1(3,4) != p2(3,5): " << (p1 != p2 ? "true" : "false") << std::endl;
    std::cout << "p1(3,4) < p2(3,5): " << (p1 < p2 ? "true" : "false") << std::endl;
    std::cout << "p1(3,4) <= p3(3,4): " << (p1 <= p3 ? "true" : "false") << std::endl;

    std::cout << "\n=== 게임 오브젝트 비교 ===" << std::endl;

    std::vector<Enemy> enemies = {
        {"Goblin", 30, 5},
        {"Orc", 80, 10},
        {"Slime", 15, 2},
        {"Troll", 150, 15}
    };

    // HP 기준 정렬 (spaceship 사용)
    std::sort(enemies.begin(), enemies.end());

    std::cout << "Enemies sorted by HP:" << std::endl;
    for (const auto& e : enemies) {
        std::cout << "  " << e.name << " (HP: " << e.hp << ")" << std::endl;
    }

    // 가장 약한 적
    auto weakest = std::min_element(enemies.begin(), enemies.end());
    std::cout << "Weakest: " << weakest->name << std::endl;

    std::cout << "\n=== 아이템 비교 (복합 조건) ===" << std::endl;

    std::vector<Item> items = {
        {"Iron Sword", 1, 100},
        {"Steel Sword", 2, 200},
        {"Gold Sword", 3, 500},
        {"Bronze Sword", 1, 80},
        {"Diamond Sword", 5, 1000}
    };

    std::sort(items.begin(), items.end(), std::greater<>());

    std::cout << "Items by rarity (desc):" << std::endl;
    for (const auto& item : items) {
        std::cout << "  " << item.name << " (R:" << item.rarity << ", V:" << item.value << ")" << std::endl;
    }

    std::cout << "\n=== 버전 비교 ===" << std::endl;

    Version v1(1, 0, 0);
    Version v2(1, 2, 3);
    Version v3(2, 0, 0);

    std::cout << "v1(1.0.0) < v2(1.2.3): " << (v1 < v2 ? "true" : "false") << std::endl;
    std::cout << "v2(1.2.3) < v3(2.0.0): " << (v2 < v3 ? "true" : "false") << std::endl;

    // 버전 배열 정렬
    std::vector<Version> versions = {
        {2, 1, 0}, {1, 9, 5}, {2, 0, 0}, {1, 0, 0}
    };

    std::sort(versions.begin(), versions.end());

    std::cout << "\nSorted versions:" << std::endl;
    for (const auto& v : versions) {
        std::cout << "  " << v.major << "." << v.minor << "." << v.patch << std::endl;
    }

    std::cout << "\n=== 비교 카테고리 ===" << std::endl;
    std::cout << "strong_ordering: 정수 등 (==는 완전히 동일)" << std::endl;
    std::cout << "weak_ordering: 일부 필드만 비교 (동등하지만 다를 수 있음)" << std::endl;
    std::cout << "partial_ordering: float 등 (NaN 처리)" << std::endl;

    std::cout << "\n=== spaceship 연산자 장점 ===" << std::endl;
    std::cout << "- 6개 비교 연산자 자동 생성" << std::endl;
    std::cout << "- 코드 중복 제거" << std::endl;
    std::cout << "- = default로 간단 구현" << std::endl;
    std::cout << "- 멤버별 비교 자동 처리" << std::endl;

    return 0;
}
