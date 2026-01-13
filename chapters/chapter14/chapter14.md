# Chapter 14. 새로운 데이터 형식과 라이브러리

> 모던 C++의 핵심 데이터 타입과 라이브러리

---

## 학습 목표
- auto, enum class, nullptr 사용
- constexpr 이해
- 스마트 포인터 활용

---

## 14-1. 형식 연역, 열거형, 널 포인터 등

### auto (형식 연역)
```cpp
auto x = 10;           // int
auto y = 3.14;         // double
auto name = "Player";  // const char*
auto str = std::string("Hello");  // std::string

// 반복자에서 유용
auto it = container.begin();

// 람다에서 유용
auto func = [](int x) { return x * 2; };
```

### enum class (범위 있는 열거형)
```cpp
// 이전 방식 (위험)
enum Color { Red, Green, Blue };
enum TrafficLight { Red, Yellow, Green };  // 충돌!

// 현대 방식 (안전)
enum class Color { Red, Green, Blue };
enum class State { Idle, Running, Jumping };

Color c = Color::Red;
State s = State::Idle;

// 비교
if (s == State::Running) { }

// 정수 변환 (명시적)
int value = static_cast<int>(Color::Red);
```

### nullptr
```cpp
int* ptr = nullptr;  // NULL 대신 사용

if (ptr == nullptr) {
    // null 체크
}

// 함수 오버로딩에서 명확
void process(int x);
void process(int* ptr);

process(0);        // process(int) 호출
process(nullptr);  // process(int*) 호출
```

### 2진수 리터럴
```cpp
int flags = 0b00001111;  // 15
int mask = 0b10101010;   // 170
```

---

## 14-2. 상수 지정자 constexpr

### constexpr 변수
```cpp
constexpr int MAX_HP = 100;
constexpr double PI = 3.14159265359;
constexpr int SCREEN_WIDTH = 1920;
```

### constexpr 함수
```cpp
constexpr int square(int x) {
    return x * x;
}

constexpr int size = square(10);  // 컴파일 타임에 계산

// 게임에서 활용
constexpr int TILE_SIZE = 32;
constexpr int MAP_WIDTH = 100;
constexpr int MAP_PIXEL_WIDTH = TILE_SIZE * MAP_WIDTH;  // 3200
```

---

## 14-3. function 객체

### std::function
```cpp
#include <functional>

// 함수 포인터 대체
std::function<int(int, int)> operation;

operation = [](int a, int b) { return a + b; };
int result = operation(3, 4);  // 7

operation = [](int a, int b) { return a * b; };
result = operation(3, 4);  // 12
```

### 콜백 패턴
```cpp
class Button {
    std::function<void()> onClick;
public:
    void setOnClick(std::function<void()> callback) {
        onClick = callback;
    }
    void click() {
        if (onClick) onClick();
    }
};

Button btn;
btn.setOnClick([]() {
    std::cout << "버튼 클릭!" << std::endl;
});
```

---

## 14-4. 스마트 포인터

### unique_ptr (독점 소유)
```cpp
#include <memory>

// 생성
auto player = std::make_unique<Player>();
player->move(10, 20);

// 소유권 이전
auto player2 = std::move(player);
// player는 이제 nullptr

// 배열
auto arr = std::make_unique<int[]>(10);
```

### shared_ptr (공유 소유)
```cpp
auto texture = std::make_shared<Texture>("sprite.png");

// 여러 곳에서 참조
auto sprite1 = texture;  // 참조 카운트 2
auto sprite2 = texture;  // 참조 카운트 3

// 모든 참조가 사라지면 자동 해제
```

### weak_ptr (순환 참조 방지)
```cpp
class Node {
public:
    std::shared_ptr<Node> next;
    std::weak_ptr<Node> parent;  // 순환 참조 방지
};

auto parent = std::make_shared<Node>();
auto child = std::make_shared<Node>();
parent->next = child;
child->parent = parent;  // weak_ptr로 참조
```

### 게임에서의 활용
```cpp
class Game {
    std::vector<std::unique_ptr<Entity>> entities;

public:
    void addEntity(std::unique_ptr<Entity> entity) {
        entities.push_back(std::move(entity));
    }

    void update() {
        for (auto& entity : entities) {
            entity->update();
        }
    }
};

game.addEntity(std::make_unique<Player>());
game.addEntity(std::make_unique<Enemy>());
```

---

## 실무 포인트
> 게임에서 unique_ptr로 엔티티 관리, shared_ptr로 리소스 공유.
> new/delete 직접 사용 지양, 스마트 포인터 사용.

---

## 예제 파일
- `examples/AutoType.cpp` - 형식 연역 (auto)
- `examples/EnumClass.cpp` - 열거형 클래스
- `examples/Nullptr.cpp` - 널 포인터
- `examples/Constexpr.cpp` - constexpr
- `examples/SmartPointer.cpp` - 스마트 포인터

---

## 다음 단계
→ Chapter 15: 새로운 구문 1
