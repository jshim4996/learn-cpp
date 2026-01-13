# Chapter 10. 템플릿

> 템플릿으로 타입에 독립적인 범용 코드 작성

---

## 학습 목표
- 함수 템플릿 작성
- 클래스 템플릿 작성
- 템플릿 특수화

---

## 10-1. 함수 템플릿

### 기본 문법
```cpp
template<typename T>
T add(T a, T b) {
    return a + b;
}

int result1 = add<int>(1, 2);       // 3
double result2 = add<double>(1.5, 2.5);  // 4.0
int result3 = add(3, 4);            // 타입 추론
```

### 여러 타입 매개변수
```cpp
template<typename T, typename U>
auto multiply(T a, U b) -> decltype(a * b) {
    return a * b;
}

auto result = multiply(3, 2.5);  // 7.5 (double)
```

### 게임에서의 활용
```cpp
template<typename T>
T clamp(T value, T min, T max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

int hp = clamp(hp, 0, 100);
float speed = clamp(speed, 0.0f, 10.0f);
```

---

## 10-2. 클래스 템플릿

### 기본 문법
```cpp
template<typename T>
class Vector2 {
public:
    T x, y;

    Vector2(T x = 0, T y = 0) : x(x), y(y) {}

    Vector2<T> operator+(const Vector2<T>& other) const {
        return Vector2<T>(x + other.x, y + other.y);
    }

    T magnitude() const {
        return std::sqrt(x * x + y * y);
    }
};

Vector2<int> posInt(10, 20);
Vector2<float> posFloat(10.5f, 20.5f);
Vector2<double> posDouble(10.5, 20.5);
```

### 기본값과 비타입 매개변수
```cpp
template<typename T = int, int Size = 10>
class Array {
    T data[Size];
public:
    T& operator[](int index) { return data[index]; }
    int size() const { return Size; }
};

Array<> arr1;           // Array<int, 10>
Array<float> arr2;      // Array<float, 10>
Array<double, 20> arr3; // Array<double, 20>
```

### 오브젝트 풀 예시
```cpp
template<typename T, int PoolSize = 100>
class ObjectPool {
    T objects[PoolSize];
    bool inUse[PoolSize] = {false};

public:
    T* acquire() {
        for (int i = 0; i < PoolSize; i++) {
            if (!inUse[i]) {
                inUse[i] = true;
                return &objects[i];
            }
        }
        return nullptr;
    }

    void release(T* obj) {
        int index = obj - objects;
        if (index >= 0 && index < PoolSize) {
            inUse[index] = false;
        }
    }
};

ObjectPool<Bullet, 50> bulletPool;
Bullet* b = bulletPool.acquire();
bulletPool.release(b);
```

---

## 실무 포인트
> STL(vector, map 등)이 모두 템플릿 기반.
> 게임에서 Vector2<float>, ObjectPool<T> 등에 활용.

---

## 예제 파일
- `examples/FunctionTemplate.cpp` - 함수 템플릿
- `examples/ClassTemplate.cpp` - 클래스 템플릿

---

## 다음 단계
→ Chapter 11: C++ 표준 라이브러리
