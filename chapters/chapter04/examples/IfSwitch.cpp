/**
 * Chapter 04 - 조건문
 *
 * 컴파일: g++ -o IfSwitch IfSwitch.cpp
 * 실행: ./IfSwitch
 */
#include <iostream>
#include <string>

int main() {
    std::cout << "=== if 문 ===" << std::endl;

    int hp = 30;

    if (hp <= 0) {
        std::cout << "Game Over!" << std::endl;
    } else if (hp < 30) {
        std::cout << "위험! HP가 낮습니다." << std::endl;
    } else if (hp < 50) {
        std::cout << "주의! HP를 확인하세요." << std::endl;
    } else {
        std::cout << "HP 상태 양호" << std::endl;
    }

    std::cout << "\n=== 삼항 연산자 ===" << std::endl;

    int playerHp = 25;
    std::string status = (playerHp > 30) ? "안전" : "위험";
    std::cout << "HP: " << playerHp << " → 상태: " << status << std::endl;

    // 중첩 삼항 연산자
    std::string grade = (playerHp >= 80) ? "A" :
                        (playerHp >= 60) ? "B" :
                        (playerHp >= 40) ? "C" : "D";
    std::cout << "등급: " << grade << std::endl;

    std::cout << "\n=== switch 문 ===" << std::endl;

    int menuChoice = 2;

    switch (menuChoice) {
        case 1:
            std::cout << "게임 시작" << std::endl;
            break;
        case 2:
            std::cout << "설정" << std::endl;
            break;
        case 3:
            std::cout << "종료" << std::endl;
            break;
        default:
            std::cout << "잘못된 선택" << std::endl;
    }

    std::cout << "\n=== 게임 상태 예시 ===" << std::endl;

    enum class GameState { Menu, Playing, Paused, GameOver };
    GameState state = GameState::Playing;

    switch (state) {
        case GameState::Menu:
            std::cout << "메뉴 화면" << std::endl;
            break;
        case GameState::Playing:
            std::cout << "게임 진행 중" << std::endl;
            break;
        case GameState::Paused:
            std::cout << "일시 정지" << std::endl;
            break;
        case GameState::GameOver:
            std::cout << "게임 오버" << std::endl;
            break;
    }

    return 0;
}
