/**
 * Chapter 03 - 포인터 기초
 *
 * 컴파일: g++ -o PointerBasic PointerBasic.cpp
 * 실행: ./PointerBasic
 */
#include <iostream>

int main() {
    std::cout << "=== 포인터 기본 ===" << std::endl;

    int num = 42;
    int* ptr = &num;  // num의 주소를 저장

    std::cout << "num 값: " << num << std::endl;
    std::cout << "num 주소 (&num): " << &num << std::endl;
    std::cout << "ptr 값 (주소): " << ptr << std::endl;
    std::cout << "ptr 역참조 (*ptr): " << *ptr << std::endl;

    // 포인터로 값 변경
    *ptr = 100;
    std::cout << "\n*ptr = 100 후:" << std::endl;
    std::cout << "num 값: " << num << std::endl;

    std::cout << "\n=== 포인터 연산 ===" << std::endl;

    int arr[] = {10, 20, 30, 40, 50};
    int* arrPtr = arr;  // 배열 이름은 첫 요소의 주소

    std::cout << "arr[0]: " << *arrPtr << std::endl;
    std::cout << "arr[1]: " << *(arrPtr + 1) << std::endl;
    std::cout << "arr[2]: " << *(arrPtr + 2) << std::endl;

    std::cout << "\n=== 널 포인터 ===" << std::endl;

    int* nullPtr = nullptr;
    if (nullPtr == nullptr) {
        std::cout << "포인터가 nullptr입니다." << std::endl;
    }

    std::cout << "\n=== 게임에서 활용 ===" << std::endl;

    // 플레이어 위치를 포인터로 참조
    float playerX = 100.0f;
    float playerY = 200.0f;
    float* posX = &playerX;
    float* posY = &playerY;

    std::cout << "플레이어 위치: (" << *posX << ", " << *posY << ")" << std::endl;

    // 이동
    *posX += 50.0f;
    *posY += 30.0f;
    std::cout << "이동 후: (" << playerX << ", " << playerY << ")" << std::endl;

    return 0;
}
