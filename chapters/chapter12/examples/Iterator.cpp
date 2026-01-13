/**
 * Chapter 12 - 반복자 (Iterator)
 *
 * 컴파일: g++ -std=c++17 -o Iterator Iterator.cpp
 * 실행: ./Iterator
 */
#include <iostream>
#include <vector>
#include <list>
#include <map>
#include <set>
#include <algorithm>
#include <iterator>
#include <numeric>

int main() {
    std::cout << "=== 반복자 기본 ===" << std::endl;

    std::vector<int> scores = {100, 85, 92, 78, 95};

    // begin/end 반복자
    std::vector<int>::iterator it = scores.begin();
    std::cout << "First element: " << *it << std::endl;

    // auto 사용 (권장)
    auto itAuto = scores.begin();
    std::cout << "Using auto: " << *itAuto << std::endl;

    // 반복자 이동
    ++it;
    std::cout << "After ++: " << *it << std::endl;

    it += 2;
    std::cout << "After += 2: " << *it << std::endl;

    // 거리 계산
    auto dist = std::distance(scores.begin(), it);
    std::cout << "Distance from begin: " << dist << std::endl;

    std::cout << "\n=== 반복자 종류 ===" << std::endl;

    // 정방향 반복자
    std::cout << "Forward iteration: ";
    for (auto it = scores.begin(); it != scores.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    // 역방향 반복자
    std::cout << "Reverse iteration: ";
    for (auto rit = scores.rbegin(); rit != scores.rend(); ++rit) {
        std::cout << *rit << " ";
    }
    std::cout << std::endl;

    // const 반복자
    const std::vector<int>& constScores = scores;
    std::cout << "Const iteration: ";
    for (auto cit = constScores.cbegin(); cit != constScores.cend(); ++cit) {
        std::cout << *cit << " ";
        // *cit = 10;  // 컴파일 에러!
    }
    std::cout << std::endl;

    std::cout << "\n=== 반복자로 수정 ===" << std::endl;

    std::vector<int> nums = {1, 2, 3, 4, 5};

    // 반복자로 값 수정
    for (auto it = nums.begin(); it != nums.end(); ++it) {
        *it *= 2;
    }
    std::cout << "After doubling: ";
    for (int n : nums) std::cout << n << " ";
    std::cout << std::endl;

    // 특정 요소 찾기
    auto found = std::find(nums.begin(), nums.end(), 6);
    if (found != nums.end()) {
        std::cout << "Found 6 at index: " << std::distance(nums.begin(), found) << std::endl;
    }

    // 특정 위치에 삽입
    auto insertPos = nums.begin() + 2;
    nums.insert(insertPos, 99);
    std::cout << "After insert at 2: ";
    for (int n : nums) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "\n=== 다양한 컨테이너와 반복자 ===" << std::endl;

    // list (양방향 반복자)
    std::list<std::string> inventory = {"Sword", "Shield", "Potion"};

    std::cout << "List: ";
    for (auto it = inventory.begin(); it != inventory.end(); ++it) {
        std::cout << *it << " ";
        // it += 2;  // 에러! 양방향은 랜덤 접근 안 됨
    }
    std::cout << std::endl;

    // map 반복자
    std::map<std::string, int> stats = {{"HP", 100}, {"MP", 50}, {"STR", 15}};

    std::cout << "Map: ";
    for (auto it = stats.begin(); it != stats.end(); ++it) {
        std::cout << it->first << "=" << it->second << " ";
    }
    std::cout << std::endl;

    // set 반복자
    std::set<int> uniqueScores = {100, 85, 92, 85, 100};  // 중복 제거됨

    std::cout << "Set (unique, sorted): ";
    for (auto it = uniqueScores.begin(); it != uniqueScores.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== 반복자와 알고리즘 ===" << std::endl;

    std::vector<int> data = {5, 2, 8, 1, 9, 3, 7, 4, 6};

    // 정렬
    std::sort(data.begin(), data.end());
    std::cout << "Sorted: ";
    for (int n : data) std::cout << n << " ";
    std::cout << std::endl;

    // 부분 정렬 (상위 3개만)
    std::vector<int> data2 = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    std::partial_sort(data2.begin(), data2.begin() + 3, data2.end(), std::greater<int>());
    std::cout << "Top 3: ";
    for (int i = 0; i < 3; i++) std::cout << data2[i] << " ";
    std::cout << std::endl;

    // 합계
    int sum = std::accumulate(data.begin(), data.end(), 0);
    std::cout << "Sum: " << sum << std::endl;

    // 개수 세기
    std::vector<int> rolls = {1, 3, 6, 6, 2, 6, 4, 1, 6};
    int sixes = std::count(rolls.begin(), rolls.end(), 6);
    std::cout << "Number of 6s: " << sixes << std::endl;

    std::cout << "\n=== 게임에서 활용 ===" << std::endl;

    // 게임 오브젝트 처리
    struct Enemy {
        std::string name;
        int hp;
        bool alive() const { return hp > 0; }
    };

    std::vector<Enemy> enemies = {
        {"Goblin", 30},
        {"Orc", 50},
        {"Slime", 10},
        {"Troll", 80}
    };

    // 데미지 적용
    std::cout << "Applying 25 damage to all enemies:" << std::endl;
    for (auto it = enemies.begin(); it != enemies.end(); ++it) {
        it->hp -= 25;
        std::cout << "  " << it->name << " HP: " << it->hp << std::endl;
    }

    // 죽은 적 제거 (erase-remove idiom)
    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(),
            [](const Enemy& e) { return !e.alive(); }),
        enemies.end()
    );

    std::cout << "Surviving enemies:" << std::endl;
    for (const auto& e : enemies) {
        std::cout << "  " << e.name << " (HP: " << e.hp << ")" << std::endl;
    }

    // 가장 약한 적 찾기
    auto weakest = std::min_element(enemies.begin(), enemies.end(),
        [](const Enemy& a, const Enemy& b) { return a.hp < b.hp; });

    if (weakest != enemies.end()) {
        std::cout << "Weakest enemy: " << weakest->name << std::endl;
    }

    // 출력 반복자
    std::cout << "\nUsing ostream_iterator: ";
    std::vector<int> output = {10, 20, 30, 40, 50};
    std::copy(output.begin(), output.end(), std::ostream_iterator<int>(std::cout, " "));
    std::cout << std::endl;

    return 0;
}
