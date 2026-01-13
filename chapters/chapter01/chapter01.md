# Chapter 01. C++ 프로그래밍 시작하기

> C++은 시스템/게임 개발의 핵심 언어 - 성능과 메모리 제어가 중요할 때 선택

---

## 학습 목표
- C++ 언어의 특징과 역사 이해
- 개발 환경 구축 (컴파일러, IDE)
- 첫 번째 프로그램 작성 및 실행

---

## 01-1. C++ 언어 알아보기

### 핵심 개념
C++은 1979년 비야네 스트롭스트룹이 C 언어를 확장하여 만든 언어.

### C++의 특징
- **고성능**: 하드웨어에 가까운 저수준 제어
- **객체지향**: 클래스, 상속, 다형성 지원
- **범용성**: 시스템, 게임, 임베디드 등 다양한 분야
- **메모리 제어**: 직접 메모리 관리 가능

### 게임 개발에서의 C++
- 언리얼 엔진, 대부분의 AAA 게임
- 성능이 중요한 게임 로직, 렌더링 엔진
- SDL2, SFML 같은 2D 게임 라이브러리

### 다른 언어와 비교
| 특징 | C++ | JavaScript | Python |
|------|-----|------------|--------|
| 타입 | 정적 타입 | 동적 타입 | 동적 타입 |
| 메모리 | 수동 관리 | GC | GC |
| 성능 | 매우 빠름 | 보통 | 느림 |
| 컴파일 | 컴파일 언어 | 인터프리터 | 인터프리터 |

---

## 01-2. 개발 환경 준비하기

### 컴파일러 설치

**macOS**
```bash
xcode-select --install  # Clang 설치
```

**Windows**
- MinGW-w64 또는 Visual Studio 설치

**Linux**
```bash
sudo apt install g++
```

### 컴파일 및 실행
```bash
# 컴파일
g++ -o hello hello.cpp

# 실행
./hello
```

### 첫 번째 프로그램
```cpp
#include <iostream>

int main() {
    std::cout << "Hello, C++!" << std::endl;
    return 0;
}
```

### 코드 설명
- `#include <iostream>`: 입출력 라이브러리 포함
- `int main()`: 프로그램 진입점
- `std::cout`: 표준 출력
- `return 0`: 정상 종료

---

## 실무 포인트
> 게임 개발에서는 Visual Studio (Windows) 또는 CLion을 많이 사용.
> CMake로 프로젝트를 관리하면 크로스 플랫폼 빌드가 쉬움.

---

## 예제 파일
- `examples/HelloWorld.cpp` - 첫 번째 프로그램
- `examples/CompileRun.cpp` - 컴파일과 실행

---

## 다음 단계
→ Chapter 02: 변수와 연산자
