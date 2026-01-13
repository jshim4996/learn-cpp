/**
 * Chapter 20 - 스프라이트 이동/회전/크기 조절
 *
 * Transform 컴포넌트
 */
#include <iostream>
#include <cmath>

const float PI = 3.14159265f;
const float DEG_TO_RAD = PI / 180.0f;
const float RAD_TO_DEG = 180.0f / PI;

// 2D 벡터
struct Vector2 {
    float x, y;

    Vector2(float x = 0, float y = 0) : x(x), y(y) {}

    Vector2 operator+(const Vector2& other) const {
        return Vector2(x + other.x, y + other.y);
    }

    Vector2 operator-(const Vector2& other) const {
        return Vector2(x - other.x, y - other.y);
    }

    Vector2 operator*(float scalar) const {
        return Vector2(x * scalar, y * scalar);
    }

    float length() const {
        return std::sqrt(x * x + y * y);
    }

    Vector2 normalized() const {
        float len = length();
        if (len > 0) {
            return Vector2(x / len, y / len);
        }
        return Vector2();
    }

    // 회전 (라디안)
    Vector2 rotated(float radians) const {
        float cos_r = std::cos(radians);
        float sin_r = std::sin(radians);
        return Vector2(x * cos_r - y * sin_r, x * sin_r + y * cos_r);
    }
};

// Transform 컴포넌트
class Transform {
public:
    Vector2 position;
    Vector2 scale;
    float rotation;  // 도(degrees)

    // 원점 (피봇)
    Vector2 pivot;  // 0~1 범위 (0.5, 0.5 = 중앙)

    Transform()
        : position(0, 0), scale(1, 1), rotation(0), pivot(0.5f, 0.5f) {}

    // 이동
    void translate(float dx, float dy) {
        position.x += dx;
        position.y += dy;
    }

    void translate(const Vector2& delta) {
        position = position + delta;
    }

    // 앞으로 이동 (현재 방향 기준)
    void moveForward(float distance) {
        float rad = rotation * DEG_TO_RAD;
        position.x += std::cos(rad) * distance;
        position.y += std::sin(rad) * distance;
    }

    // 회전
    void rotate(float degrees) {
        rotation += degrees;
        // 0~360 범위로 정규화
        while (rotation < 0) rotation += 360;
        while (rotation >= 360) rotation -= 360;
    }

    // 특정 지점 바라보기
    void lookAt(const Vector2& target) {
        Vector2 direction = target - position;
        rotation = std::atan2(direction.y, direction.x) * RAD_TO_DEG;
    }

    // 방향 벡터 얻기
    Vector2 getForward() const {
        float rad = rotation * DEG_TO_RAD;
        return Vector2(std::cos(rad), std::sin(rad));
    }

    Vector2 getRight() const {
        float rad = (rotation + 90) * DEG_TO_RAD;
        return Vector2(std::cos(rad), std::sin(rad));
    }

    // 스케일
    void setScale(float uniformScale) {
        scale.x = uniformScale;
        scale.y = uniformScale;
    }

    void setScale(float sx, float sy) {
        scale.x = sx;
        scale.y = sy;
    }

    // 정보 출력
    void print() const {
        std::cout << "Position: (" << position.x << ", " << position.y << ")" << std::endl;
        std::cout << "Rotation: " << rotation << " degrees" << std::endl;
        std::cout << "Scale: (" << scale.x << ", " << scale.y << ")" << std::endl;
    }
};

// 게임 오브젝트 예제
class GameObject {
public:
    std::string name;
    Transform transform;

    // 물리
    Vector2 velocity;
    float angularVelocity = 0;

    GameObject(const std::string& n) : name(n) {}

    void update(float deltaTime) {
        // 속도 적용
        transform.translate(velocity * deltaTime);

        // 회전 속도 적용
        transform.rotate(angularVelocity * deltaTime);
    }

    void print() const {
        std::cout << "=== " << name << " ===" << std::endl;
        transform.print();
    }
};

int main() {
    std::cout << "=== Transform 시스템 ===" << std::endl;

    // 플레이어
    GameObject player("Player");
    player.transform.position = Vector2(100, 100);

    std::cout << "\n--- 초기 상태 ---" << std::endl;
    player.print();

    // 이동
    std::cout << "\n--- 이동 (50, 30) ---" << std::endl;
    player.transform.translate(50, 30);
    player.print();

    // 회전
    std::cout << "\n--- 회전 45도 ---" << std::endl;
    player.transform.rotate(45);
    player.print();

    // 앞으로 이동
    std::cout << "\n--- 앞으로 100 픽셀 이동 ---" << std::endl;
    player.transform.moveForward(100);
    player.print();

    // 스케일
    std::cout << "\n--- 스케일 2배 ---" << std::endl;
    player.transform.setScale(2.0f);
    player.print();

    // 타겟 바라보기
    std::cout << "\n--- 적 바라보기 ---" << std::endl;
    GameObject enemy("Enemy");
    enemy.transform.position = Vector2(300, 200);
    enemy.print();

    player.transform.lookAt(enemy.transform.position);
    std::cout << "Player가 Enemy를 바라봄:" << std::endl;
    player.print();

    // 물리 시뮬레이션
    std::cout << "\n--- 물리 시뮬레이션 ---" << std::endl;
    GameObject bullet("Bullet");
    bullet.transform.position = Vector2(0, 0);
    bullet.velocity = Vector2(100, 50);  // 초당 픽셀
    bullet.angularVelocity = 90;  // 초당 도

    float dt = 0.5f;  // 0.5초
    std::cout << "초기 상태:" << std::endl;
    bullet.print();

    std::cout << "\n" << dt << "초 후:" << std::endl;
    bullet.update(dt);
    bullet.print();

    std::cout << "\n" << dt << "초 후:" << std::endl;
    bullet.update(dt);
    bullet.print();

    std::cout << "\n=== Transform 활용 예 ===" << std::endl;
    std::cout << "- position: 캐릭터, 아이템, UI 위치" << std::endl;
    std::cout << "- rotation: 캐릭터 방향, 총알 각도, 회전 장애물" << std::endl;
    std::cout << "- scale: 보스 크기, 아이템 확대/축소 효과" << std::endl;
    std::cout << "- lookAt: 적 추적, 조준, 카메라 타겟팅" << std::endl;
    std::cout << "- moveForward: 방향 기반 이동, 총알 발사" << std::endl;

    return 0;
}
