/**
 * Chapter 30 - 플랫폼 충돌
 *
 * 플랫포머 게임의 플랫폼 충돌 처리
 *
 * 컴파일: g++ -std=c++17 PlatformCollision.cpp -o PlatformCollision
 */
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <string>

// 플랫폼 타입
enum class PlatformType {
    Solid,      // 완전 고체 (모든 방향에서 충돌)
    OneWay,     // 단방향 (위에서만 충돌)
    Passthrough // 통과 가능 (조건부)
};

// AABB
struct AABB {
    float x, y, width, height;

    float left() const { return x; }
    float right() const { return x + width; }
    float top() const { return y; }
    float bottom() const { return y + height; }
    float centerX() const { return x + width / 2; }
    float centerY() const { return y + height / 2; }
};

// 플랫폼
struct Platform {
    AABB bounds;
    PlatformType type;
    std::string name;

    // 이동 플랫폼용
    bool moving = false;
    float startX, endX;
    float speed = 50.0f;
    bool movingRight = true;

    Platform(const std::string& n, float x, float y, float w, float h, PlatformType t)
        : name(n), bounds{x, y, w, h}, type(t), startX(x), endX(x) {}

    void setMoving(float start, float end, float spd) {
        moving = true;
        startX = start;
        endX = end;
        speed = spd;
        bounds.x = start;
    }

    void update(float deltaTime) {
        if (!moving) return;

        if (movingRight) {
            bounds.x += speed * deltaTime;
            if (bounds.x >= endX) {
                bounds.x = endX;
                movingRight = false;
            }
        } else {
            bounds.x -= speed * deltaTime;
            if (bounds.x <= startX) {
                bounds.x = startX;
                movingRight = true;
            }
        }
    }

    float getVelocityX() const {
        if (!moving) return 0;
        return movingRight ? speed : -speed;
    }
};

// 충돌 결과
struct CollisionResult {
    bool collided = false;
    bool onGround = false;
    bool hitCeiling = false;
    bool hitLeft = false;
    bool hitRight = false;
    Platform* platform = nullptr;
    float pushX = 0, pushY = 0;
};

// 플레이어
class Platformer {
private:
    AABB bounds;
    float velocityX = 0, velocityY = 0;
    bool onGround = false;
    bool wasOnGround = false;
    Platform* standingPlatform = nullptr;

    // 물리 상수
    const float GRAVITY = 980.0f;
    const float MAX_FALL = 600.0f;
    const float MOVE_SPEED = 200.0f;
    const float JUMP_FORCE = 400.0f;

    // 단방향 플랫폼 통과
    bool passingThrough = false;

public:
    Platformer(float x, float y, float w, float h)
        : bounds{x, y, w, h} {}

    void setInput(bool left, bool right, bool jump, bool down) {
        // 좌우 이동
        if (left && !right) velocityX = -MOVE_SPEED;
        else if (right && !left) velocityX = MOVE_SPEED;
        else velocityX = 0;

        // 점프
        if (jump && onGround) {
            velocityY = -JUMP_FORCE;
            onGround = false;
        }

        // 아래키 - 단방향 플랫폼 통과
        if (down && onGround && standingPlatform) {
            if (standingPlatform->type == PlatformType::OneWay) {
                passingThrough = true;
                onGround = false;
                bounds.y += 2;  // 약간 아래로
            }
        }
    }

    void update(float deltaTime, std::vector<Platform>& platforms) {
        wasOnGround = onGround;

        // 중력
        if (!onGround) {
            velocityY += GRAVITY * deltaTime;
            velocityY = std::min(velocityY, MAX_FALL);
        }

        // 이동 플랫폼 따라가기
        if (onGround && standingPlatform && standingPlatform->moving) {
            bounds.x += standingPlatform->getVelocityX() * deltaTime;
        }

        // X축 이동 및 충돌
        bounds.x += velocityX * deltaTime;
        resolveHorizontalCollisions(platforms);

        // Y축 이동 및 충돌
        bounds.y += velocityY * deltaTime;
        resolveVerticalCollisions(platforms);

        // 통과 상태 해제
        if (passingThrough && velocityY > 0) {
            // 어느 정도 떨어지면 해제
            passingThrough = false;
        }
    }

    void printStatus() const {
        std::cout << "Player: (" << bounds.x << ", " << bounds.y << ")";
        std::cout << " vel(" << velocityX << ", " << velocityY << ")";
        std::cout << (onGround ? " [Ground]" : " [Air]");
        if (standingPlatform) {
            std::cout << " on " << standingPlatform->name;
        }
        std::cout << std::endl;
    }

    float getX() const { return bounds.x; }
    float getY() const { return bounds.y; }
    bool isOnGround() const { return onGround; }

private:
    void resolveHorizontalCollisions(std::vector<Platform>& platforms) {
        for (auto& platform : platforms) {
            if (platform.type == PlatformType::OneWay) continue;  // 단방향은 X축 충돌 없음

            if (!intersects(bounds, platform.bounds)) continue;

            // 겹침량 계산
            float overlapLeft = bounds.right() - platform.bounds.left();
            float overlapRight = platform.bounds.right() - bounds.left();

            // 더 작은 방향으로 밀기
            if (overlapLeft < overlapRight) {
                bounds.x -= overlapLeft;
                velocityX = 0;
            } else {
                bounds.x += overlapRight;
                velocityX = 0;
            }
        }
    }

    void resolveVerticalCollisions(std::vector<Platform>& platforms) {
        onGround = false;
        standingPlatform = nullptr;

        for (auto& platform : platforms) {
            if (!intersects(bounds, platform.bounds)) continue;

            float overlapTop = bounds.bottom() - platform.bounds.top();
            float overlapBottom = platform.bounds.bottom() - bounds.top();

            bool fromAbove = (overlapTop < overlapBottom) && velocityY >= 0;
            bool fromBelow = (overlapBottom < overlapTop) && velocityY < 0;

            // 단방향 플랫폼 처리
            if (platform.type == PlatformType::OneWay) {
                if (passingThrough) continue;  // 통과 중
                if (!fromAbove) continue;      // 위에서만 충돌
                // 발이 플랫폼 위에 있을 때만 충돌
                if (bounds.bottom() - velocityY * 0.016f > platform.bounds.top() + 5) continue;
            }

            if (fromAbove) {
                // 위에서 착지
                bounds.y = platform.bounds.top() - bounds.height;
                velocityY = 0;
                onGround = true;
                standingPlatform = &platform;
            } else if (fromBelow && platform.type == PlatformType::Solid) {
                // 아래에서 머리 충돌
                bounds.y = platform.bounds.bottom();
                velocityY = 0;
            }
        }
    }

    bool intersects(const AABB& a, const AABB& b) const {
        return !(a.right() <= b.left() || a.left() >= b.right() ||
                 a.bottom() <= b.top() || a.top() >= b.bottom());
    }
};

int main() {
    std::cout << "=== 플랫폼 충돌 ===" << std::endl;

    // 플랫폼 생성
    std::vector<Platform> platforms;

    // 바닥
    platforms.emplace_back("Ground", 0, 400, 800, 50, PlatformType::Solid);

    // 고체 플랫폼
    platforms.emplace_back("Block", 100, 300, 100, 30, PlatformType::Solid);

    // 단방향 플랫폼
    platforms.emplace_back("OneWay1", 250, 350, 120, 20, PlatformType::OneWay);
    platforms.emplace_back("OneWay2", 250, 280, 120, 20, PlatformType::OneWay);

    // 이동 플랫폼
    Platform movingPlat("Moving", 400, 320, 80, 20, PlatformType::Solid);
    movingPlat.setMoving(400, 600, 100);
    platforms.push_back(movingPlat);

    std::cout << "\n플랫폼 목록:" << std::endl;
    for (const auto& p : platforms) {
        std::cout << "  " << p.name << " at (" << p.bounds.x << ", " << p.bounds.y << ")";
        std::cout << " " << p.bounds.width << "x" << p.bounds.height;
        switch (p.type) {
            case PlatformType::Solid: std::cout << " [Solid]"; break;
            case PlatformType::OneWay: std::cout << " [OneWay]"; break;
            case PlatformType::Passthrough: std::cout << " [Pass]"; break;
        }
        if (p.moving) std::cout << " [Moving]";
        std::cout << std::endl;
    }

    // 플레이어 생성
    Platformer player(50, 200, 24, 32);

    float dt = 0.016f;

    // 1. 낙하 및 착지
    std::cout << "\n--- 1. 낙하 및 착지 ---" << std::endl;
    for (int frame = 0; frame < 40; frame++) {
        player.update(dt, platforms);
        if (frame % 10 == 0 || player.isOnGround()) {
            player.printStatus();
            if (player.isOnGround()) break;
        }
    }

    // 2. 고체 플랫폼 점프
    std::cout << "\n--- 2. 고체 플랫폼 점프 ---" << std::endl;
    player.setInput(true, false, true, false);  // 왼쪽 + 점프
    player.update(dt, platforms);
    player.printStatus();

    for (int frame = 0; frame < 30; frame++) {
        player.setInput(true, false, false, false);  // 왼쪽만
        player.update(dt, platforms);
        if (frame % 10 == 0) player.printStatus();
    }

    // 3. 단방향 플랫폼
    std::cout << "\n--- 3. 단방향 플랫폼 ---" << std::endl;

    // 플레이어를 단방향 플랫폼 아래에 배치
    Platformer player2(280, 380, 24, 32);
    player2.setInput(false, false, true, false);  // 점프

    for (int frame = 0; frame < 50; frame++) {
        if (frame > 0) {
            player2.setInput(false, false, false, false);
        }
        player2.update(dt, platforms);

        if (frame % 10 == 0) {
            std::cout << "Frame " << frame << ": ";
            player2.printStatus();
        }
    }

    // 아래로 통과
    std::cout << "\n아래로 통과 (Down + 단방향 플랫폼):" << std::endl;
    player2.setInput(false, false, false, true);  // 아래 키
    player2.update(dt, platforms);
    player2.printStatus();

    for (int frame = 0; frame < 20; frame++) {
        player2.setInput(false, false, false, false);
        player2.update(dt, platforms);
    }
    player2.printStatus();

    // 4. 이동 플랫폼
    std::cout << "\n--- 4. 이동 플랫폼 ---" << std::endl;

    Platformer player3(420, 280, 24, 32);

    for (int frame = 0; frame < 60; frame++) {
        // 플랫폼 업데이트
        for (auto& p : platforms) {
            p.update(dt);
        }

        player3.update(dt, platforms);

        if (frame % 15 == 0) {
            std::cout << "Frame " << frame << ": ";
            player3.printStatus();
            // 이동 플랫폼 위치
            std::cout << "  Moving platform at x=" << platforms.back().bounds.x << std::endl;
        }
    }

    std::cout << "\n=== 플랫폼 충돌 팁 ===" << std::endl;
    std::cout << "1. X/Y 축 분리 처리" << std::endl;
    std::cout << "2. 단방향: 위에서 내려올 때만 충돌" << std::endl;
    std::cout << "3. 이동 플랫폼: 플레이어도 함께 이동" << std::endl;
    std::cout << "4. 아래 통과: 아래 키 + 단방향 플랫폼" << std::endl;
    std::cout << "5. 슬로프는 별도 처리 필요" << std::endl;

    return 0;
}
