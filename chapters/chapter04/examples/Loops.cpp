/**
 * Chapter 04 - 반복문
 *
 * 컴파일: g++ -o Loops Loops.cpp
 * 실행: ./Loops
 */
#include <iostream>
#include <vector>
#include <string>

int main() {
    std::cout << "=== for 문 ===" << std::endl;

    // 기본 for
    for (int i = 0; i < 5; i++) {
        std::cout << "카운트: " << i << std::endl;
    }

    // 배열 순회
    std::cout << "\n배열 순회:" << std::endl;
    int scores[] = {85, 90, 78, 92, 88};
    for (int i = 0; i < 5; i++) {
        std::cout << "점수[" << i << "]: " << scores[i] << std::endl;
    }

    // 범위 기반 for (C++11)
    std::cout << "\n범위 기반 for:" << std::endl;
    std::vector<std::string> items = {"검", "방패", "물약"};
    for (const auto& item : items) {
        std::cout << "아이템: " << item << std::endl;
    }

    std::cout << "\n=== while 문 ===" << std::endl;

    int count = 3;
    while (count > 0) {
        std::cout << "카운트다운: " << count << std::endl;
        count--;
    }
    std::cout << "발사!" << std::endl;

    std::cout << "\n=== do-while 문 ===" << std::endl;

    int input;
    do {
        std::cout << "1~5 사이 숫자를 입력하세요: ";
        input = 3;  // 실제로는 std::cin >> input;
        std::cout << "(예시로 3 입력)" << std::endl;
    } while (input < 1 || input > 5);
    std::cout << "유효한 입력: " << input << std::endl;

    std::cout << "\n=== 게임 루프 예시 ===" << std::endl;

    bool isRunning = true;
    int frame = 0;

    while (isRunning) {
        // 입력 처리
        // 업데이트
        // 렌더링

        frame++;
        std::cout << "프레임: " << frame << std::endl;

        if (frame >= 5) {
            isRunning = false;  // 5프레임 후 종료
        }
    }
    std::cout << "게임 종료" << std::endl;

    return 0;
}
