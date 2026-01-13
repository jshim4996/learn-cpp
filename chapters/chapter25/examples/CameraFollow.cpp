/**
 * Chapter 25 - 카메라 따라가기
 *
 * 대상을 부드럽게 따라가는 카메라
 *
 * 컴파일: g++ -std=c++17 CameraFollow.cpp -o CameraFollow
 */
#include <iostream>
#include <cmath>
#include <algorithm>

// 2D 벡터
struct Vector2 {
    float x, y;

    Vector2(float x = 0, float y = 0) : x(x), y(y) {}

    Vector2 operator+(const Vector2& other) const { return Vector2(x + other.x, y + other.y); }
    Vector2 operator-(const Vector2& other) const { return Vector2(x - other.x, y - other.y); }
    Vector2 operator*(float s) const { return Vector2(x * s, y * s); }

    float length() const { return std::sqrt(x * x + y * y); }

    static Vector2 lerp(const Vector2& a, const Vector2& b, float t) {
        return Vector2(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t);
    }
};

// 따라가기 모드
enum class FollowMode {
    Instant,    // 즉시 이동
    Lerp,       // 선형 보간
    SmoothDamp, // 부드러운 감쇠
    DeadZone    // 데드존 (일정 범위 벗어나면 이동)
};

// 카메라 경계
struct CameraBounds {
    float minX = -9999, maxX = 9999;
    float minY = -9999, maxY = 9999;
    bool enabled = false;
};

// 따라가기 카메라
class FollowCamera {
private:
    Vector2 position;
    Vector2 velocity;  // SmoothDamp용

    int viewWidth;
    int viewHeight;
    float zoom = 1.0f;

    // 따라가기 설정
    FollowMode mode = FollowMode::Lerp;
    float followSpeed = 5.0f;      // Lerp 속도
    float smoothTime = 0.3f;       // SmoothDamp 시간
    float deadZoneWidth = 100.0f;  // 데드존 너비
    float deadZoneHeight = 80.0f;  // 데드존 높이

    Vector2 offset;  // 타겟 오프셋
    CameraBounds bounds;

public:
    FollowCamera(int width, int height)
        : viewWidth(width), viewHeight(height) {}

    void setMode(FollowMode m) { mode = m; }
    void setFollowSpeed(float speed) { followSpeed = speed; }
    void setSmoothTime(float time) { smoothTime = time; }
    void setDeadZone(float w, float h) { deadZoneWidth = w; deadZoneHeight = h; }
    void setOffset(float x, float y) { offset = Vector2(x, y); }

    void setBounds(float minX, float maxX, float minY, float maxY) {
        bounds.minX = minX;
        bounds.maxX = maxX;
        bounds.minY = minY;
        bounds.maxY = maxY;
        bounds.enabled = true;
    }

    void disableBounds() { bounds.enabled = false; }

    // 타겟 따라가기
    void follow(const Vector2& targetPos, float deltaTime) {
        // 타겟 위치 (오프셋 적용)
        Vector2 target = targetPos + offset;

        // 카메라 중심이 타겟에 오도록
        Vector2 desiredPos(
            target.x - viewWidth / (2.0f * zoom),
            target.y - viewHeight / (2.0f * zoom)
        );

        switch (mode) {
            case FollowMode::Instant:
                position = desiredPos;
                break;

            case FollowMode::Lerp:
                position = Vector2::lerp(position, desiredPos, followSpeed * deltaTime);
                break;

            case FollowMode::SmoothDamp:
                smoothDamp(desiredPos, deltaTime);
                break;

            case FollowMode::DeadZone:
                applyDeadZone(target, deltaTime);
                break;
        }

        // 경계 제한
        if (bounds.enabled) {
            clampToBounds();
        }
    }

    Vector2 getPosition() const { return position; }
    void setPosition(const Vector2& pos) { position = pos; }

    // 화면 중심 (월드 좌표)
    Vector2 getCenter() const {
        return Vector2(
            position.x + viewWidth / (2.0f * zoom),
            position.y + viewHeight / (2.0f * zoom)
        );
    }

private:
    // SmoothDamp 알고리즘 (Unity 스타일)
    void smoothDamp(const Vector2& target, float deltaTime) {
        float omega = 2.0f / smoothTime;
        float x = omega * deltaTime;
        float exp = 1.0f / (1.0f + x + 0.48f * x * x + 0.235f * x * x * x);

        Vector2 change = position - target;
        Vector2 temp = (velocity + change * omega) * deltaTime;
        velocity = (velocity - temp * omega) * exp;
        position = target + (change + temp) * exp;
    }

    // 데드존 적용
    void applyDeadZone(const Vector2& target, float deltaTime) {
        Vector2 center = getCenter();

        float halfDeadW = deadZoneWidth / 2.0f;
        float halfDeadH = deadZoneHeight / 2.0f;

        float dx = 0, dy = 0;

        // 데드존 벗어났을 때만 이동
        if (target.x < center.x - halfDeadW) {
            dx = target.x - (center.x - halfDeadW);
        } else if (target.x > center.x + halfDeadW) {
            dx = target.x - (center.x + halfDeadW);
        }

        if (target.y < center.y - halfDeadH) {
            dy = target.y - (center.y - halfDeadH);
        } else if (target.y > center.y + halfDeadH) {
            dy = target.y - (center.y + halfDeadH);
        }

        // 부드럽게 이동
        position.x += dx * followSpeed * deltaTime;
        position.y += dy * followSpeed * deltaTime;
    }

    // 경계 제한
    void clampToBounds() {
        float viewW = viewWidth / zoom;
        float viewH = viewHeight / zoom;

        position.x = std::max(bounds.minX, std::min(position.x, bounds.maxX - viewW));
        position.y = std::max(bounds.minY, std::min(position.y, bounds.maxY - viewH));
    }
};

// 플레이어 (시뮬레이션용)
struct Player {
    Vector2 position;
    float speed = 200.0f;

    void moveLeft(float dt) { position.x -= speed * dt; }
    void moveRight(float dt) { position.x += speed * dt; }
    void moveUp(float dt) { position.y -= speed * dt; }
    void moveDown(float dt) { position.y += speed * dt; }
};

int main() {
    std::cout << "=== 카메라 따라가기 ===" << std::endl;

    FollowCamera camera(800, 600);
    Player player;
    player.position = Vector2(400, 300);

    float dt = 0.016f;  // 60 FPS

    // 1. 즉시 따라가기
    std::cout << "\n--- Instant Follow ---" << std::endl;
    camera.setMode(FollowMode::Instant);
    camera.setPosition(Vector2(0, 0));

    std::cout << "Initial camera: (" << camera.getPosition().x << ", " << camera.getPosition().y << ")" << std::endl;
    camera.follow(player.position, dt);
    std::cout << "After follow: (" << camera.getPosition().x << ", " << camera.getPosition().y << ")" << std::endl;

    // 2. 선형 보간
    std::cout << "\n--- Lerp Follow ---" << std::endl;
    camera.setMode(FollowMode::Lerp);
    camera.setFollowSpeed(3.0f);
    camera.setPosition(Vector2(0, 0));

    player.position = Vector2(500, 400);

    for (int i = 0; i < 10; i++) {
        camera.follow(player.position, dt);
        std::cout << "Frame " << i << ": camera (" << camera.getPosition().x
                  << ", " << camera.getPosition().y << ")" << std::endl;
    }

    // 3. SmoothDamp
    std::cout << "\n--- SmoothDamp Follow ---" << std::endl;
    camera.setMode(FollowMode::SmoothDamp);
    camera.setSmoothTime(0.2f);
    camera.setPosition(Vector2(0, 0));

    player.position = Vector2(600, 300);

    for (int i = 0; i < 15; i++) {
        camera.follow(player.position, dt);
        std::cout << "Frame " << i << ": camera (" << camera.getPosition().x
                  << ", " << camera.getPosition().y << ")" << std::endl;
    }

    // 4. 데드존
    std::cout << "\n--- DeadZone Follow ---" << std::endl;
    camera.setMode(FollowMode::DeadZone);
    camera.setDeadZone(100, 80);
    camera.setFollowSpeed(5.0f);
    camera.setPosition(Vector2(0, 0));

    player.position = Vector2(400, 300);
    camera.follow(player.position, dt);

    std::cout << "Player in dead zone - camera stays still:" << std::endl;
    for (int i = 0; i < 5; i++) {
        player.moveRight(dt);  // 조금씩 이동
        camera.follow(player.position, dt);
        std::cout << "  Player: (" << player.position.x << ", " << player.position.y << ")";
        std::cout << " Camera: (" << camera.getPosition().x << ", " << camera.getPosition().y << ")" << std::endl;
    }

    std::cout << "\nPlayer leaving dead zone - camera follows:" << std::endl;
    for (int i = 0; i < 20; i++) {
        player.moveRight(dt);
        camera.follow(player.position, dt);
    }
    std::cout << "  Player: (" << player.position.x << ", " << player.position.y << ")";
    std::cout << " Camera: (" << camera.getPosition().x << ", " << camera.getPosition().y << ")" << std::endl;

    // 5. 경계 제한
    std::cout << "\n--- Camera Bounds ---" << std::endl;
    camera.setMode(FollowMode::Instant);
    camera.setBounds(0, 1600, 0, 1200);  // 맵 크기 제한

    player.position = Vector2(100, 100);  // 왼쪽 상단
    camera.follow(player.position, dt);
    std::cout << "Player at corner (100,100): camera (" << camera.getPosition().x
              << ", " << camera.getPosition().y << ")" << std::endl;

    player.position = Vector2(1500, 1000);  // 오른쪽 하단
    camera.follow(player.position, dt);
    std::cout << "Player at corner (1500,1000): camera (" << camera.getPosition().x
              << ", " << camera.getPosition().y << ")" << std::endl;

    std::cout << "\n=== 따라가기 모드 비교 ===" << std::endl;
    std::cout << "Instant: 즉각 반응, 빠른 게임에 적합" << std::endl;
    std::cout << "Lerp: 부드러운 추적, 일반적인 선택" << std::endl;
    std::cout << "SmoothDamp: 가장 자연스러운 감속" << std::endl;
    std::cout << "DeadZone: 불필요한 카메라 흔들림 방지" << std::endl;

    return 0;
}
