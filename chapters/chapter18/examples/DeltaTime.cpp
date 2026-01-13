/**
 * Chapter 18 - 프레임 레이트 제어 (Delta Time)
 *
 * 프레임 독립적인 움직임 구현
 */
#include <iostream>
#include <chrono>
#include <thread>
#include <cmath>

class Timer {
private:
    std::chrono::high_resolution_clock::time_point lastTime;
    std::chrono::high_resolution_clock::time_point startTime;
    float deltaTime = 0.0f;
    float totalTime = 0.0f;
    int frameCount = 0;
    float fps = 0.0f;

public:
    void start() {
        startTime = std::chrono::high_resolution_clock::now();
        lastTime = startTime;
    }

    void update() {
        auto currentTime = std::chrono::high_resolution_clock::now();

        // 델타 타임 계산 (초 단위)
        deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();
        lastTime = currentTime;

        // 총 시간
        totalTime = std::chrono::duration<float>(currentTime - startTime).count();

        // FPS 계산
        frameCount++;
        if (totalTime > 0) {
            fps = frameCount / totalTime;
        }
    }

    float getDeltaTime() const { return deltaTime; }
    float getTotalTime() const { return totalTime; }
    float getFPS() const { return fps; }
    int getFrameCount() const { return frameCount; }
};

// 게임 오브젝트 (이동 예제)
class Player {
private:
    float x, y;
    float speed;  // 초당 픽셀

public:
    Player(float startX, float startY, float spd)
        : x(startX), y(startY), speed(spd) {}

    // 델타 타임을 사용한 이동 (프레임 독립적)
    void move(float dx, float dy, float deltaTime) {
        x += dx * speed * deltaTime;
        y += dy * speed * deltaTime;
    }

    // 잘못된 방식 (프레임 의존적)
    void moveBad(float dx, float dy) {
        x += dx * speed;  // 프레임마다 speed만큼 이동
        y += dy * speed;  // FPS에 따라 속도가 달라짐!
    }

    float getX() const { return x; }
    float getY() const { return y; }

    void print() const {
        std::cout << "Position: (" << x << ", " << y << ")" << std::endl;
    }
};

// 부드러운 이동 (lerp)
float lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

// 감속 이동
float smoothDamp(float current, float target, float& velocity, float smoothTime, float deltaTime) {
    float omega = 2.0f / smoothTime;
    float x = omega * deltaTime;
    float exp = 1.0f / (1.0f + x + 0.48f * x * x + 0.235f * x * x * x);
    float change = current - target;
    float temp = (velocity + omega * change) * deltaTime;
    velocity = (velocity - omega * temp) * exp;
    return target + (change + temp) * exp;
}

int main() {
    std::cout << "=== Delta Time 개념 ===" << std::endl;

    std::cout << "\n60 FPS: deltaTime = 1/60 = 0.0167초" << std::endl;
    std::cout << "30 FPS: deltaTime = 1/30 = 0.0333초" << std::endl;
    std::cout << std::endl;

    std::cout << "속도 100 pixels/sec:" << std::endl;
    std::cout << "  60 FPS: 100 * 0.0167 = 1.67 pixels/frame" << std::endl;
    std::cout << "  30 FPS: 100 * 0.0333 = 3.33 pixels/frame" << std::endl;
    std::cout << "  -> 1초 후 동일하게 100 pixels 이동" << std::endl;

    std::cout << "\n=== 프레임 독립적 이동 ===" << std::endl;

    Timer timer;
    timer.start();

    Player player(0, 0, 100);  // 속도: 100 pixels/sec

    // 시뮬레이션: 다양한 FPS에서의 이동
    float simulatedDeltaTimes[] = {0.016f, 0.033f, 0.010f, 0.020f, 0.050f};
    float totalDistance = 0;

    std::cout << "\n오른쪽으로 이동 (dx=1):" << std::endl;
    for (float dt : simulatedDeltaTimes) {
        player.move(1, 0, dt);  // 오른쪽으로 이동
        totalDistance += 100 * dt;
        std::cout << "  dt=" << dt << "s -> ";
        player.print();
    }

    std::cout << "\n총 이동 거리: " << totalDistance << " pixels" << std::endl;

    std::cout << "\n=== 실제 타이머 테스트 ===" << std::endl;

    Timer realTimer;
    realTimer.start();

    Player testPlayer(0, 0, 200);

    for (int i = 0; i < 5; i++) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50 + i * 20));  // 가변 딜레이

        realTimer.update();
        float dt = realTimer.getDeltaTime();

        testPlayer.move(1, 0, dt);

        std::cout << "Frame " << i << ": dt=" << dt << "s, FPS=" << realTimer.getFPS();
        std::cout << " -> x=" << testPlayer.getX() << std::endl;
    }

    std::cout << "\n=== 부드러운 이동 (Lerp) ===" << std::endl;

    float currentX = 0;
    float targetX = 100;

    std::cout << "현재: " << currentX << ", 목표: " << targetX << std::endl;
    for (int i = 0; i < 10; i++) {
        currentX = lerp(currentX, targetX, 0.2f);  // 20%씩 접근
        std::cout << "Step " << i << ": " << currentX << std::endl;
    }

    std::cout << "\n=== Delta Time 사용 가이드 ===" << std::endl;
    std::cout << "- 이동: position += velocity * deltaTime" << std::endl;
    std::cout << "- 가속: velocity += acceleration * deltaTime" << std::endl;
    std::cout << "- 회전: rotation += angularVelocity * deltaTime" << std::endl;
    std::cout << "- 애니메이션: timer += deltaTime" << std::endl;
    std::cout << "- 물리: 고정 타임스텝 권장 (0.016s)" << std::endl;

    std::cout << "\n=== FPS 독립적 게임 만들기 ===" << std::endl;
    std::cout << "1. 매 프레임 deltaTime 계산" << std::endl;
    std::cout << "2. 모든 시간 기반 연산에 deltaTime 곱하기" << std::endl;
    std::cout << "3. 물리는 고정 타임스텝 사용" << std::endl;
    std::cout << "4. 렌더링은 보간으로 부드럽게" << std::endl;

    return 0;
}
