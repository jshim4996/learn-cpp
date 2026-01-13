/**
 * Chapter 10 - 함수 템플릿
 *
 * 컴파일: g++ -std=c++17 -o FunctionTemplate FunctionTemplate.cpp
 * 실행: ./FunctionTemplate
 */
#include <iostream>
#include <string>
#include <vector>
#include <cmath>

// 기본 함수 템플릿
template<typename T>
T maxValue(T a, T b) {
    return (a > b) ? a : b;
}

// 여러 타입 매개변수
template<typename T, typename U>
auto add(T a, U b) -> decltype(a + b) {
    return a + b;
}

// C++14 이상: 반환 타입 자동 추론
template<typename T, typename U>
auto multiply(T a, U b) {
    return a * b;
}

// 게임용 유틸리티 함수들
template<typename T>
T clamp(T value, T minVal, T maxVal) {
    if (value < minVal) return minVal;
    if (value > maxVal) return maxVal;
    return value;
}

template<typename T>
T lerp(T a, T b, float t) {
    return static_cast<T>(a + (b - a) * t);
}

// 2D 거리 계산
template<typename T>
double distance(T x1, T y1, T x2, T y2) {
    T dx = x2 - x1;
    T dy = y2 - y1;
    return std::sqrt(dx * dx + dy * dy);
}

// 배열/벡터용 템플릿
template<typename T>
void printArray(const T* arr, size_t size) {
    std::cout << "[ ";
    for (size_t i = 0; i < size; i++) {
        std::cout << arr[i];
        if (i < size - 1) std::cout << ", ";
    }
    std::cout << " ]" << std::endl;
}

template<typename T>
void printVector(const std::vector<T>& vec) {
    std::cout << "[ ";
    for (size_t i = 0; i < vec.size(); i++) {
        std::cout << vec[i];
        if (i < vec.size() - 1) std::cout << ", ";
    }
    std::cout << " ]" << std::endl;
}

template<typename T>
T sumVector(const std::vector<T>& vec) {
    T sum = T();  // 기본값으로 초기화
    for (const auto& item : vec) {
        sum += item;
    }
    return sum;
}

// 템플릿 특수화
template<typename T>
void printType(T value) {
    std::cout << "Generic: " << value << std::endl;
}

// 문자열 특수화
template<>
void printType<std::string>(std::string value) {
    std::cout << "String (length " << value.length() << "): " << value << std::endl;
}

// bool 특수화
template<>
void printType<bool>(bool value) {
    std::cout << "Boolean: " << (value ? "true" : "false") << std::endl;
}

// 가변 인자 템플릿 (C++11)
template<typename T>
T sumAll(T value) {
    return value;
}

template<typename T, typename... Args>
T sumAll(T first, Args... rest) {
    return first + sumAll(rest...);
}

// 게임 오브젝트 범위 검사
template<typename T>
bool isInRange(T value, T center, T range) {
    return (value >= center - range) && (value <= center + range);
}

// 간단한 Vector2 구조체
struct Vector2 {
    float x, y;

    Vector2(float x = 0, float y = 0) : x(x), y(y) {}

    Vector2 operator+(const Vector2& other) const {
        return Vector2(x + other.x, y + other.y);
    }

    Vector2 operator*(float scalar) const {
        return Vector2(x * scalar, y * scalar);
    }

    bool operator>(const Vector2& other) const {
        return (x * x + y * y) > (other.x * other.x + other.y * other.y);
    }

    friend std::ostream& operator<<(std::ostream& os, const Vector2& v) {
        os << "(" << v.x << ", " << v.y << ")";
        return os;
    }
};

int main() {
    std::cout << "=== 함수 템플릿 기본 ===" << std::endl;

    std::cout << "max(10, 20) = " << maxValue(10, 20) << std::endl;
    std::cout << "max(3.14, 2.71) = " << maxValue(3.14, 2.71) << std::endl;
    std::cout << "max('a', 'z') = " << maxValue('a', 'z') << std::endl;

    std::cout << "\n=== 다중 타입 템플릿 ===" << std::endl;

    std::cout << "add(10, 3.5) = " << add(10, 3.5) << std::endl;
    std::cout << "multiply(5, 2.5f) = " << multiply(5, 2.5f) << std::endl;

    std::cout << "\n=== 게임 유틸리티 ===" << std::endl;

    int hp = 150;
    std::cout << "HP " << hp << " clamped to [0, 100] = " << clamp(hp, 0, 100) << std::endl;

    float t = 0.3f;
    std::cout << "lerp(0, 100, " << t << ") = " << lerp(0.0f, 100.0f, t) << std::endl;

    float dist = distance(0.0f, 0.0f, 3.0f, 4.0f);
    std::cout << "distance(0,0 to 3,4) = " << dist << std::endl;

    std::cout << "\n=== 배열/벡터 템플릿 ===" << std::endl;

    int scores[] = {100, 85, 92, 78, 95};
    std::cout << "Scores: ";
    printArray(scores, 5);

    std::vector<float> positions = {1.5f, 2.3f, 4.7f, 3.2f};
    std::cout << "Positions: ";
    printVector(positions);

    std::cout << "Sum of positions: " << sumVector(positions) << std::endl;

    std::cout << "\n=== 템플릿 특수화 ===" << std::endl;

    printType(42);
    printType(3.14);
    printType(std::string("Hello World"));
    printType(true);

    std::cout << "\n=== 가변 인자 템플릿 ===" << std::endl;

    std::cout << "sumAll(1, 2, 3, 4, 5) = " << sumAll(1, 2, 3, 4, 5) << std::endl;
    std::cout << "sumAll(1.1, 2.2, 3.3) = " << sumAll(1.1, 2.2, 3.3) << std::endl;

    std::cout << "\n=== 사용자 정의 타입과 템플릿 ===" << std::endl;

    Vector2 v1(3, 4);
    Vector2 v2(1, 2);
    std::cout << "max(v1, v2) = " << maxValue(v1, v2) << std::endl;

    std::cout << "\n=== 범위 검사 ===" << std::endl;

    float playerX = 105.0f;
    float targetX = 100.0f;
    float attackRange = 10.0f;

    if (isInRange(playerX, targetX, attackRange)) {
        std::cout << "Player is in attack range!" << std::endl;
    }

    return 0;
}
