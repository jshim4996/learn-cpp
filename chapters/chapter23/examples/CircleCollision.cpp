/**
 * Chapter 23 - 원형 충돌
 *
 * 원형 충돌 감지 및 해결
 */
#include <iostream>
#include <cmath>
#include <vector>
#include <string>

const float PI = 3.14159265f;

// 2D 벡터
struct Vector2 {
    float x, y;

    Vector2(float x = 0, float y = 0) : x(x), y(y) {}

    Vector2 operator+(const Vector2& other) const { return Vector2(x + other.x, y + other.y); }
    Vector2 operator-(const Vector2& other) const { return Vector2(x - other.x, y - other.y); }
    Vector2 operator*(float s) const { return Vector2(x * s, y * s); }

    float length() const { return std::sqrt(x * x + y * y); }
    float lengthSquared() const { return x * x + y * y; }

    Vector2 normalized() const {
        float len = length();
        return (len > 0) ? Vector2(x / len, y / len) : Vector2();
    }

    float dot(const Vector2& other) const { return x * other.x + y * other.y; }
};

// 원형 경계
struct Circle {
    float x, y;     // 중심
    float radius;

    Circle(float x = 0, float y = 0, float r = 0) : x(x), y(y), radius(r) {}

    Vector2 center() const { return Vector2(x, y); }

    // 점이 원 안에 있는지
    bool containsPoint(float px, float py) const {
        float dx = px - x;
        float dy = py - y;
        return (dx * dx + dy * dy) <= (radius * radius);
    }

    // 다른 원과 충돌
    bool intersects(const Circle& other) const {
        float dx = other.x - x;
        float dy = other.y - y;
        float distSq = dx * dx + dy * dy;
        float radiusSum = radius + other.radius;
        return distSq <= (radiusSum * radiusSum);
    }

    // 충돌 깊이 (겹침량)
    float getOverlapDepth(const Circle& other) const {
        float dx = other.x - x;
        float dy = other.y - y;
        float dist = std::sqrt(dx * dx + dy * dy);
        float radiusSum = radius + other.radius;
        return radiusSum - dist;
    }

    // 충돌 법선 (this에서 other 방향)
    Vector2 getCollisionNormal(const Circle& other) const {
        Vector2 dir(other.x - x, other.y - y);
        return dir.normalized();
    }
};

// AABB 구조체 (원-사각형 충돌용)
struct AABB {
    float x, y, width, height;

    AABB(float x, float y, float w, float h) : x(x), y(y), width(w), height(h) {}

    float left() const { return x; }
    float right() const { return x + width; }
    float top() const { return y; }
    float bottom() const { return y + height; }
};

// 원-AABB 충돌
bool circleAABBIntersect(const Circle& circle, const AABB& box) {
    // 원의 중심에서 가장 가까운 사각형 위의 점 찾기
    float closestX = std::max(box.left(), std::min(circle.x, box.right()));
    float closestY = std::max(box.top(), std::min(circle.y, box.bottom()));

    // 거리 계산
    float dx = circle.x - closestX;
    float dy = circle.y - closestY;
    float distSq = dx * dx + dy * dy;

    return distSq <= (circle.radius * circle.radius);
}

// 게임 오브젝트 (원형 충돌체)
class CircleObject {
public:
    std::string name;
    Vector2 position;
    Vector2 velocity;
    float radius;
    float mass = 1.0f;
    bool kinematic = false;  // true면 물리 영향 안 받음

    CircleObject(const std::string& n, float x, float y, float r)
        : name(n), position(x, y), radius(r) {}

    Circle getBounds() const {
        return Circle(position.x, position.y, radius);
    }

    void move(const Vector2& delta) {
        position = position + delta;
    }
};

// 충돌 정보
struct CircleCollisionInfo {
    CircleObject* other = nullptr;
    Vector2 normal;
    float depth = 0;
    bool collided = false;
};

// 충돌 감지
CircleCollisionInfo checkCircleCollision(CircleObject& a, CircleObject& b) {
    CircleCollisionInfo info;
    Circle boundsA = a.getBounds();
    Circle boundsB = b.getBounds();

    if (boundsA.intersects(boundsB)) {
        info.collided = true;
        info.other = &b;
        info.normal = boundsA.getCollisionNormal(boundsB);
        info.depth = boundsA.getOverlapDepth(boundsB);
    }

    return info;
}

// 충돌 해결 (밀어내기)
void resolveCircleCollision(CircleObject& a, CircleObject& b, const CircleCollisionInfo& info) {
    if (!info.collided) return;

    // 질량 비율로 밀기
    float totalMass = a.mass + b.mass;
    float ratioA = b.mass / totalMass;
    float ratioB = a.mass / totalMass;

    Vector2 push = info.normal * info.depth;

    if (!a.kinematic) {
        a.move(push * (-ratioA));
    }
    if (!b.kinematic) {
        b.move(push * ratioB);
    }

    std::cout << a.name << " and " << b.name << " resolved (depth: " << info.depth << ")" << std::endl;
}

// 탄성 충돌 (물리적)
void elasticCollision(CircleObject& a, CircleObject& b, const CircleCollisionInfo& info) {
    if (!info.collided || a.kinematic || b.kinematic) return;

    Vector2 n = info.normal;

    // 상대 속도
    Vector2 rv = b.velocity - a.velocity;
    float velAlongNormal = rv.dot(n);

    // 이미 멀어지고 있으면 스킵
    if (velAlongNormal > 0) return;

    // 반발 계수
    float restitution = 0.8f;

    // 충격량
    float j = -(1 + restitution) * velAlongNormal;
    j /= (1 / a.mass + 1 / b.mass);

    // 속도 변경
    Vector2 impulse = n * j;
    a.velocity = a.velocity - impulse * (1 / a.mass);
    b.velocity = b.velocity + impulse * (1 / b.mass);
}

int main() {
    std::cout << "=== 원형 충돌 감지 ===" << std::endl;

    // 기본 원 충돌
    std::cout << "\n--- 기본 원 충돌 ---" << std::endl;

    Circle c1(100, 100, 30);
    Circle c2(140, 100, 30);
    Circle c3(200, 200, 20);

    std::cout << "Circle1: center(" << c1.x << "," << c1.y << ") r=" << c1.radius << std::endl;
    std::cout << "Circle2: center(" << c2.x << "," << c2.y << ") r=" << c2.radius << std::endl;
    std::cout << "Circle3: center(" << c3.x << "," << c3.y << ") r=" << c3.radius << std::endl;

    std::cout << "\nC1 intersects C2: " << c1.intersects(c2) << std::endl;
    std::cout << "C1 intersects C3: " << c1.intersects(c3) << std::endl;

    if (c1.intersects(c2)) {
        std::cout << "Overlap depth: " << c1.getOverlapDepth(c2) << std::endl;
        Vector2 n = c1.getCollisionNormal(c2);
        std::cout << "Collision normal: (" << n.x << ", " << n.y << ")" << std::endl;
    }

    // 점 포함
    std::cout << "\nC1 contains (110, 110): " << c1.containsPoint(110, 110) << std::endl;
    std::cout << "C1 contains (150, 150): " << c1.containsPoint(150, 150) << std::endl;

    // 원-AABB 충돌
    std::cout << "\n--- 원-AABB 충돌 ---" << std::endl;

    AABB box(80, 80, 60, 40);
    std::cout << "Box: (" << box.x << "," << box.y << ") " << box.width << "x" << box.height << std::endl;

    std::cout << "C1 intersects Box: " << circleAABBIntersect(c1, box) << std::endl;
    std::cout << "C3 intersects Box: " << circleAABBIntersect(c3, box) << std::endl;

    // 게임 오브젝트 충돌
    std::cout << "\n--- 게임 오브젝트 충돌 ---" << std::endl;

    CircleObject player("Player", 100, 100, 20);
    CircleObject enemy("Enemy", 130, 110, 25);
    CircleObject wall("Wall", 200, 100, 50);
    wall.kinematic = true;
    wall.mass = 1000;

    player.velocity = Vector2(50, 0);
    enemy.velocity = Vector2(-30, 0);

    // 플레이어-적 충돌
    CircleCollisionInfo info = checkCircleCollision(player, enemy);
    if (info.collided) {
        std::cout << "Player collided with Enemy!" << std::endl;
        resolveCircleCollision(player, enemy, info);
        elasticCollision(player, enemy, info);

        std::cout << "Player velocity: (" << player.velocity.x << ", " << player.velocity.y << ")" << std::endl;
        std::cout << "Enemy velocity: (" << enemy.velocity.x << ", " << enemy.velocity.y << ")" << std::endl;
    }

    // 당구공 시뮬레이션
    std::cout << "\n--- 당구공 시뮬레이션 ---" << std::endl;

    std::vector<CircleObject> balls;
    balls.emplace_back("Ball1", 100, 200, 15);
    balls.emplace_back("Ball2", 140, 200, 15);
    balls.emplace_back("Ball3", 180, 200, 15);

    balls[0].velocity = Vector2(100, 0);  // 첫 번째 공만 이동

    // 간단한 시뮬레이션
    float dt = 0.016f;
    for (int step = 0; step < 5; step++) {
        std::cout << "\nStep " << step << ":" << std::endl;

        // 이동
        for (auto& ball : balls) {
            ball.position = ball.position + ball.velocity * dt;
        }

        // 충돌 체크
        for (size_t i = 0; i < balls.size(); i++) {
            for (size_t j = i + 1; j < balls.size(); j++) {
                CircleCollisionInfo collision = checkCircleCollision(balls[i], balls[j]);
                if (collision.collided) {
                    resolveCircleCollision(balls[i], balls[j], collision);
                    elasticCollision(balls[i], balls[j], collision);
                }
            }
        }

        // 상태 출력
        for (const auto& ball : balls) {
            std::cout << "  " << ball.name << ": pos(" << ball.position.x << "," << ball.position.y << ")"
                      << " vel(" << ball.velocity.x << "," << ball.velocity.y << ")" << std::endl;
        }
    }

    std::cout << "\n=== 원형 충돌 활용 ===" << std::endl;
    std::cout << "- 캐릭터 충돌 (근사치)" << std::endl;
    std::cout << "- 총알, 파티클" << std::endl;
    std::cout << "- 범위 공격 판정" << std::endl;
    std::cout << "- 당구, 핀볼 물리" << std::endl;

    std::cout << "\n=== 원형 충돌 장단점 ===" << std::endl;
    std::cout << "장점: 회전 무관, 계산 빠름" << std::endl;
    std::cout << "단점: 길쭉한 객체에 부적합" << std::endl;

    return 0;
}
