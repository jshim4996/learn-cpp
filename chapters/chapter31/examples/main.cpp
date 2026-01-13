/**
 * Chapter 31 - 횡스크롤 액션 게임 (산나비 스타일)
 *
 * 메인 진입점
 *
 * 컴파일: g++ -std=c++17 main.cpp Game.cpp Player.cpp Enemy.cpp Stage.cpp -o SideScrollAction
 */
#include <iostream>
#include <memory>
#include "Game.h"

int main() {
    std::cout << "=== 횡스크롤 액션 게임 ===" << std::endl;
    std::cout << "산나비 스타일 프로젝트" << std::endl;

    try {
        // 게임 인스턴스 생성
        Game game;

        // 게임 초기화
        if (!game.init("Side Scroll Action", 800, 600)) {
            std::cerr << "Failed to initialize game!" << std::endl;
            return 1;
        }

        std::cout << "\n게임 초기화 완료!" << std::endl;
        std::cout << "조작법:" << std::endl;
        std::cout << "  화살표 키: 이동" << std::endl;
        std::cout << "  Z: 점프" << std::endl;
        std::cout << "  X: 공격" << std::endl;
        std::cout << "  ESC: 일시정지" << std::endl;

        // 게임 루프 실행
        game.run();

        std::cout << "\n게임 종료!" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
