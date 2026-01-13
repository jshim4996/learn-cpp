/**
 * Chapter 14 - constexpr
 *
 * 컴파일: g++ -std=c++17 -o Constexpr Constexpr.cpp
 * 실행: ./Constexpr
 */
#include <iostream>
#include <array>
#include <cmath>

// constexpr 함수 - 컴파일 타임에 계산 가능
constexpr int square(int n) {
    return n * n;
}

constexpr int factorial(int n) {
    return (n <= 1) ? 1 : n * factorial(n - 1);
}

// 피보나치 (constexpr)
constexpr int fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// constexpr 클래스
class Vector2 {
public:
    float x, y;

    constexpr Vector2(float x = 0, float y = 0) : x(x), y(y) {}

    constexpr Vector2 operator+(const Vector2& other) const {
        return Vector2(x + other.x, y + other.y);
    }

    constexpr Vector2 operator*(float scalar) const {
        return Vector2(x * scalar, y * scalar);
    }

    constexpr float dot(const Vector2& other) const {
        return x * other.x + y * other.y;
    }

    constexpr float lengthSquared() const {
        return x * x + y * y;
    }
};

// 게임 설정 상수
struct GameConfig {
    static constexpr int SCREEN_WIDTH = 1920;
    static constexpr int SCREEN_HEIGHT = 1080;
    static constexpr int TILE_SIZE = 32;
    static constexpr int MAP_WIDTH = 64;
    static constexpr int MAP_HEIGHT = 48;
    static constexpr float GRAVITY = 9.8f;
    static constexpr float PLAYER_SPEED = 5.0f;
    static constexpr float JUMP_FORCE = 15.0f;

    // 계산된 상수
    static constexpr int TOTAL_TILES = MAP_WIDTH * MAP_HEIGHT;
    static constexpr int TILES_PER_SCREEN_X = SCREEN_WIDTH / TILE_SIZE;
    static constexpr int TILES_PER_SCREEN_Y = SCREEN_HEIGHT / TILE_SIZE;
};

// 룩업 테이블 생성 (컴파일 타임)
constexpr std::array<int, 10> createSquareTable() {
    std::array<int, 10> table{};
    for (int i = 0; i < 10; i++) {
        table[i] = i * i;
    }
    return table;
}

// 삼각함수 근사 (게임에서 사용)
constexpr double constexpr_sin_approx(double x) {
    // 테일러 급수 근사
    double x3 = x * x * x;
    double x5 = x3 * x * x;
    return x - (x3 / 6.0) + (x5 / 120.0);
}

int main() {
    std::cout << "=== constexpr 기본 ===" << std::endl;

    // 컴파일 타임 상수
    constexpr int SIZE = 100;
    constexpr int DOUBLED = SIZE * 2;

    std::cout << "SIZE: " << SIZE << std::endl;
    std::cout << "DOUBLED: " << DOUBLED << std::endl;

    // constexpr 함수 호출
    constexpr int sq = square(5);  // 컴파일 타임
    int runtime_sq = square(10);   // 런타임도 가능

    std::cout << "square(5) = " << sq << std::endl;
    std::cout << "square(10) = " << runtime_sq << std::endl;

    std::cout << "\n=== constexpr 함수 ===" << std::endl;

    constexpr int fact5 = factorial(5);
    constexpr int fib10 = fibonacci(10);

    std::cout << "factorial(5) = " << fact5 << std::endl;
    std::cout << "fibonacci(10) = " << fib10 << std::endl;

    // 배열 크기로 사용 (컴파일 타임 상수 필요)
    constexpr int ARRAY_SIZE = factorial(4);  // 24
    int arr[ARRAY_SIZE];
    std::cout << "Array size: " << ARRAY_SIZE << std::endl;

    std::cout << "\n=== constexpr 클래스 ===" << std::endl;

    constexpr Vector2 v1(3, 4);
    constexpr Vector2 v2(1, 2);
    constexpr Vector2 sum = v1 + v2;
    constexpr float dotProduct = v1.dot(v2);
    constexpr float lenSq = v1.lengthSquared();

    std::cout << "v1 + v2 = (" << sum.x << ", " << sum.y << ")" << std::endl;
    std::cout << "v1 . v2 = " << dotProduct << std::endl;
    std::cout << "v1 length^2 = " << lenSq << std::endl;

    std::cout << "\n=== 게임 설정 상수 ===" << std::endl;

    std::cout << "Screen: " << GameConfig::SCREEN_WIDTH << "x" << GameConfig::SCREEN_HEIGHT << std::endl;
    std::cout << "Tile size: " << GameConfig::TILE_SIZE << std::endl;
    std::cout << "Map: " << GameConfig::MAP_WIDTH << "x" << GameConfig::MAP_HEIGHT << std::endl;
    std::cout << "Total tiles: " << GameConfig::TOTAL_TILES << std::endl;
    std::cout << "Tiles per screen: " << GameConfig::TILES_PER_SCREEN_X << "x"
              << GameConfig::TILES_PER_SCREEN_Y << std::endl;

    std::cout << "\n=== 컴파일 타임 룩업 테이블 ===" << std::endl;

    constexpr auto squareTable = createSquareTable();

    std::cout << "Square table: ";
    for (int i = 0; i < 10; i++) {
        std::cout << squareTable[i] << " ";
    }
    std::cout << std::endl;

    // 배열 인덱스로 사용
    std::cout << "squareTable[7] = " << squareTable[7] << std::endl;

    std::cout << "\n=== constexpr vs const ===" << std::endl;

    const int runtime_const = std::cin.peek();  // 런타임에 결정
    // constexpr int compile_const = std::cin.peek();  // 에러!

    constexpr int compile_const = 100;  // 컴파일 타임에 결정

    std::cout << "const: 런타임에도 초기화 가능" << std::endl;
    std::cout << "constexpr: 반드시 컴파일 타임에 계산 가능해야 함" << std::endl;

    std::cout << "\n=== constexpr if (C++17) ===" << std::endl;

    // 컴파일 타임 분기 (템플릿에서 유용)
    auto printTypeInfo = []<typename T>(T value) {
        if constexpr (std::is_integral_v<T>) {
            std::cout << value << " is integral" << std::endl;
        } else if constexpr (std::is_floating_point_v<T>) {
            std::cout << value << " is floating point" << std::endl;
        } else {
            std::cout << "Unknown type" << std::endl;
        }
    };

    printTypeInfo(42);
    printTypeInfo(3.14);

    std::cout << "\n=== constexpr 장점 ===" << std::endl;
    std::cout << "- 컴파일 타임 계산으로 런타임 성능 향상" << std::endl;
    std::cout << "- 배열 크기, 템플릿 인자 등에 사용 가능" << std::endl;
    std::cout << "- 타입 안전한 상수 정의" << std::endl;
    std::cout << "- 룩업 테이블 자동 생성" << std::endl;

    return 0;
}
