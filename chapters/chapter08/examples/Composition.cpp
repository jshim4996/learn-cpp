/**
 * Chapter 08 - 컴포지션
 *
 * 컴파일: g++ -o Composition Composition.cpp
 * 실행: ./Composition
 */
#include <iostream>
#include <string>
#include <vector>
#include <memory>

// 컴포넌트들
class Transform {
public:
    float x, y;
    float rotation;
    float scaleX, scaleY;

    Transform() : x(0), y(0), rotation(0), scaleX(1), scaleY(1) {}

    void move(float dx, float dy) {
        x += dx;
        y += dy;
    }

    void print() const {
        std::cout << "  Transform: (" << x << ", " << y << ") rot:" << rotation << std::endl;
    }
};

class Sprite {
public:
    std::string texturePath;
    int width, height;

    Sprite(const std::string& path, int w, int h)
        : texturePath(path), width(w), height(h) {}

    void render() const {
        std::cout << "  Sprite: " << texturePath << " (" << width << "x" << height << ")" << std::endl;
    }
};

class Collider {
public:
    float width, height;
    bool isTrigger;

    Collider(float w, float h, bool trigger = false)
        : width(w), height(h), isTrigger(trigger) {}

    void checkCollision() const {
        std::cout << "  Collider: " << width << "x" << height;
        std::cout << (isTrigger ? " (트리거)" : " (물리)") << std::endl;
    }
};

class Health {
public:
    int hp;
    int maxHp;

    Health(int max) : hp(max), maxHp(max) {}

    void takeDamage(int damage) {
        hp -= damage;
        if (hp < 0) hp = 0;
    }

    void print() const {
        std::cout << "  Health: " << hp << "/" << maxHp << std::endl;
    }
};

// 컴포지션 사용: GameObject가 컴포넌트를 "가짐" (has-a)
class GameObject {
public:
    std::string name;
    Transform transform;
    std::unique_ptr<Sprite> sprite;
    std::unique_ptr<Collider> collider;
    std::unique_ptr<Health> health;

    GameObject(const std::string& n) : name(n) {}

    void addSprite(const std::string& path, int w, int h) {
        sprite = std::make_unique<Sprite>(path, w, h);
    }

    void addCollider(float w, float h, bool trigger = false) {
        collider = std::make_unique<Collider>(w, h, trigger);
    }

    void addHealth(int maxHp) {
        health = std::make_unique<Health>(maxHp);
    }

    void update() {
        std::cout << "[" << name << "] 업데이트" << std::endl;
        transform.print();
        if (sprite) sprite->render();
        if (collider) collider->checkCollision();
        if (health) health->print();
    }
};

int main() {
    std::cout << "=== 컴포지션 패턴 ===" << std::endl;

    // 플레이어: Transform + Sprite + Collider + Health
    GameObject player("Player");
    player.addSprite("player.png", 32, 48);
    player.addCollider(28, 44);
    player.addHealth(100);
    player.transform.x = 100;
    player.transform.y = 200;

    std::cout << "\n--- 플레이어 ---" << std::endl;
    player.update();

    // 적: Transform + Sprite + Collider + Health
    GameObject enemy("Enemy");
    enemy.addSprite("goblin.png", 24, 24);
    enemy.addCollider(20, 20);
    enemy.addHealth(50);
    enemy.transform.x = 300;
    enemy.transform.y = 200;

    std::cout << "\n--- 적 ---" << std::endl;
    enemy.update();

    // 아이템: Transform + Sprite + Collider (트리거) - Health 없음
    GameObject coin("Coin");
    coin.addSprite("coin.png", 16, 16);
    coin.addCollider(16, 16, true);  // 트리거 콜라이더
    coin.transform.x = 200;
    coin.transform.y = 150;

    std::cout << "\n--- 아이템 ---" << std::endl;
    coin.update();

    // 배경: Transform + Sprite만 - Collider, Health 없음
    GameObject background("Background");
    background.addSprite("bg.png", 800, 600);

    std::cout << "\n--- 배경 ---" << std::endl;
    background.update();

    std::cout << "\n=== 컴포지션의 장점 ===" << std::endl;
    std::cout << "- 필요한 기능만 조합 가능" << std::endl;
    std::cout << "- 상속보다 유연함" << std::endl;
    std::cout << "- 런타임에 컴포넌트 추가/제거 가능" << std::endl;

    return 0;
}
