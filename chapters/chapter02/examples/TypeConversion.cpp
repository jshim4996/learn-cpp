/**
 * Chapter 02 - 형식 변환
 *
 * 컴파일: g++ -o TypeConversion TypeConversion.cpp
 * 실행: ./TypeConversion
 */
#include <iostream>
#include <string>

int main() {
    std::cout << "=== 암시적 변환 (자동) ===" << std::endl;

    // 작은 타입 → 큰 타입 (안전)
    int intVal = 100;
    long longVal = intVal;      // int → long
    double doubleVal = longVal; // long → double

    std::cout << "int: " << intVal << std::endl;
    std::cout << "int → long: " << longVal << std::endl;
    std::cout << "long → double: " << doubleVal << std::endl;

    std::cout << "\n=== 명시적 변환 (캐스팅) ===" << std::endl;

    // 큰 타입 → 작은 타입 (데이터 손실 가능)
    double pi = 3.14159;
    int intPi = (int)pi;              // C 스타일
    int intPi2 = static_cast<int>(pi); // C++ 스타일 (권장)

    std::cout << "double: " << pi << std::endl;
    std::cout << "double → int (C 스타일): " << intPi << std::endl;
    std::cout << "double → int (C++ 스타일): " << intPi2 << std::endl;

    std::cout << "\n=== 문자열 ↔ 숫자 변환 ===" << std::endl;

    // 문자열 → 숫자
    std::string numStr = "123";
    int num = std::stoi(numStr);        // string to int
    double dbl = std::stod("3.14159");  // string to double

    std::cout << "문자열 \"123\" → int: " << num << std::endl;
    std::cout << "문자열 \"3.14159\" → double: " << dbl << std::endl;

    // 숫자 → 문자열
    int score = 9999;
    std::string scoreStr = std::to_string(score);
    std::cout << "int 9999 → 문자열: \"" << scoreStr << "\"" << std::endl;

    // 게임에서 활용
    std::cout << "\n=== 게임에서 활용 ===" << std::endl;
    int hp = 75;
    int maxHp = 100;
    std::string hpText = "HP: " + std::to_string(hp) + "/" + std::to_string(maxHp);
    std::cout << hpText << std::endl;

    return 0;
}
