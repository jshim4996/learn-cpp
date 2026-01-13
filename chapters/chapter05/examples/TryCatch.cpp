/**
 * Chapter 05 - try-catch 구문
 *
 * 컴파일: g++ -o TryCatch TryCatch.cpp
 * 실행: ./TryCatch
 */
#include <iostream>
#include <stdexcept>
#include <vector>

int main() {
    std::cout << "=== 기본 try-catch ===" << std::endl;

    try {
        int a = 10;
        int b = 0;

        if (b == 0) {
            throw std::runtime_error("0으로 나눌 수 없습니다!");
        }

        int result = a / b;
        std::cout << "결과: " << result << std::endl;

    } catch (const std::runtime_error& e) {
        std::cout << "에러 발생: " << e.what() << std::endl;
    }

    std::cout << "\n=== 여러 예외 타입 처리 ===" << std::endl;

    try {
        std::vector<int> vec = {1, 2, 3};

        // 범위 초과 접근
        std::cout << vec.at(10) << std::endl;

    } catch (const std::out_of_range& e) {
        std::cout << "범위 초과: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cout << "일반 예외: " << e.what() << std::endl;
    } catch (...) {
        std::cout << "알 수 없는 예외" << std::endl;
    }

    std::cout << "\n=== 메모리 할당 예외 ===" << std::endl;

    try {
        // 매우 큰 배열 할당 시도 (실패할 수 있음)
        // int* arr = new int[1000000000000];

        // 대신 작은 배열로 테스트
        int* arr = new int[100];
        std::cout << "메모리 할당 성공" << std::endl;
        delete[] arr;

    } catch (const std::bad_alloc& e) {
        std::cout << "메모리 할당 실패: " << e.what() << std::endl;
    }

    std::cout << "\n=== 게임에서 활용 ===" << std::endl;

    auto loadTexture = [](const std::string& path) -> bool {
        // 파일 로드 시뮬레이션
        if (path.empty()) {
            throw std::invalid_argument("파일 경로가 비어있습니다");
        }
        if (path.find(".png") == std::string::npos) {
            throw std::runtime_error("지원하지 않는 파일 형식");
        }
        return true;
    };

    try {
        loadTexture("player.png");
        std::cout << "텍스처 로드 성공" << std::endl;

        loadTexture("enemy.jpg");  // 에러 발생

    } catch (const std::exception& e) {
        std::cout << "텍스처 로드 실패: " << e.what() << std::endl;
        std::cout << "기본 텍스처를 사용합니다." << std::endl;
    }

    std::cout << "\n프로그램 정상 종료" << std::endl;

    return 0;
}
