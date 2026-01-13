/**
 * Chapter 15 - 범위 기반 for 문
 *
 * 컴파일: g++ -std=c++17 -o RangeFor RangeFor.cpp
 * 실행: ./RangeFor
 */
#include <iostream>
#include <vector>
#include <array>
#include <list>
#include <map>
#include <set>
#include <string>

class Enemy {
public:
    std::string name;
    int hp;
    bool active;

    Enemy(const std::string& n, int h) : name(n), hp(h), active(true) {}

    void update() {
        if (active) {
            std::cout << "  " << name << " (HP: " << hp << ") updated" << std::endl;
        }
    }

    void takeDamage(int damage) {
        hp -= damage;
        if (hp <= 0) {
            active = false;
            std::cout << "  " << name << " defeated!" << std::endl;
        }
    }
};

int main() {
    std::cout << "=== 범위 기반 for 기본 ===" << std::endl;

    std::vector<int> scores = {100, 85, 92, 78, 95};

    // 기존 방식
    std::cout << "Index-based: ";
    for (size_t i = 0; i < scores.size(); i++) {
        std::cout << scores[i] << " ";
    }
    std::cout << std::endl;

    // 반복자 방식
    std::cout << "Iterator: ";
    for (std::vector<int>::iterator it = scores.begin(); it != scores.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    // 범위 기반 for (권장)
    std::cout << "Range-based: ";
    for (int score : scores) {
        std::cout << score << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== 값, 참조, const 참조 ===" << std::endl;

    std::vector<int> numbers = {1, 2, 3, 4, 5};

    // 값 복사 (수정해도 원본 안 바뀜)
    std::cout << "By value (copy): ";
    for (int n : numbers) {
        n *= 2;  // 복사본만 수정
        std::cout << n << " ";
    }
    std::cout << std::endl;
    std::cout << "Original: ";
    for (int n : numbers) std::cout << n << " ";
    std::cout << std::endl;

    // 참조 (원본 수정 가능)
    std::cout << "\nBy reference (modify): ";
    for (int& n : numbers) {
        n *= 2;  // 원본 수정!
    }
    for (int n : numbers) std::cout << n << " ";
    std::cout << std::endl;

    // const 참조 (읽기 전용, 복사 없음)
    std::cout << "\nBy const reference: ";
    for (const int& n : numbers) {
        // n = 10;  // 에러!
        std::cout << n << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== auto와 함께 사용 ===" << std::endl;

    std::vector<std::string> items = {"Sword", "Shield", "Potion"};

    // auto (복사)
    std::cout << "auto: ";
    for (auto item : items) {
        std::cout << item << " ";
    }
    std::cout << std::endl;

    // auto& (참조)
    std::cout << "auto&: ";
    for (auto& item : items) {
        item = "[" + item + "]";  // 수정
    }
    for (const auto& item : items) std::cout << item << " ";
    std::cout << std::endl;

    // const auto& (권장 - 복사 방지, 수정 방지)
    std::cout << "const auto&: ";
    for (const auto& item : items) {
        std::cout << item << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== 다양한 컨테이너 ===" << std::endl;

    // array
    std::array<int, 5> arr = {10, 20, 30, 40, 50};
    std::cout << "array: ";
    for (const auto& n : arr) std::cout << n << " ";
    std::cout << std::endl;

    // list
    std::list<std::string> names = {"Alice", "Bob", "Charlie"};
    std::cout << "list: ";
    for (const auto& name : names) std::cout << name << " ";
    std::cout << std::endl;

    // set
    std::set<int> uniqueNumbers = {5, 2, 8, 2, 1, 8};
    std::cout << "set: ";
    for (const auto& n : uniqueNumbers) std::cout << n << " ";
    std::cout << std::endl;

    // map
    std::map<std::string, int> inventory = {{"Gold", 100}, {"Potion", 5}};
    std::cout << "map:" << std::endl;
    for (const auto& [key, value] : inventory) {  // C++17 구조적 바인딩
        std::cout << "  " << key << ": " << value << std::endl;
    }

    std::cout << "\n=== C 배열 ===" << std::endl;

    int cArray[] = {1, 2, 3, 4, 5};
    std::cout << "C array: ";
    for (int n : cArray) {
        std::cout << n << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== 게임에서 활용 ===" << std::endl;

    std::vector<Enemy> enemies;
    enemies.emplace_back("Goblin", 30);
    enemies.emplace_back("Orc", 50);
    enemies.emplace_back("Troll", 80);

    // 모든 적 업데이트
    std::cout << "Updating enemies:" << std::endl;
    for (auto& enemy : enemies) {
        enemy.update();
    }

    // 모든 적에게 데미지
    std::cout << "\nApplying 40 damage to all:" << std::endl;
    for (auto& enemy : enemies) {
        enemy.takeDamage(40);
    }

    // 활성 적만 업데이트
    std::cout << "\nUpdating active enemies:" << std::endl;
    for (const auto& enemy : enemies) {
        if (enemy.active) {
            std::cout << "  " << enemy.name << " is still alive" << std::endl;
        }
    }

    std::cout << "\n=== 초기화 리스트와 함께 ===" << std::endl;

    // 임시 리스트 순회
    std::cout << "Inline list: ";
    for (int n : {10, 20, 30, 40, 50}) {
        std::cout << n << " ";
    }
    std::cout << std::endl;

    // 문자열 문자 순회
    std::string text = "Hello";
    std::cout << "String chars: ";
    for (char c : text) {
        std::cout << c << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== 권장 사용법 ===" << std::endl;
    std::cout << "- 읽기만: const auto&" << std::endl;
    std::cout << "- 수정 필요: auto&" << std::endl;
    std::cout << "- 기본 타입 (int 등): auto (복사 비용 낮음)" << std::endl;
    std::cout << "- 큰 객체: const auto& (복사 방지)" << std::endl;

    return 0;
}
