# Chapter 16. 새로운 구문 2

> 폴드 표현식, 3방향 비교, using, 함수 키워드

---

## 학습 목표
- 폴드 표현식 이해
- 3방향 비교 연산자 사용
- using 키워드 활용
- default, delete, override, final 키워드

---

## 16-1. 폴드 표현식

### 기본 사용 (C++17)
```cpp
// 가변 인자 합계
template<typename... Args>
auto sum(Args... args) {
    return (args + ...);  // 폴드
}

int total = sum(1, 2, 3, 4, 5);  // 15

// 모두 출력
template<typename... Args>
void print(Args... args) {
    (std::cout << ... << args) << std::endl;
}

print("Hello", " ", "World");  // Hello World
```

### 폴드 종류
```cpp
// 단항 우측 폴드: (args op ...)
// 단항 좌측 폴드: (... op args)
// 이항 우측 폴드: (args op ... op init)
// 이항 좌측 폴드: (init op ... op args)

template<typename... Args>
bool allTrue(Args... args) {
    return (... && args);  // 모두 true인지
}
```

---

## 16-2. 3방향 비교 연산자

### spaceship 연산자 (C++20)
```cpp
#include <compare>

struct Point {
    int x, y;

    auto operator<=>(const Point& other) const = default;
};

Point a{1, 2};
Point b{1, 3};

if (a < b) { }   // true
if (a == b) { }  // false
if (a != b) { }  // true

// 비교 결과
auto result = a <=> b;  // std::strong_ordering
```

### 수동 구현
```cpp
struct Player {
    int score;

    std::strong_ordering operator<=>(const Player& other) const {
        return score <=> other.score;
    }
};
```

---

## 16-3. using 키워드

### 타입 별칭
```cpp
// typedef 대체
using EntityList = std::vector<std::unique_ptr<Entity>>;
using Callback = std::function<void()>;
using Position = std::pair<float, float>;

EntityList entities;
Callback onComplete;
```

### 템플릿 별칭
```cpp
template<typename T>
using Vec = std::vector<T>;

Vec<int> numbers;
Vec<std::string> names;
```

### namespace 가져오기
```cpp
using std::cout;
using std::endl;
using std::vector;

// 또는 전체 (비권장)
using namespace std;
```

### 상속에서 using
```cpp
class Base {
protected:
    void foo(int x);
    void foo(double x);
};

class Derived : public Base {
public:
    using Base::foo;  // Base의 foo를 public으로
};
```

---

## 16-4. 함수 키워드 (default, delete, override, final)

### default
```cpp
class Entity {
public:
    Entity() = default;  // 컴파일러 기본 구현 사용
    ~Entity() = default;

    Entity(const Entity&) = default;  // 복사 생성자
    Entity& operator=(const Entity&) = default;  // 복사 대입
};
```

### delete
```cpp
class Singleton {
public:
    static Singleton& getInstance();

    // 복사/이동 금지
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

private:
    Singleton() = default;
};

// 특정 타입 오버로드 금지
void process(int x);
void process(double) = delete;  // double 버전 금지
```

### override
```cpp
class Entity {
public:
    virtual void update() {}
    virtual void render() {}
};

class Player : public Entity {
public:
    void update() override {}  // 명시적 오버라이드
    void render() override {}

    // void updaet() override {}  // 컴파일 에러! 오타 발견
};
```

### final
```cpp
// 클래스 상속 금지
class Singleton final {
    // 이 클래스는 상속 불가
};

// 메서드 오버라이드 금지
class Entity {
public:
    virtual void update() {}
};

class Player : public Entity {
public:
    void update() final {}  // 더 이상 오버라이드 불가
};

class SuperPlayer : public Player {
    // void update() override {}  // 에러!
};
```

---

## 실무 포인트
> override는 버그 방지에 필수 - 항상 사용.
> final로 성능 최적화 힌트 제공 (가상 함수 호출 최적화).
> 싱글톤은 복사/이동 delete 필수.

---

## 예제 파일
- `examples/FoldExpression.cpp` - 폴드 표현식
- `examples/SpaceshipOp.cpp` - 3방향 비교 연산자
- `examples/UsingKeyword.cpp` - using 키워드
- `examples/FunctionKeywords.cpp` - default, delete, override, final

---

## 다음 단계
→ Chapter 17: 환경 설정
