/**
 * Chapter 08 - 추상 클래스
 *
 * 컴파일: g++ -o AbstractClass AbstractClass.cpp
 * 실행: ./AbstractClass
 */
#include <iostream>
#include <vector>
#include <memory>

// 추상 클래스 (순수 가상 함수 포함)
class GameObject {
protected:
    float x, y;
    bool active;

public:
    GameObject(float x = 0, float y = 0) : x(x), y(y), active(true) {}
    virtual ~GameObject() = default;

    // 순수 가상 함수 - 자식에서 반드시 구현해야 함
    virtual void update(float dt) = 0;
    virtual void render() = 0;

    // 일반 가상 함수 - 기본 구현 제공
    virtual void onCollision(GameObject* other) {
        std::cout << "충돌!" << std::endl;
    }

    // 비가상 함수
    void setPosition(float newX, float newY) {
        x = newX;
        y = newY;
    }

    bool isActive() const { return active; }
    void destroy() { active = false; }
};

// GameObject obj;  // 에러! 추상 클래스는 인스턴스화 불가

// 구체 클래스
class Player : public GameObject {
    int hp;

public:
    Player(float x, float y) : GameObject(x, y), hp(100) {}

    void update(float dt) override {
        // 입력 처리, 이동 등
        std::cout << "Player update at (" << x << ", " << y << ")" << std::endl;
    }

    void render() override {
        std::cout << "Player render - HP: " << hp << std::endl;
    }

    void onCollision(GameObject* other) override {
        std::cout << "Player가 무언가와 충돌!" << std::endl;
    }
};

class Bullet : public GameObject {
    float speed;
    float dirX, dirY;

public:
    Bullet(float x, float y, float dx, float dy)
        : GameObject(x, y), speed(500), dirX(dx), dirY(dy) {}

    void update(float dt) override {
        x += dirX * speed * dt;
        y += dirY * speed * dt;

        // 화면 밖으로 나가면 비활성화
        if (x < 0 || x > 800 || y < 0 || y > 600) {
            destroy();
        }
    }

    void render() override {
        if (active) {
            std::cout << "Bullet at (" << x << ", " << y << ")" << std::endl;
        }
    }
};

class Enemy : public GameObject {
    int hp;

public:
    Enemy(float x, float y) : GameObject(x, y), hp(30) {}

    void update(float dt) override {
        // AI 로직
        x -= 50 * dt;  // 왼쪽으로 이동
    }

    void render() override {
        std::cout << "Enemy at (" << x << ", " << y << ") HP: " << hp << std::endl;
    }
};

int main() {
    std::cout << "=== 추상 클래스 예제 ===" << std::endl;

    // 부모 포인터로 다양한 자식 관리
    std::vector<std::unique_ptr<GameObject>> gameObjects;

    gameObjects.push_back(std::make_unique<Player>(100, 100));
    gameObjects.push_back(std::make_unique<Enemy>(400, 100));
    gameObjects.push_back(std::make_unique<Enemy>(500, 200));
    gameObjects.push_back(std::make_unique<Bullet>(100, 100, 1, 0));

    std::cout << "\n--- 게임 루프 시뮬레이션 ---" << std::endl;

    float dt = 0.016f;  // 약 60fps

    for (int frame = 0; frame < 3; frame++) {
        std::cout << "\n[Frame " << frame << "]" << std::endl;

        for (auto& obj : gameObjects) {
            if (obj->isActive()) {
                obj->update(dt);
                obj->render();
            }
        }
    }

    std::cout << "\n=== 추상 클래스의 장점 ===" << std::endl;
    std::cout << "- 인터페이스 강제 (update, render 필수 구현)" << std::endl;
    std::cout << "- 다형성으로 일괄 관리 가능" << std::endl;
    std::cout << "- 공통 기능은 부모에서 구현" << std::endl;

    return 0;
}
