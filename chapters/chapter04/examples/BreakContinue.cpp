/**
 * Chapter 04 - break/continue
 *
 * 컴파일: g++ -o BreakContinue BreakContinue.cpp
 * 실행: ./BreakContinue
 */
#include <iostream>
#include <vector>

int main() {
    std::cout << "=== break ===" << std::endl;

    // 특정 조건에서 루프 탈출
    for (int i = 0; i < 10; i++) {
        if (i == 5) {
            std::cout << "5에서 break!" << std::endl;
            break;
        }
        std::cout << "i = " << i << std::endl;
    }

    std::cout << "\n=== continue ===" << std::endl;

    // 특정 조건 건너뛰기
    for (int i = 0; i < 10; i++) {
        if (i % 2 == 0) {
            continue;  // 짝수 건너뛰기
        }
        std::cout << "홀수: " << i << std::endl;
    }

    std::cout << "\n=== 게임에서 활용: 적 검색 ===" << std::endl;

    struct Enemy {
        std::string name;
        int hp;
        bool isAlive() { return hp > 0; }
    };

    std::vector<Enemy> enemies = {
        {"고블린", 0},
        {"오크", 50},
        {"슬라임", 0},
        {"드래곤", 100}
    };

    // 살아있는 첫 번째 적 찾기
    Enemy* target = nullptr;
    for (auto& enemy : enemies) {
        if (!enemy.isAlive()) {
            continue;  // 죽은 적 건너뛰기
        }
        target = &enemy;
        std::cout << "타겟 발견: " << enemy.name << std::endl;
        break;  // 찾으면 종료
    }

    std::cout << "\n=== 중첩 루프 탈출 ===" << std::endl;

    bool found = false;
    int targetX = -1, targetY = -1;

    // 2D 맵에서 아이템 찾기
    int map[3][3] = {
        {0, 0, 0},
        {0, 1, 0},  // (1,1)에 아이템
        {0, 0, 0}
    };

    for (int y = 0; y < 3 && !found; y++) {
        for (int x = 0; x < 3 && !found; x++) {
            if (map[y][x] == 1) {
                targetX = x;
                targetY = y;
                found = true;
            }
        }
    }

    if (found) {
        std::cout << "아이템 발견: (" << targetX << ", " << targetY << ")" << std::endl;
    }

    return 0;
}
