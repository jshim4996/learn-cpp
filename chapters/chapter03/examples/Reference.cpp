/**
 * Chapter 03 - 레퍼런스 변수
 *
 * 컴파일: g++ -o Reference Reference.cpp
 * 실행: ./Reference
 */
#include <iostream>
#include <string>

// 레퍼런스로 swap
void swap(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

// const 레퍼런스 (읽기 전용)
void printInfo(const std::string& name, const int& hp) {
    std::cout << name << " HP: " << hp << std::endl;
    // hp = 100;  // 에러! const라서 수정 불가
}

// 레퍼런스 반환
int& getElement(int arr[], int index) {
    return arr[index];
}

int main() {
    std::cout << "=== 레퍼런스 기본 ===" << std::endl;

    int num = 42;
    int& ref = num;  // num의 별명

    std::cout << "num: " << num << std::endl;
    std::cout << "ref: " << ref << std::endl;
    std::cout << "num 주소: " << &num << std::endl;
    std::cout << "ref 주소: " << &ref << " (동일!)" << std::endl;

    // 레퍼런스로 값 변경
    ref = 100;
    std::cout << "\nref = 100 후:" << std::endl;
    std::cout << "num: " << num << " (변경됨)" << std::endl;

    std::cout << "\n=== 레퍼런스로 swap ===" << std::endl;

    int a = 10, b = 20;
    std::cout << "교환 전: a=" << a << ", b=" << b << std::endl;
    swap(a, b);
    std::cout << "교환 후: a=" << a << ", b=" << b << std::endl;

    std::cout << "\n=== const 레퍼런스 ===" << std::endl;

    std::string playerName = "용사";
    int playerHp = 100;
    printInfo(playerName, playerHp);  // 복사 없이 전달, 수정 불가

    std::cout << "\n=== 레퍼런스 반환 ===" << std::endl;

    int arr[] = {10, 20, 30, 40, 50};
    std::cout << "변경 전 arr[2]: " << arr[2] << std::endl;
    getElement(arr, 2) = 999;  // 레퍼런스 반환이라 대입 가능
    std::cout << "변경 후 arr[2]: " << arr[2] << std::endl;

    std::cout << "\n=== 포인터 vs 레퍼런스 ===" << std::endl;
    std::cout << "포인터: null 가능, 재할당 가능, * -> 사용" << std::endl;
    std::cout << "레퍼런스: null 불가, 재할당 불가, 일반 변수처럼 사용" << std::endl;

    return 0;
}
