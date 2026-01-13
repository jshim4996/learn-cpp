/**
 * Chapter 12 - vector 컨테이너
 *
 * 컴파일: g++ -std=c++17 -o Vector Vector.cpp
 * 실행: ./Vector
 */
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

// 게임 오브젝트 구조체
struct GameObject {
    std::string name;
    float x, y;
    bool active;

    GameObject(const std::string& n, float px, float py)
        : name(n), x(px), y(py), active(true) {}
};

int main() {
    std::cout << "=== vector 기본 ===" << std::endl;

    // 생성
    std::vector<int> scores;
    std::vector<int> initialScores = {100, 85, 92, 78, 95};
    std::vector<int> zeros(5, 0);  // 5개의 0

    std::cout << "Initial scores: ";
    for (int s : initialScores) std::cout << s << " ";
    std::cout << std::endl;

    // 요소 추가
    scores.push_back(100);
    scores.push_back(200);
    scores.push_back(300);

    std::cout << "Scores after push_back: ";
    for (int s : scores) std::cout << s << " ";
    std::cout << std::endl;

    // 요소 접근
    std::cout << "First: " << scores.front() << std::endl;
    std::cout << "Last: " << scores.back() << std::endl;
    std::cout << "At index 1: " << scores[1] << std::endl;
    std::cout << "At(1) with bounds check: " << scores.at(1) << std::endl;

    std::cout << "\n=== vector 크기 관리 ===" << std::endl;

    std::cout << "Size: " << scores.size() << std::endl;
    std::cout << "Capacity: " << scores.capacity() << std::endl;
    std::cout << "Empty: " << (scores.empty() ? "yes" : "no") << std::endl;

    // 메모리 예약 (재할당 방지)
    std::vector<int> enemies;
    enemies.reserve(100);  // 100개 공간 미리 확보
    std::cout << "After reserve(100): capacity = " << enemies.capacity() << std::endl;

    // 크기 변경
    scores.resize(5);  // 5개로 변경 (새 요소는 0)
    std::cout << "After resize(5): size = " << scores.size() << std::endl;

    std::cout << "\n=== vector 수정 ===" << std::endl;

    std::vector<int> nums = {1, 2, 3, 4, 5};

    // 요소 제거
    nums.pop_back();  // 마지막 요소 제거
    std::cout << "After pop_back: ";
    for (int n : nums) std::cout << n << " ";
    std::cout << std::endl;

    // 특정 위치에 삽입
    nums.insert(nums.begin() + 2, 99);  // index 2에 99 삽입
    std::cout << "After insert at 2: ";
    for (int n : nums) std::cout << n << " ";
    std::cout << std::endl;

    // 특정 위치 삭제
    nums.erase(nums.begin() + 2);  // index 2 삭제
    std::cout << "After erase at 2: ";
    for (int n : nums) std::cout << n << " ";
    std::cout << std::endl;

    // 전체 삭제
    std::vector<int> temp = {1, 2, 3};
    temp.clear();
    std::cout << "After clear: size = " << temp.size() << std::endl;

    std::cout << "\n=== vector 순회 ===" << std::endl;

    std::vector<std::string> items = {"Sword", "Shield", "Potion"};

    // 범위 기반 for
    std::cout << "Range-based for: ";
    for (const auto& item : items) {
        std::cout << item << " ";
    }
    std::cout << std::endl;

    // 인덱스 기반
    std::cout << "Index-based: ";
    for (size_t i = 0; i < items.size(); i++) {
        std::cout << items[i] << " ";
    }
    std::cout << std::endl;

    // 반복자
    std::cout << "Iterator: ";
    for (auto it = items.begin(); it != items.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== 게임에서 활용 ===" << std::endl;

    // 게임 오브젝트 관리
    std::vector<GameObject> gameObjects;
    gameObjects.reserve(100);  // 성능 최적화

    gameObjects.emplace_back("Player", 100, 200);
    gameObjects.emplace_back("Enemy1", 300, 200);
    gameObjects.emplace_back("Enemy2", 400, 200);
    gameObjects.emplace_back("Coin", 250, 150);

    std::cout << "Game objects:" << std::endl;
    for (const auto& obj : gameObjects) {
        std::cout << "  " << obj.name << " at (" << obj.x << ", " << obj.y << ")" << std::endl;
    }

    // 비활성 오브젝트 제거 (erase-remove idiom)
    gameObjects[1].active = false;  // Enemy1 비활성화

    gameObjects.erase(
        std::remove_if(gameObjects.begin(), gameObjects.end(),
            [](const GameObject& obj) { return !obj.active; }),
        gameObjects.end()
    );

    std::cout << "\nAfter removing inactive:" << std::endl;
    for (const auto& obj : gameObjects) {
        std::cout << "  " << obj.name << std::endl;
    }

    // 거리 기반 정렬
    float playerX = 100, playerY = 200;

    std::sort(gameObjects.begin(), gameObjects.end(),
        [playerX, playerY](const GameObject& a, const GameObject& b) {
            float distA = (a.x - playerX) * (a.x - playerX) + (a.y - playerY) * (a.y - playerY);
            float distB = (b.x - playerX) * (b.x - playerX) + (b.y - playerY) * (b.y - playerY);
            return distA < distB;
        }
    );

    std::cout << "\nSorted by distance from player:" << std::endl;
    for (const auto& obj : gameObjects) {
        float dist = std::sqrt((obj.x - playerX) * (obj.x - playerX) +
                               (obj.y - playerY) * (obj.y - playerY));
        std::cout << "  " << obj.name << " (dist: " << dist << ")" << std::endl;
    }

    // 2D 벡터 (타일맵)
    std::cout << "\n=== 2D vector (Tilemap) ===" << std::endl;

    std::vector<std::vector<int>> tilemap = {
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    };

    std::cout << "Tilemap (1=wall, 0=floor):" << std::endl;
    for (const auto& row : tilemap) {
        for (int tile : row) {
            std::cout << (tile == 1 ? "#" : ".") << " ";
        }
        std::cout << std::endl;
    }

    return 0;
}
