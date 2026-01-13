# Chapter 03. 포인터와 메모리 구조

> 포인터는 C++의 핵심 - 메모리를 직접 다룰 수 있는 강력한 도구

---

## 학습 목표
- 포인터의 개념과 사용법
- 메모리 구조 이해 (스택, 힙)
- 함수와 구조체 기초
- 레퍼런스 변수 이해

---

## 03-1. 포인터와 메모리

### 포인터란?
메모리 주소를 저장하는 변수

```cpp
int num = 10;
int* ptr = &num;  // num의 주소 저장

std::cout << num << std::endl;   // 10 (값)
std::cout << &num << std::endl;  // 0x... (주소)
std::cout << ptr << std::endl;   // 0x... (주소)
std::cout << *ptr << std::endl;  // 10 (역참조)
```

### 메모리 구조
```
┌─────────────┐
│   스택      │ ← 지역 변수, 함수 호출
├─────────────┤
│    힙       │ ← 동적 할당 (new/delete)
├─────────────┤
│   데이터    │ ← 전역/정적 변수
├─────────────┤
│   코드      │ ← 실행 코드
└─────────────┘
```

### 동적 메모리 할당
```cpp
int* ptr = new int(10);  // 힙에 할당
std::cout << *ptr << std::endl;
delete ptr;  // 메모리 해제

int* arr = new int[5];   // 배열 할당
delete[] arr;            // 배열 해제
```

---

## 03-2. 함수와 구조체

### 함수 기본
```cpp
int add(int a, int b) {
    return a + b;
}

void greet() {
    std::cout << "Hello!" << std::endl;
}
```

### 포인터로 값 전달
```cpp
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int x = 10, y = 20;
swap(&x, &y);  // x=20, y=10
```

### 구조체
```cpp
struct Player {
    int x;
    int y;
    int hp;
};

Player player;
player.x = 100;
player.y = 200;
player.hp = 100;

// 포인터로 접근
Player* ptr = &player;
ptr->x = 150;  // (*ptr).x와 동일
```

---

## 03-3. 정적 변수와 상수 변수

### 정적 변수 (static)
```cpp
void counter() {
    static int count = 0;  // 한 번만 초기화
    count++;
    std::cout << count << std::endl;
}

counter();  // 1
counter();  // 2
counter();  // 3
```

### 상수 변수 (const)
```cpp
const int MAX_HP = 100;  // 변경 불가
const char* str = "Hello";  // 문자열 상수

// 포인터와 const
int num = 10;
const int* ptr1 = &num;   // 값 변경 불가
int* const ptr2 = &num;   // 주소 변경 불가
const int* const ptr3 = &num;  // 둘 다 불가
```

---

## 03-4. 레퍼런스 변수

### 레퍼런스란?
변수의 별명 (alias)

```cpp
int num = 10;
int& ref = num;  // num의 별명

ref = 20;
std::cout << num << std::endl;  // 20
```

### 레퍼런스로 함수 인자 전달
```cpp
void swap(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

int x = 10, y = 20;
swap(x, y);  // &없이 호출
```

### 포인터 vs 레퍼런스
| 특징 | 포인터 | 레퍼런스 |
|------|--------|----------|
| null 가능 | O | X |
| 재할당 | O | X |
| 문법 | `*`, `->` | 일반 변수처럼 |

---

## 실무 포인트
> 게임에서는 많은 객체를 다루므로 포인터/레퍼런스 필수.
> 현대 C++에서는 스마트 포인터 사용 권장 (Chapter 14).

---

## 예제 파일
- `examples/PointerBasic.cpp` - 포인터 기초
- `examples/MemoryLayout.cpp` - 메모리 구조
- `examples/Functions.cpp` - 함수
- `examples/Structs.cpp` - 구조체
- `examples/Reference.cpp` - 레퍼런스 변수

---

## 다음 단계
→ Chapter 04: 실행 흐름 제어
