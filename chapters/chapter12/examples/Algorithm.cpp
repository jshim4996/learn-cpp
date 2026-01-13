/**
 * Chapter 12 - STL 알고리즘
 *
 * 컴파일: g++ -std=c++17 -o Algorithm Algorithm.cpp
 * 실행: ./Algorithm
 */
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <random>
#include <string>

struct Enemy {
    std::string name;
    int hp;
    int damage;
    float distance;  // 플레이어와의 거리
};

int main() {
    std::cout << "=== 탐색 알고리즘 ===" << std::endl;

    std::vector<int> numbers = {5, 2, 8, 1, 9, 3, 7, 4, 6};

    // find - 값 찾기
    auto it = std::find(numbers.begin(), numbers.end(), 7);
    if (it != numbers.end()) {
        std::cout << "Found 7 at index: " << std::distance(numbers.begin(), it) << std::endl;
    }

    // find_if - 조건으로 찾기
    auto evenIt = std::find_if(numbers.begin(), numbers.end(),
        [](int n) { return n % 2 == 0; });
    if (evenIt != numbers.end()) {
        std::cout << "First even number: " << *evenIt << std::endl;
    }

    // count / count_if
    int count = std::count_if(numbers.begin(), numbers.end(),
        [](int n) { return n > 5; });
    std::cout << "Numbers greater than 5: " << count << std::endl;

    // any_of / all_of / none_of
    bool hasNegative = std::any_of(numbers.begin(), numbers.end(),
        [](int n) { return n < 0; });
    std::cout << "Has negative: " << (hasNegative ? "yes" : "no") << std::endl;

    bool allPositive = std::all_of(numbers.begin(), numbers.end(),
        [](int n) { return n > 0; });
    std::cout << "All positive: " << (allPositive ? "yes" : "no") << std::endl;

    std::cout << "\n=== 정렬 알고리즘 ===" << std::endl;

    std::vector<int> sortData = {5, 2, 8, 1, 9, 3, 7};

    // sort - 기본 오름차순
    std::sort(sortData.begin(), sortData.end());
    std::cout << "Sorted ascending: ";
    for (int n : sortData) std::cout << n << " ";
    std::cout << std::endl;

    // sort - 내림차순
    std::sort(sortData.begin(), sortData.end(), std::greater<int>());
    std::cout << "Sorted descending: ";
    for (int n : sortData) std::cout << n << " ";
    std::cout << std::endl;

    // partial_sort - 상위 N개만
    std::vector<int> scores = {65, 92, 78, 85, 43, 98, 72, 88};
    std::partial_sort(scores.begin(), scores.begin() + 3, scores.end(), std::greater<int>());
    std::cout << "Top 3 scores: ";
    for (int i = 0; i < 3; i++) std::cout << scores[i] << " ";
    std::cout << std::endl;

    // nth_element - N번째 요소만 정확한 위치에
    std::vector<int> median = {5, 2, 8, 1, 9, 3, 7};
    size_t mid = median.size() / 2;
    std::nth_element(median.begin(), median.begin() + mid, median.end());
    std::cout << "Median value: " << median[mid] << std::endl;

    std::cout << "\n=== 변환 알고리즘 ===" << std::endl;

    std::vector<int> original = {1, 2, 3, 4, 5};

    // transform - 변환
    std::vector<int> doubled(original.size());
    std::transform(original.begin(), original.end(), doubled.begin(),
        [](int n) { return n * 2; });
    std::cout << "Doubled: ";
    for (int n : doubled) std::cout << n << " ";
    std::cout << std::endl;

    // for_each - 각 요소에 함수 적용
    std::cout << "Squares: ";
    std::for_each(original.begin(), original.end(),
        [](int n) { std::cout << n * n << " "; });
    std::cout << std::endl;

    // fill - 채우기
    std::vector<int> filled(5);
    std::fill(filled.begin(), filled.end(), 42);
    std::cout << "Filled: ";
    for (int n : filled) std::cout << n << " ";
    std::cout << std::endl;

    // generate - 생성
    std::vector<int> generated(5);
    int counter = 0;
    std::generate(generated.begin(), generated.end(), [&counter]() { return counter++; });
    std::cout << "Generated: ";
    for (int n : generated) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "\n=== 수치 알고리즘 ===" << std::endl;

    std::vector<int> values = {10, 20, 30, 40, 50};

    // accumulate - 합계
    int sum = std::accumulate(values.begin(), values.end(), 0);
    std::cout << "Sum: " << sum << std::endl;

    // 곱
    int product = std::accumulate(values.begin(), values.end(), 1, std::multiplies<int>());
    std::cout << "Product: " << product << std::endl;

    // 평균
    double average = static_cast<double>(sum) / values.size();
    std::cout << "Average: " << average << std::endl;

    // min/max
    auto [minIt, maxIt] = std::minmax_element(values.begin(), values.end());
    std::cout << "Min: " << *minIt << ", Max: " << *maxIt << std::endl;

    std::cout << "\n=== 집합 알고리즘 ===" << std::endl;

    std::vector<int> setA = {1, 2, 3, 4, 5};
    std::vector<int> setB = {3, 4, 5, 6, 7};
    std::vector<int> result;

    // 교집합
    result.clear();
    std::set_intersection(setA.begin(), setA.end(), setB.begin(), setB.end(),
        std::back_inserter(result));
    std::cout << "Intersection: ";
    for (int n : result) std::cout << n << " ";
    std::cout << std::endl;

    // 합집합
    result.clear();
    std::set_union(setA.begin(), setA.end(), setB.begin(), setB.end(),
        std::back_inserter(result));
    std::cout << "Union: ";
    for (int n : result) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "\n=== 게임에서 활용 ===" << std::endl;

    std::vector<Enemy> enemies = {
        {"Goblin", 30, 10, 5.0f},
        {"Orc", 80, 25, 12.0f},
        {"Slime", 15, 5, 3.0f},
        {"Troll", 150, 40, 20.0f},
        {"Imp", 20, 8, 8.0f}
    };

    // 가장 가까운 적 찾기
    auto nearest = std::min_element(enemies.begin(), enemies.end(),
        [](const Enemy& a, const Enemy& b) { return a.distance < b.distance; });
    std::cout << "Nearest enemy: " << nearest->name << " (dist: " << nearest->distance << ")" << std::endl;

    // 가장 강한 적 찾기
    auto strongest = std::max_element(enemies.begin(), enemies.end(),
        [](const Enemy& a, const Enemy& b) { return a.hp < b.hp; });
    std::cout << "Strongest enemy: " << strongest->name << " (HP: " << strongest->hp << ")" << std::endl;

    // 거리순 정렬
    std::sort(enemies.begin(), enemies.end(),
        [](const Enemy& a, const Enemy& b) { return a.distance < b.distance; });
    std::cout << "\nEnemies by distance:" << std::endl;
    for (const auto& e : enemies) {
        std::cout << "  " << e.name << " - " << e.distance << "m" << std::endl;
    }

    // 사정거리 내 적 (10m 이내)
    float attackRange = 10.0f;
    auto inRange = std::count_if(enemies.begin(), enemies.end(),
        [attackRange](const Enemy& e) { return e.distance <= attackRange; });
    std::cout << "\nEnemies in range (" << attackRange << "m): " << inRange << std::endl;

    // 총 데미지 계산
    int totalDamage = std::accumulate(enemies.begin(), enemies.end(), 0,
        [](int sum, const Enemy& e) { return sum + e.damage; });
    std::cout << "Total enemy damage: " << totalDamage << std::endl;

    // 셔플 (랜덤 순서)
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(enemies.begin(), enemies.end(), gen);
    std::cout << "\nShuffled order:" << std::endl;
    for (const auto& e : enemies) {
        std::cout << "  " << e.name << std::endl;
    }

    return 0;
}
