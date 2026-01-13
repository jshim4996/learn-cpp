# Chapter 13. 모던 C++에 추가된 기능

> C++11 이후 추가된 현대적 기능들

---

## 학습 목표
- C++ 버전별 주요 특징 이해
- 현대적 C++ 스타일 습득

---

## 13-1. C++ 버전별 주요 특징

### C++11 (게임 체인저)
```cpp
// auto 타입 추론
auto x = 10;
auto name = std::string("Player");

// 범위 기반 for
for (auto& item : items) { }

// 람다 표현식
auto add = [](int a, int b) { return a + b; };

// nullptr
int* ptr = nullptr;

// 스마트 포인터
std::unique_ptr<Player> player = std::make_unique<Player>();

// move 시맨틱
std::vector<int> v2 = std::move(v1);
```

### C++14
```cpp
// 제네릭 람다
auto add = [](auto a, auto b) { return a + b; };

// 반환 타입 추론
auto multiply(int a, int b) {
    return a * b;
}

// 이진 리터럴
int binary = 0b1010;  // 10
```

### C++17
```cpp
// 구조적 바인딩
auto [x, y] = getPosition();
for (auto& [key, value] : map) { }

// if/switch 초기화
if (auto it = map.find(key); it != map.end()) { }

// std::optional
std::optional<int> findIndex(const std::string& name);

// std::filesystem
namespace fs = std::filesystem;
```

### C++20
```cpp
// 콘셉트 (Concepts)
template<typename T>
concept Numeric = std::is_arithmetic_v<T>;

template<Numeric T>
T add(T a, T b) { return a + b; }

// 범위 (Ranges)
auto evens = nums | std::views::filter([](int n) { return n % 2 == 0; });

// 3방향 비교 연산자
auto result = a <=> b;  // -1, 0, 1
```

---

## 13-2. 현대적 관점의 C++

### 권장 스타일

**스마트 포인터 사용**
```cpp
// 이전
Player* p = new Player();
delete p;

// 현대
auto p = std::make_unique<Player>();
// 자동 해제
```

**auto 활용**
```cpp
// 이전
std::vector<std::string>::iterator it = vec.begin();

// 현대
auto it = vec.begin();
```

**범위 기반 for**
```cpp
// 이전
for (int i = 0; i < vec.size(); i++) {
    process(vec[i]);
}

// 현대
for (auto& item : vec) {
    process(item);
}
```

**초기화**
```cpp
// 균일 초기화
std::vector<int> v = {1, 2, 3};
Player player{100, 200};  // 중괄호 초기화
```

---

## 실무 포인트
> 게임 개발에서는 C++17 이상 권장.
> 스마트 포인터, 범위 기반 for, 람다는 필수.

---

## 예제 파일
- `examples/ModernFeatures.cpp` - 모던 C++ 기능 개요

---

## 다음 단계
→ Chapter 14: 새로운 데이터 형식과 라이브러리
