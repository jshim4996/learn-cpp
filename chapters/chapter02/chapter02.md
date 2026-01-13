# Chapter 02. 변수와 연산자

> C++은 정적 타입 언어 - 변수 선언 시 타입을 명시해야 함

---

## 학습 목표
- C++ 표준 입출력 사용법
- 기본 데이터 타입 이해
- 변수의 유효 범위와 형식 변환
- 연산자 사용법

---

## 02-1. C++ 표준 입출력

### 출력 (cout)
```cpp
#include <iostream>

int main() {
    std::cout << "Hello" << std::endl;
    std::cout << "숫자: " << 42 << std::endl;
    return 0;
}
```

### 입력 (cin)
```cpp
#include <iostream>

int main() {
    int age;
    std::cout << "나이 입력: ";
    std::cin >> age;
    std::cout << "입력한 나이: " << age << std::endl;
    return 0;
}
```

### using namespace std
```cpp
#include <iostream>
using namespace std;

int main() {
    cout << "std:: 생략 가능" << endl;
    return 0;
}
```

---

## 02-2. 데이터 형식

### 정수 타입
| 타입 | 크기 | 범위 |
|------|------|------|
| `char` | 1byte | -128 ~ 127 |
| `short` | 2byte | -32,768 ~ 32,767 |
| `int` | 4byte | 약 ±21억 |
| `long long` | 8byte | 매우 큼 |

### 실수 타입
| 타입 | 크기 | 정밀도 |
|------|------|--------|
| `float` | 4byte | 7자리 |
| `double` | 8byte | 15자리 |

### 기타 타입
```cpp
bool isActive = true;      // 논리형
char grade = 'A';          // 문자형
```

---

## 02-3. 변수의 유효 범위와 형식 변환

### 변수 유효 범위 (Scope)
```cpp
int global = 100;  // 전역 변수

void func() {
    int local = 10;  // 지역 변수
    {
        int block = 5;  // 블록 변수
    }
    // block 사용 불가
}
```

### 형식 변환
```cpp
// 암시적 변환
int a = 10;
double b = a;  // int → double

// 명시적 변환 (캐스팅)
double pi = 3.14;
int intPi = (int)pi;           // C 스타일
int intPi2 = static_cast<int>(pi);  // C++ 스타일
```

---

## 02-4. 키워드와 리터럴

### 키워드
`int`, `float`, `if`, `for`, `class`, `return` 등 예약어

### 리터럴
```cpp
int dec = 42;        // 10진수
int hex = 0x2A;      // 16진수
int bin = 0b101010;  // 2진수 (C++14)

float f = 3.14f;     // float 리터럴
double d = 3.14;     // double 리터럴

char c = 'A';        // 문자 리터럴
const char* s = "Hello";  // 문자열 리터럴
```

---

## 02-5. 표현식과 연산자

### 산술 연산자
```cpp
int a = 10, b = 3;
a + b;   // 13
a - b;   // 7
a * b;   // 30
a / b;   // 3 (정수 나눗셈)
a % b;   // 1 (나머지)
```

### 비교 연산자
```cpp
a == b;  // false
a != b;  // true
a > b;   // true
a < b;   // false
```

### 논리 연산자
```cpp
true && false;  // false
true || false;  // true
!true;          // false
```

### 증감 연산자
```cpp
int x = 5;
x++;  // 후위 증가
++x;  // 전위 증가
```

---

## 실무 포인트
> 게임에서는 좌표, 속도 등에 `float`나 `double`을 많이 사용.
> 정수 나눗셈 주의 - `10 / 3`은 `3`이 됨.

---

## 예제 파일
- `examples/InputOutput.cpp` - 표준 입출력
- `examples/DataTypes.cpp` - 데이터 형식
- `examples/TypeConversion.cpp` - 형식 변환
- `examples/Operators.cpp` - 연산자

---

## 다음 단계
→ Chapter 03: 포인터와 메모리 구조
