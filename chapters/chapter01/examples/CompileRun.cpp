/**
 * Chapter 01 - 컴파일과 실행
 *
 * 컴파일: g++ -std=c++17 -o CompileRun CompileRun.cpp
 * 실행: ./CompileRun
 */
#include <iostream>

int main() {
    // 기본 출력
    std::cout << "=== 컴파일과 실행 테스트 ===" << std::endl;

    // 변수 선언과 출력
    int number = 42;
    std::cout << "숫자: " << number << std::endl;

    // 사용자 입력
    std::cout << "아무 숫자나 입력하세요: ";
    int input;
    std::cin >> input;
    std::cout << "입력한 숫자: " << input << std::endl;

    return 0;
}
