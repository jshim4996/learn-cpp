/**
 * Chapter 07 - 연산자 오버로딩
 *
 * 컴파일: g++ -o OperatorOverload OperatorOverload.cpp
 * 실행: ./OperatorOverload
 */
#include <iostream>
#include <cmath>

// 2D 벡터 클래스 - 게임에서 필수!
class Vector2 {
public:
    float x, y;

    Vector2() : x(0), y(0) {}
    Vector2(float x, float y) : x(x), y(y) {}

    // 덧셈
    Vector2 operator+(const Vector2& other) const {
        return Vector2(x + other.x, y + other.y);
    }

    // 뺄셈
    Vector2 operator-(const Vector2& other) const {
        return Vector2(x - other.x, y - other.y);
    }

    // 스칼라 곱셈
    Vector2 operator*(float scalar) const {
        return Vector2(x * scalar, y * scalar);
    }

    // 스칼라 나눗셈
    Vector2 operator/(float scalar) const {
        return Vector2(x / scalar, y / scalar);
    }

    // 복합 대입 연산자
    Vector2& operator+=(const Vector2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    Vector2& operator*=(float scalar) {
        x *= scalar;
        y *= scalar;
        return *this;
    }

    // 비교 연산자
    bool operator==(const Vector2& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Vector2& other) const {
        return !(*this == other);
    }

    // 단항 연산자
    Vector2 operator-() const {
        return Vector2(-x, -y);
    }

    // 유틸리티 메서드
    float magnitude() const {
        return std::sqrt(x * x + y * y);
    }

    Vector2 normalized() const {
        float mag = magnitude();
        if (mag > 0) {
            return *this / mag;
        }
        return Vector2();
    }

    // 출력 연산자 (friend 함수)
    friend std::ostream& operator<<(std::ostream& os, const Vector2& v) {
        os << "(" << v.x << ", " << v.y << ")";
        return os;
    }
};

// 스칼라 * 벡터 (전역 함수)
Vector2 operator*(float scalar, const Vector2& v) {
    return v * scalar;
}

int main() {
    std::cout << "=== Vector2 연산자 오버로딩 ===" << std::endl;

    Vector2 position(100, 200);
    Vector2 velocity(5, -3);

    std::cout << "위치: " << position << std::endl;
    std::cout << "속도: " << velocity << std::endl;

    std::cout << "\n=== 산술 연산 ===" << std::endl;

    Vector2 newPos = position + velocity;
    std::cout << "position + velocity = " << newPos << std::endl;

    Vector2 diff = position - velocity;
    std::cout << "position - velocity = " << diff << std::endl;

    Vector2 scaled = velocity * 2.0f;
    std::cout << "velocity * 2 = " << scaled << std::endl;

    std::cout << "\n=== 복합 대입 ===" << std::endl;

    Vector2 pos(0, 0);
    std::cout << "초기 위치: " << pos << std::endl;

    pos += velocity;
    std::cout << "pos += velocity: " << pos << std::endl;

    pos *= 2.0f;
    std::cout << "pos *= 2: " << pos << std::endl;

    std::cout << "\n=== 비교 연산 ===" << std::endl;

    Vector2 a(1, 2);
    Vector2 b(1, 2);
    Vector2 c(3, 4);

    std::cout << "a == b: " << (a == b ? "true" : "false") << std::endl;
    std::cout << "a == c: " << (a == c ? "true" : "false") << std::endl;

    std::cout << "\n=== 유틸리티 ===" << std::endl;

    Vector2 v(3, 4);
    std::cout << "벡터: " << v << std::endl;
    std::cout << "크기: " << v.magnitude() << std::endl;
    std::cout << "정규화: " << v.normalized() << std::endl;

    std::cout << "\n=== 게임에서 활용 ===" << std::endl;

    Vector2 playerPos(100, 100);
    Vector2 enemyPos(200, 150);
    Vector2 direction = (enemyPos - playerPos).normalized();
    float speed = 5.0f;

    std::cout << "플레이어: " << playerPos << std::endl;
    std::cout << "적: " << enemyPos << std::endl;
    std::cout << "방향: " << direction << std::endl;
    std::cout << "이동 후: " << playerPos + direction * speed << std::endl;

    return 0;
}
