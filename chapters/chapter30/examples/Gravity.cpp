/**
 * Chapter 30 - 중력
 *
 * 게임에서의 중력 구현
 *
 * 컴파일: g++ -std=c++17 Gravity.cpp -o Gravity
 */
#include <iostream>
#include <cmath>
#include <vector>
#include <string>

// 물리 상수
namespace Physics {
    constexpr float GRAVITY = 980.0f;      // 픽셀/초²
    constexpr float MAX_FALL_SPEED = 800.0f;
    constexpr float AIR_RESISTANCE = 0.02f;
}

// 2D 벡터
struct Vector2 {
    float x, y;

    Vector2(float x = 0, float y = 0) : x(x), y(y) {}

    Vector2 operator+(const Vector2& other) const { return Vector2(x + other.x, y + other.y); }
    Vector2 operator-(const Vector2& other) const { return Vector2(x - other.x, y - other.y); }
    Vector2 operator*(float s) const { return Vector2(x * s, y * s); }

    float length() const { return std::sqrt(x * x + y * y); }
    Vector2 normalized() const {
        float len = length();
        return len > 0 ? Vector2(x / len, y / len) : Vector2();
    }
};

// 물리 객체
class PhysicsBody {
protected:
    Vector2 position;
    Vector2 velocity;
    Vector2 acceleration;

    float mass = 1.0f;
    float gravityScale = 1.0f;  // 중력 배율
    bool useGravity = true;
    bool isGrounded = false;

public:
    std::string name;

    PhysicsBody(const std::string& n, float x, float y, float m = 1.0f)
        : name(n), position(x, y), mass(m) {}

    // 중력 적용
    void applyGravity(float deltaTime) {
        if (!useGravity || isGrounded) return;

        acceleration.y = Physics::GRAVITY * gravityScale;
    }

    // 힘 적용
    void applyForce(const Vector2& force) {
        // F = ma, a = F/m
        acceleration.x += force.x / mass;
        acceleration.y += force.y / mass;
    }

    // 충격량 적용 (즉시 속도 변경)
    void applyImpulse(const Vector2& impulse) {
        velocity.x += impulse.x / mass;
        velocity.y += impulse.y / mass;
    }

    // 물리 업데이트
    void update(float deltaTime) {
        // 중력 적용
        applyGravity(deltaTime);

        // 속도 업데이트: v = v + a * dt
        velocity.x += acceleration.x * deltaTime;
        velocity.y += acceleration.y * deltaTime;

        // 최대 낙하 속도 제한
        if (velocity.y > Physics::MAX_FALL_SPEED) {
            velocity.y = Physics::MAX_FALL_SPEED;
        }

        // 공기 저항 (선택적)
        // velocity.x *= (1.0f - Physics::AIR_RESISTANCE);

        // 위치 업데이트: p = p + v * dt
        position.x += velocity.x * deltaTime;
        position.y += velocity.y * deltaTime;

        // 가속도 리셋 (매 프레임 다시 계산)
        acceleration = Vector2(0, 0);
    }

    // 바닥 충돌 처리
    void setGrounded(bool grounded, float groundY = 0) {
        isGrounded = grounded;
        if (grounded) {
            velocity.y = 0;
            if (groundY > 0) {
                position.y = groundY;
            }
        }
    }

    // 상태 출력
    void printStatus() const {
        std::cout << name << ": pos(" << position.x << ", " << position.y << ")"
                  << " vel(" << velocity.x << ", " << velocity.y << ")"
                  << (isGrounded ? " [Grounded]" : "") << std::endl;
    }

    // Getters/Setters
    Vector2 getPosition() const { return position; }
    Vector2 getVelocity() const { return velocity; }
    void setPosition(float x, float y) { position = Vector2(x, y); }
    void setVelocity(float vx, float vy) { velocity = Vector2(vx, vy); }
    void setGravityScale(float scale) { gravityScale = scale; }
    void setUseGravity(bool use) { useGravity = use; }
    bool getIsGrounded() const { return isGrounded; }
};

// 가변 중력 (행성, 특수 구역 등)
class GravityZone {
public:
    float x, y, width, height;
    Vector2 gravityDirection;
    float gravityStrength;
    std::string name;

    GravityZone(const std::string& n, float x, float y, float w, float h,
                const Vector2& dir, float strength)
        : name(n), x(x), y(y), width(w), height(h),
          gravityDirection(dir.normalized()), gravityStrength(strength) {}

    bool contains(float px, float py) const {
        return px >= x && px < x + width && py >= y && py < y + height;
    }

    Vector2 getGravityForce() const {
        return gravityDirection * gravityStrength;
    }
};

// 중력 관리자
class GravityManager {
private:
    std::vector<GravityZone> zones;
    Vector2 defaultGravity = Vector2(0, Physics::GRAVITY);

public:
    void addZone(const GravityZone& zone) {
        zones.push_back(zone);
        std::cout << "Added gravity zone: " << zone.name << std::endl;
    }

    Vector2 getGravityAt(float x, float y) const {
        // 특수 구역 체크
        for (const auto& zone : zones) {
            if (zone.contains(x, y)) {
                return zone.getGravityForce();
            }
        }
        return defaultGravity;
    }
};

int main() {
    std::cout << "=== 중력 ===" << std::endl;

    // 기본 중력
    std::cout << "\n--- 기본 중력 낙하 ---" << std::endl;

    PhysicsBody ball("Ball", 100, 0);
    float groundY = 400;
    float dt = 0.016f;

    std::cout << "Starting position: (100, 0)" << std::endl;
    std::cout << "Ground at y=" << groundY << std::endl;

    for (int frame = 0; frame < 50; frame++) {
        ball.update(dt);

        // 바닥 충돌 체크
        if (ball.getPosition().y >= groundY) {
            ball.setGrounded(true, groundY);
        }

        if (frame % 10 == 0 || ball.getIsGrounded()) {
            std::cout << "Frame " << frame << ": ";
            ball.printStatus();
        }

        if (ball.getIsGrounded()) break;
    }

    // 다른 질량
    std::cout << "\n--- 질량에 따른 낙하 ---" << std::endl;
    std::cout << "(물리적으로 질량은 낙하 속도에 영향 없음, 충격에만 영향)" << std::endl;

    PhysicsBody light("Light", 0, 0, 0.5f);
    PhysicsBody heavy("Heavy", 0, 0, 5.0f);

    for (int frame = 0; frame < 20; frame++) {
        light.update(dt);
        heavy.update(dt);

        if (frame % 5 == 0) {
            std::cout << "Frame " << frame << ":" << std::endl;
            std::cout << "  Light (m=0.5): y=" << light.getPosition().y << std::endl;
            std::cout << "  Heavy (m=5.0): y=" << heavy.getPosition().y << std::endl;
        }
    }

    // 중력 배율
    std::cout << "\n--- 중력 배율 ---" << std::endl;

    PhysicsBody normal("Normal", 0, 0);
    PhysicsBody floaty("Floaty", 100, 0);
    PhysicsBody heavy2("Heavy", 200, 0);

    normal.setGravityScale(1.0f);
    floaty.setGravityScale(0.3f);  // 느린 낙하 (물속, 우주 등)
    heavy2.setGravityScale(2.0f);   // 빠른 낙하

    for (int frame = 0; frame < 30; frame++) {
        normal.update(dt);
        floaty.update(dt);
        heavy2.update(dt);

        if (frame % 10 == 0) {
            std::cout << "Frame " << frame << ":" << std::endl;
            std::cout << "  Normal (1.0x): y=" << normal.getPosition().y << std::endl;
            std::cout << "  Floaty (0.3x): y=" << floaty.getPosition().y << std::endl;
            std::cout << "  Heavy (2.0x): y=" << heavy2.getPosition().y << std::endl;
        }
    }

    // 힘 적용
    std::cout << "\n--- 힘 적용 ---" << std::endl;

    PhysicsBody projectile("Projectile", 0, 300);
    projectile.setGrounded(true, 300);
    projectile.setGrounded(false);  // 발사

    // 발사 (충격량)
    projectile.applyImpulse(Vector2(200, -400));
    std::cout << "Launched projectile!" << std::endl;

    for (int frame = 0; frame < 60; frame++) {
        projectile.update(dt);

        if (projectile.getPosition().y >= 300) {
            projectile.setGrounded(true, 300);
        }

        if (frame % 10 == 0) {
            projectile.printStatus();
        }

        if (projectile.getIsGrounded()) {
            std::cout << "Projectile landed!" << std::endl;
            break;
        }
    }

    // 가변 중력 구역
    std::cout << "\n--- 가변 중력 구역 ---" << std::endl;

    GravityManager gravityMgr;

    // 무중력 구역
    gravityMgr.addZone(GravityZone("Zero-G Zone", 0, 100, 200, 100,
                                    Vector2(0, 0), 0));

    // 역중력 구역
    gravityMgr.addZone(GravityZone("Reverse Zone", 200, 100, 200, 100,
                                    Vector2(0, -1), 500));

    // 횡중력 구역
    gravityMgr.addZone(GravityZone("Side Zone", 400, 100, 200, 100,
                                    Vector2(1, 0), 300));

    // 테스트
    std::cout << "\nGravity at (100, 150) [Zero-G]: ";
    Vector2 g1 = gravityMgr.getGravityAt(100, 150);
    std::cout << "(" << g1.x << ", " << g1.y << ")" << std::endl;

    std::cout << "Gravity at (300, 150) [Reverse]: ";
    Vector2 g2 = gravityMgr.getGravityAt(300, 150);
    std::cout << "(" << g2.x << ", " << g2.y << ")" << std::endl;

    std::cout << "Gravity at (500, 150) [Side]: ";
    Vector2 g3 = gravityMgr.getGravityAt(500, 150);
    std::cout << "(" << g3.x << ", " << g3.y << ")" << std::endl;

    std::cout << "Gravity at (100, 300) [Default]: ";
    Vector2 g4 = gravityMgr.getGravityAt(100, 300);
    std::cout << "(" << g4.x << ", " << g4.y << ")" << std::endl;

    std::cout << "\n=== 중력 활용 ===" << std::endl;
    std::cout << "- 기본 낙하 및 점프" << std::endl;
    std::cout << "- 물속 (낮은 중력 배율)" << std::endl;
    std::cout << "- 우주 (무중력 또는 약한 중력)" << std::endl;
    std::cout << "- 특수 스테이지 (역중력, 횡중력)" << std::endl;
    std::cout << "- 투사체 포물선 운동" << std::endl;

    return 0;
}
