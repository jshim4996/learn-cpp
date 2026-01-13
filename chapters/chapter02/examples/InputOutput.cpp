/**
 * Chapter 02 - 표준 입출력
 *
 * 컴파일: g++ -o InputOutput InputOutput.cpp
 * 실행: ./InputOutput
 */
#include <iostream>
#include <string>

int main() {
    // === 출력 (cout) ===
    std::cout << "=== 표준 출력 ===" << std::endl;
    std::cout << "Hello, World!" << std::endl;
    std::cout << "숫자: " << 42 << ", 실수: " << 3.14 << std::endl;

    // 줄바꿈 없이 출력
    std::cout << "줄바꿈 없이 ";
    std::cout << "연결됩니다." << std::endl;

    // === 입력 (cin) ===
    std::cout << "\n=== 표준 입력 ===" << std::endl;

    // 정수 입력
    int age;
    std::cout << "나이 입력: ";
    std::cin >> age;
    std::cout << "입력한 나이: " << age << std::endl;

    // 문자열 입력 (공백 전까지)
    std::string name;
    std::cout << "이름 입력: ";
    std::cin >> name;
    std::cout << "입력한 이름: " << name << std::endl;

    // 한 줄 전체 입력
    std::cin.ignore();  // 버퍼 비우기
    std::string line;
    std::cout << "한 줄 입력: ";
    std::getline(std::cin, line);
    std::cout << "입력한 내용: " << line << std::endl;

    return 0;
}
