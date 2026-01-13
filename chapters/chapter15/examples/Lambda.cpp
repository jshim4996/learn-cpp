/**
 * Chapter 15 - 람다 표현식
 *
 * 컴파일: g++ -std=c++17 -o Lambda Lambda.cpp
 * 실행: ./Lambda
 */
#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
#include <string>

struct Enemy {
    std::string name;
    int hp;
    float distance;
};

int main() {
    std::cout << "=== 람다 기본 문법 ===" << std::endl;

    // 기본 람다
    auto hello = []() {
        std::cout << "Hello, Lambda!" << std::endl;
    };
    hello();

    // 매개변수와 반환값
    auto add = [](int a, int b) -> int {
        return a + b;
    };
    std::cout << "add(3, 5) = " << add(3, 5) << std::endl;

    // 반환 타입 자동 추론
    auto multiply = [](int a, int b) {
        return a * b;
    };
    std::cout << "multiply(4, 6) = " << multiply(4, 6) << std::endl;

    std::cout << "\n=== 캡처 (Capture) ===" << std::endl;

    int x = 10;
    int y = 20;

    // 값 캡처 (복사)
    auto captureByValue = [x, y]() {
        std::cout << "By value: x=" << x << ", y=" << y << std::endl;
        // x = 100;  // 에러! 복사본은 const
    };
    captureByValue();

    // 참조 캡처
    auto captureByRef = [&x, &y]() {
        x = 100;
        y = 200;
        std::cout << "By ref (modified): x=" << x << ", y=" << y << std::endl;
    };
    captureByRef();
    std::cout << "After lambda: x=" << x << ", y=" << y << std::endl;

    // 모든 변수 값 캡처
    auto captureAllByValue = [=]() {
        std::cout << "All by value: x=" << x << ", y=" << y << std::endl;
    };
    captureAllByValue();

    // 모든 변수 참조 캡처
    auto captureAllByRef = [&]() {
        x += 10;
        std::cout << "All by ref: x=" << x << std::endl;
    };
    captureAllByRef();

    // 혼합 캡처
    int a = 1, b = 2, c = 3;
    auto mixed = [a, &b, &c]() {
        // a는 복사, b와 c는 참조
        b = 20;
        c = 30;
    };
    mixed();
    std::cout << "Mixed: a=" << a << ", b=" << b << ", c=" << c << std::endl;

    std::cout << "\n=== mutable 람다 ===" << std::endl;

    int counter = 0;
    auto increment = [counter]() mutable {
        counter++;  // mutable로 복사본 수정 가능
        return counter;
    };

    std::cout << "increment(): " << increment() << std::endl;
    std::cout << "increment(): " << increment() << std::endl;
    std::cout << "Original counter: " << counter << std::endl;

    std::cout << "\n=== 제네릭 람다 (C++14) ===" << std::endl;

    auto print = [](auto value) {
        std::cout << "Value: " << value << std::endl;
    };

    print(42);
    print(3.14);
    print("Hello");

    auto genericAdd = [](auto a, auto b) {
        return a + b;
    };
    std::cout << "genericAdd(1, 2) = " << genericAdd(1, 2) << std::endl;
    std::cout << "genericAdd(1.5, 2.5) = " << genericAdd(1.5, 2.5) << std::endl;

    std::cout << "\n=== 알고리즘과 람다 ===" << std::endl;

    std::vector<int> numbers = {5, 2, 8, 1, 9, 3, 7};

    // sort with lambda
    std::sort(numbers.begin(), numbers.end(), [](int a, int b) {
        return a > b;  // 내림차순
    });
    std::cout << "Sorted desc: ";
    for (int n : numbers) std::cout << n << " ";
    std::cout << std::endl;

    // find_if
    auto it = std::find_if(numbers.begin(), numbers.end(), [](int n) {
        return n < 5;
    });
    if (it != numbers.end()) {
        std::cout << "First < 5: " << *it << std::endl;
    }

    // count_if
    int count = std::count_if(numbers.begin(), numbers.end(), [](int n) {
        return n % 2 == 0;
    });
    std::cout << "Even count: " << count << std::endl;

    // for_each
    std::cout << "Doubled: ";
    std::for_each(numbers.begin(), numbers.end(), [](int& n) {
        n *= 2;
    });
    for (int n : numbers) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "\n=== 게임에서 활용 ===" << std::endl;

    std::vector<Enemy> enemies = {
        {"Goblin", 30, 5.0f},
        {"Orc", 80, 12.0f},
        {"Slime", 15, 3.0f},
        {"Troll", 150, 20.0f}
    };

    // 거리순 정렬
    std::sort(enemies.begin(), enemies.end(), [](const Enemy& a, const Enemy& b) {
        return a.distance < b.distance;
    });

    std::cout << "Enemies by distance:" << std::endl;
    for (const auto& e : enemies) {
        std::cout << "  " << e.name << " - " << e.distance << "m" << std::endl;
    }

    // 특정 범위 내 적 찾기
    float attackRange = 10.0f;
    auto inRangeCount = std::count_if(enemies.begin(), enemies.end(),
        [attackRange](const Enemy& e) {
            return e.distance <= attackRange;
        }
    );
    std::cout << "Enemies in range: " << inRangeCount << std::endl;

    // HP로 적 찾기
    int targetHp = 50;
    auto weakEnemy = std::find_if(enemies.begin(), enemies.end(),
        [targetHp](const Enemy& e) {
            return e.hp < targetHp;
        }
    );
    if (weakEnemy != enemies.end()) {
        std::cout << "Weak enemy found: " << weakEnemy->name << std::endl;
    }

    std::cout << "\n=== std::function ===" << std::endl;

    // 람다를 변수에 저장
    std::function<int(int, int)> operation;

    operation = [](int a, int b) { return a + b; };
    std::cout << "Add: " << operation(10, 5) << std::endl;

    operation = [](int a, int b) { return a - b; };
    std::cout << "Sub: " << operation(10, 5) << std::endl;

    operation = [](int a, int b) { return a * b; };
    std::cout << "Mul: " << operation(10, 5) << std::endl;

    // 콜백 함수
    auto processWithCallback = [](int value, std::function<void(int)> callback) {
        int result = value * 2;
        callback(result);
    };

    processWithCallback(21, [](int result) {
        std::cout << "Callback received: " << result << std::endl;
    });

    std::cout << "\n=== 람다 문법 요약 ===" << std::endl;
    std::cout << "[captures](params) -> return_type { body }" << std::endl;
    std::cout << "- [=]: 모든 변수 값 캡처" << std::endl;
    std::cout << "- [&]: 모든 변수 참조 캡처" << std::endl;
    std::cout << "- [x, &y]: x는 값, y는 참조" << std::endl;
    std::cout << "- mutable: 값 캡처 수정 허용" << std::endl;

    return 0;
}
