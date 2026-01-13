# Chapter 05. 예외 처리하기

> 예외 처리로 런타임 에러를 안전하게 처리

---

## 학습 목표
- try-catch 구문 사용법
- 예외 던지기 (throw)
- 예외 처리 전략

---

## 05-1. 예외 처리 구문

### try-catch 기본
```cpp
try {
    // 예외가 발생할 수 있는 코드
    int* arr = new int[1000000000000];
} catch (std::bad_alloc& e) {
    std::cout << "메모리 할당 실패: " << e.what() << std::endl;
}
```

### throw로 예외 던지기
```cpp
int divide(int a, int b) {
    if (b == 0) {
        throw std::runtime_error("0으로 나눌 수 없습니다");
    }
    return a / b;
}

try {
    int result = divide(10, 0);
} catch (std::runtime_error& e) {
    std::cout << "에러: " << e.what() << std::endl;
}
```

### 여러 예외 처리
```cpp
try {
    // 코드
} catch (std::runtime_error& e) {
    // runtime_error 처리
} catch (std::exception& e) {
    // 기타 표준 예외 처리
} catch (...) {
    // 모든 예외 처리
}
```

### 표준 예외 클래스
```cpp
#include <stdexcept>

std::runtime_error    // 런타임 에러
std::logic_error      // 논리 에러
std::out_of_range     // 범위 초과
std::invalid_argument // 잘못된 인자
std::bad_alloc        // 메모리 할당 실패
```

---

## 05-2. 예외 처리 생략과 실패 대응

### noexcept 키워드
```cpp
// 이 함수는 예외를 던지지 않음을 명시
void safeFunction() noexcept {
    // 예외 없는 코드만
}
```

### 게임에서의 예외 처리 전략

**1. 리소스 로드 실패**
```cpp
bool loadTexture(const std::string& path) {
    try {
        // 텍스처 로드 시도
        return true;
    } catch (...) {
        std::cerr << "텍스처 로드 실패: " << path << std::endl;
        return false;  // 기본 텍스처 사용
    }
}
```

**2. 에러 코드 방식 (예외 대신)**
```cpp
enum class Result {
    Success,
    FileNotFound,
    InvalidFormat
};

Result loadFile(const std::string& path) {
    if (!fileExists(path)) {
        return Result::FileNotFound;
    }
    // ...
    return Result::Success;
}
```

### RAII와 예외 안전성
```cpp
// RAII: Resource Acquisition Is Initialization
class FileHandle {
    FILE* file;
public:
    FileHandle(const char* path) {
        file = fopen(path, "r");
        if (!file) throw std::runtime_error("파일 열기 실패");
    }
    ~FileHandle() {
        if (file) fclose(file);  // 자동 정리
    }
};
```

---

## 실무 포인트
> 게임에서는 예외보다 에러 코드를 선호하는 경우가 많음 (성능).
> 리소스 로드 실패 시 기본값 사용하는 전략이 일반적.

---

## 예제 파일
- `examples/TryCatch.cpp` - try-catch 구문
- `examples/ThrowException.cpp` - 예외 던지기

---

## 다음 단계
→ Chapter 06: 객체지향과 클래스
