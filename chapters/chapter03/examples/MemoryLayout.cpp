/**
 * Chapter 03 - 메모리 구조
 *
 * 컴파일: g++ -o MemoryLayout MemoryLayout.cpp
 * 실행: ./MemoryLayout
 */
#include <iostream>

// 전역 변수 (데이터 영역)
int globalVar = 100;

void showStackAddress() {
    int localInFunc = 30;
    std::cout << "함수 내 지역 변수 주소: " << &localInFunc << std::endl;
}

int main() {
    std::cout << "=== 메모리 영역 ===" << std::endl;

    // 스택 (지역 변수)
    int localVar = 10;

    // 힙 (동적 할당)
    int* heapVar = new int(20);

    std::cout << "전역 변수 (데이터): " << &globalVar << std::endl;
    std::cout << "지역 변수 (스택): " << &localVar << std::endl;
    std::cout << "동적 할당 (힙): " << heapVar << std::endl;

    std::cout << "\n=== 스택 메모리 ===" << std::endl;
    showStackAddress();

    int stackVar1 = 1;
    int stackVar2 = 2;
    int stackVar3 = 3;
    std::cout << "stackVar1 주소: " << &stackVar1 << std::endl;
    std::cout << "stackVar2 주소: " << &stackVar2 << std::endl;
    std::cout << "stackVar3 주소: " << &stackVar3 << std::endl;
    std::cout << "(스택은 높은 주소에서 낮은 주소로 자람)" << std::endl;

    std::cout << "\n=== 힙 메모리 (동적 할당) ===" << std::endl;

    // 단일 변수 할당
    int* singleVar = new int(42);
    std::cout << "단일 변수: " << *singleVar << std::endl;

    // 배열 할당
    int* arr = new int[5];
    for (int i = 0; i < 5; i++) {
        arr[i] = i * 10;
    }
    std::cout << "배열: ";
    for (int i = 0; i < 5; i++) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;

    // 메모리 해제 (중요!)
    delete singleVar;
    delete[] arr;
    delete heapVar;

    std::cout << "\n메모리 해제 완료 (delete 사용)" << std::endl;

    return 0;
}
