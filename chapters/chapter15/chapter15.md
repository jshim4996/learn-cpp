# Chapter 15. 새로운 구문 1

> 튜플, 범위 기반 for, 람다 표현식

---

## 학습 목표
- 튜플과 구조적 바인딩 사용
- 범위 기반 for 문 활용
- 람다 표현식 작성

---

## 15-1. 튜플과 구조적 바인딩

### std::tuple
```cpp
#include <tuple>

// 여러 값 묶기
std::tuple<int, std::string, double> player = {100, "Hero", 3.5};

// 접근
int hp = std::get<0>(player);
std::string name = std::get<1>(player);

// 함수에서 여러 값 반환
std::tuple<int, int> getPosition() {
    return {100, 200};
}
```

### 구조적 바인딩 (C++17)
```cpp
// 튜플 분해
auto [x, y] = getPosition();
std::cout << x << ", " << y << std::endl;

// pair 분해
std::map<std::string, int> items;
for (auto& [name, count] : items) {
    std::cout << name << ": " << count << std::endl;
}

// 배열 분해
int arr[] = {1, 2, 3};
auto [a, b, c] = arr;

// 구조체 분해
struct Point { int x, y; };
Point p = {10, 20};
auto [px, py] = p;
```

---

## 15-2. 범위 기반 for 문

### 기본 사용
```cpp
std::vector<int> nums = {1, 2, 3, 4, 5};

// 값 복사
for (int n : nums) {
    std::cout << n << std::endl;
}

// 참조 (수정 가능)
for (int& n : nums) {
    n *= 2;
}

// const 참조 (읽기 전용, 복사 방지)
for (const int& n : nums) {
    std::cout << n << std::endl;
}

// auto 사용
for (auto& n : nums) {
    n *= 2;
}
```

### 게임에서의 활용
```cpp
// 엔티티 업데이트
for (auto& entity : entities) {
    entity->update();
}

// 충돌 체크
for (auto& enemy : enemies) {
    if (player.collidesWith(enemy)) {
        player.takeDamage(enemy.damage);
    }
}
```

---

## 15-3. 제어문의 초기화 구문

### if 초기화 (C++17)
```cpp
// 이전
auto it = map.find(key);
if (it != map.end()) {
    // 사용
}

// 현대
if (auto it = map.find(key); it != map.end()) {
    // it 사용
}
// it은 if 스코프 안에서만 유효
```

### switch 초기화
```cpp
switch (auto state = getState(); state) {
    case State::Idle:
        break;
    case State::Running:
        break;
}
```

---

## 15-4. 람다 표현식

### 기본 문법
```cpp
// [캡처](매개변수) -> 반환타입 { 본문 }

auto add = [](int a, int b) -> int {
    return a + b;
};

int result = add(3, 4);  // 7

// 반환 타입 생략 가능
auto multiply = [](int a, int b) { return a * b; };
```

### 캡처
```cpp
int x = 10;
int y = 20;

// 값 캡처
auto f1 = [x, y]() { return x + y; };

// 참조 캡처
auto f2 = [&x, &y]() { x++; y++; };

// 모든 변수 값 캡처
auto f3 = [=]() { return x + y; };

// 모든 변수 참조 캡처
auto f4 = [&]() { x++; y++; };

// 혼합
auto f5 = [=, &x]() { x++; return y; };
```

### 게임에서의 활용
```cpp
// 정렬
std::sort(enemies.begin(), enemies.end(),
    [](const Enemy& a, const Enemy& b) {
        return a.distance < b.distance;
    });

// 콜백
button.onClick([this]() {
    startGame();
});

// 조건 검색
auto it = std::find_if(items.begin(), items.end(),
    [](const Item& item) {
        return item.type == ItemType::Potion;
    });

// 타이머/지연 실행
scheduler.after(1000, [this]() {
    respawnPlayer();
});
```

---

## 실무 포인트
> 람다는 STL 알고리즘, 콜백, 이벤트 핸들러에 필수.
> 구조적 바인딩으로 코드 가독성 향상.

---

## 예제 파일
- `examples/Tuple.cpp` - 튜플과 구조적 바인딩
- `examples/RangeFor.cpp` - 범위 기반 for 문
- `examples/Lambda.cpp` - 람다 표현식

---

## 다음 단계
→ Chapter 16: 새로운 구문 2
