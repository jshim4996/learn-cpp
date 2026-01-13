/**
 * Chapter 02 - 연산자
 *
 * 컴파일: g++ -o Operators Operators.cpp
 * 실행: ./Operators
 */
#include <iostream>

int main() {
    std::cout << "=== 산술 연산자 ===" << std::endl;

    int a = 10, b = 3;
    std::cout << "a = " << a << ", b = " << b << std::endl;
    std::cout << "a + b = " << (a + b) << std::endl;
    std::cout << "a - b = " << (a - b) << std::endl;
    std::cout << "a * b = " << (a * b) << std::endl;
    std::cout << "a / b = " << (a / b) << " (정수 나눗셈)" << std::endl;
    std::cout << "a % b = " << (a % b) << " (나머지)" << std::endl;

    std::cout << "\n=== 비교 연산자 ===" << std::endl;

    std::cout << "a == b: " << (a == b) << std::endl;
    std::cout << "a != b: " << (a != b) << std::endl;
    std::cout << "a > b: " << (a > b) << std::endl;
    std::cout << "a < b: " << (a < b) << std::endl;
    std::cout << "a >= b: " << (a >= b) << std::endl;
    std::cout << "a <= b: " << (a <= b) << std::endl;

    std::cout << "\n=== 논리 연산자 ===" << std::endl;

    bool x = true, y = false;
    std::cout << "x = true, y = false" << std::endl;
    std::cout << "x && y (AND): " << (x && y) << std::endl;
    std::cout << "x || y (OR): " << (x || y) << std::endl;
    std::cout << "!x (NOT): " << (!x) << std::endl;

    std::cout << "\n=== 증감 연산자 ===" << std::endl;

    int n = 5;
    std::cout << "n = " << n << std::endl;
    std::cout << "n++: " << n++ << " (후위, 사용 후 증가)" << std::endl;
    std::cout << "현재 n: " << n << std::endl;
    std::cout << "++n: " << ++n << " (전위, 증가 후 사용)" << std::endl;

    std::cout << "\n=== 복합 대입 연산자 ===" << std::endl;

    int hp = 100;
    std::cout << "hp = " << hp << std::endl;
    hp -= 30;
    std::cout << "hp -= 30: " << hp << std::endl;
    hp += 10;
    std::cout << "hp += 10: " << hp << std::endl;

    std::cout << "\n=== 삼항 연산자 ===" << std::endl;

    int playerHp = 25;
    std::string status = (playerHp > 30) ? "안전" : "위험";
    std::cout << "HP: " << playerHp << " → 상태: " << status << std::endl;

    return 0;
}
