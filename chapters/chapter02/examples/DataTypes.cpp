/**
 * Chapter 02 - 데이터 형식
 *
 * 컴파일: g++ -o DataTypes DataTypes.cpp
 * 실행: ./DataTypes
 */
#include <iostream>

int main() {
    std::cout << "=== 정수 타입 ===" << std::endl;

    // 정수 타입
    char c = 'A';           // 1byte
    short s = 32767;        // 2byte
    int i = 2147483647;     // 4byte
    long long ll = 9223372036854775807LL;  // 8byte

    std::cout << "char: " << c << " (크기: " << sizeof(c) << " bytes)" << std::endl;
    std::cout << "short: " << s << " (크기: " << sizeof(s) << " bytes)" << std::endl;
    std::cout << "int: " << i << " (크기: " << sizeof(i) << " bytes)" << std::endl;
    std::cout << "long long: " << ll << " (크기: " << sizeof(ll) << " bytes)" << std::endl;

    std::cout << "\n=== 실수 타입 ===" << std::endl;

    // 실수 타입
    float f = 3.14159f;     // 4byte, f 접미사
    double d = 3.141592653589793;  // 8byte

    std::cout << "float: " << f << " (크기: " << sizeof(f) << " bytes)" << std::endl;
    std::cout << "double: " << d << " (크기: " << sizeof(d) << " bytes)" << std::endl;

    std::cout << "\n=== 기타 타입 ===" << std::endl;

    // 논리형
    bool isActive = true;
    bool isGameOver = false;
    std::cout << "bool (true): " << isActive << std::endl;
    std::cout << "bool (false): " << isGameOver << std::endl;

    // 게임에서 자주 쓰는 타입
    std::cout << "\n=== 게임에서 자주 쓰는 타입 ===" << std::endl;
    int playerHp = 100;
    float playerX = 150.5f;
    float playerY = 200.0f;
    double deltaTime = 0.016666;

    std::cout << "플레이어 HP: " << playerHp << std::endl;
    std::cout << "플레이어 위치: (" << playerX << ", " << playerY << ")" << std::endl;
    std::cout << "Delta Time: " << deltaTime << std::endl;

    return 0;
}
