# Chapter 12. STL의 컨테이너와 알고리즘

> STL로 자료구조와 알고리즘을 쉽게 사용

---

## 학습 목표
- 주요 컨테이너 사용법 (vector, map, set 등)
- 반복자 이해
- STL 알고리즘 활용

---

## 12-1. 컨테이너와 반복자

### vector (동적 배열)
```cpp
#include <vector>

std::vector<int> scores;
scores.push_back(100);
scores.push_back(85);
scores.push_back(92);

// 접근
int first = scores[0];
int last = scores.back();

// 크기
size_t size = scores.size();
bool isEmpty = scores.empty();

// 순회
for (int score : scores) {
    std::cout << score << std::endl;
}

// 삭제
scores.erase(scores.begin() + 1);  // 두 번째 요소 삭제
scores.clear();  // 전체 삭제
```

### map (키-값 저장소)
```cpp
#include <map>

std::map<std::string, int> inventory;
inventory["sword"] = 1;
inventory["potion"] = 5;

// 접근
int potionCount = inventory["potion"];

// 존재 확인
if (inventory.find("shield") != inventory.end()) {
    // 있음
}

// 순회
for (const auto& [item, count] : inventory) {
    std::cout << item << ": " << count << std::endl;
}
```

### unordered_map (해시맵)
```cpp
#include <unordered_map>

// map보다 빠름 (O(1) vs O(log n))
std::unordered_map<std::string, int> items;
items["gold"] = 1000;
```

### set (집합)
```cpp
#include <set>

std::set<int> visited;
visited.insert(1);
visited.insert(2);
visited.insert(1);  // 중복 무시

// 존재 확인
if (visited.count(1) > 0) { /* 있음 */ }
```

### 반복자 (Iterator)
```cpp
std::vector<int> nums = {1, 2, 3, 4, 5};

// 반복자로 순회
for (auto it = nums.begin(); it != nums.end(); ++it) {
    std::cout << *it << std::endl;
}

// 역순
for (auto it = nums.rbegin(); it != nums.rend(); ++it) {
    std::cout << *it << std::endl;
}
```

---

## 12-2. 알고리즘

### 정렬
```cpp
#include <algorithm>

std::vector<int> scores = {85, 92, 78, 100, 65};

// 오름차순
std::sort(scores.begin(), scores.end());

// 내림차순
std::sort(scores.begin(), scores.end(), std::greater<int>());

// 커스텀 정렬
std::sort(scores.begin(), scores.end(), [](int a, int b) {
    return a > b;  // 내림차순
});
```

### 검색
```cpp
std::vector<int> nums = {1, 2, 3, 4, 5};

// 찾기
auto it = std::find(nums.begin(), nums.end(), 3);
if (it != nums.end()) {
    std::cout << "찾음: " << *it << std::endl;
}

// 이진 검색 (정렬된 상태에서)
bool found = std::binary_search(nums.begin(), nums.end(), 3);
```

### 변환과 필터
```cpp
std::vector<int> nums = {1, 2, 3, 4, 5};

// 조건에 맞는 것만
std::vector<int> evens;
std::copy_if(nums.begin(), nums.end(), std::back_inserter(evens),
    [](int n) { return n % 2 == 0; });

// 변환
std::vector<int> doubled;
std::transform(nums.begin(), nums.end(), std::back_inserter(doubled),
    [](int n) { return n * 2; });
```

### 기타 유용한 알고리즘
```cpp
// 최대/최소
auto maxIt = std::max_element(nums.begin(), nums.end());
auto minIt = std::min_element(nums.begin(), nums.end());

// 합계
int sum = std::accumulate(nums.begin(), nums.end(), 0);

// 개수
int count = std::count_if(nums.begin(), nums.end(), [](int n) { return n > 3; });

// 셔플
std::random_device rd;
std::mt19937 g(rd());
std::shuffle(nums.begin(), nums.end(), g);
```

---

## 실무 포인트
> 게임에서 vector는 엔티티 목록, map은 인벤토리에 필수.
> 적 정렬, 아이템 검색 등에 STL 알고리즘 활용.

---

## 예제 파일
- `examples/Vector.cpp` - vector 컨테이너
- `examples/Map.cpp` - map 컨테이너
- `examples/Iterator.cpp` - 반복자
- `examples/Algorithm.cpp` - 알고리즘

---

## 다음 단계
→ Chapter 13: 모던 C++에 추가된 기능
