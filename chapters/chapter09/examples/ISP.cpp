/**
 * Chapter 09 - ISP (Interface Segregation Principle)
 * 인터페이스 분리 원칙: 클라이언트는 사용하지 않는 메서드에 의존하면 안 된다
 *
 * 컴파일: g++ -o ISP ISP.cpp
 * 실행: ./ISP
 */
#include <iostream>
#include <string>
#include <memory>

// ❌ 나쁜 예: 뚱뚱한 인터페이스
class BadGameEntity {
public:
    virtual ~BadGameEntity() = default;

    // 모든 엔티티가 이 모든 것을 구현해야 함!
    virtual void update() = 0;
    virtual void render() = 0;
    virtual void move(float dx, float dy) = 0;
    virtual void attack() = 0;
    virtual void takeDamage(int damage) = 0;
    virtual void playSound(const std::string& sound) = 0;
    virtual void saveToFile() = 0;
    virtual void loadFromFile() = 0;
    virtual void handleInput() = 0;
    virtual void applyPhysics() = 0;
};

// 배경 오브젝트가 이 모든 것을 구현해야 함?
class BadBackground : public BadGameEntity {
public:
    void update() override { /* OK */ }
    void render() override { /* OK */ }

    // 사용 안 하는 메서드들...
    void move(float, float) override { /* 배경은 안 움직임 */ }
    void attack() override { /* 배경은 공격 안 함 */ }
    void takeDamage(int) override { /* 배경은 데미지 안 받음 */ }
    void playSound(const std::string&) override { /* 불필요 */ }
    void saveToFile() override { /* 불필요 */ }
    void loadFromFile() override { /* 불필요 */ }
    void handleInput() override { /* 배경은 입력 안 받음 */ }
    void applyPhysics() override { /* 배경은 물리 없음 */ }
};

// ✅ 좋은 예: 분리된 인터페이스들

// 기본 업데이트/렌더링
class IUpdatable {
public:
    virtual ~IUpdatable() = default;
    virtual void update(float dt) = 0;
};

class IRenderable {
public:
    virtual ~IRenderable() = default;
    virtual void render() = 0;
};

// 이동 가능한 것
class IMovable {
public:
    virtual ~IMovable() = default;
    virtual void move(float dx, float dy) = 0;
};

// 전투 가능한 것
class ICombatable {
public:
    virtual ~ICombatable() = default;
    virtual void attack() = 0;
    virtual void takeDamage(int damage) = 0;
};

// 입력 받는 것
class IControllable {
public:
    virtual ~IControllable() = default;
    virtual void handleInput() = 0;
};

// 물리 적용 받는 것
class IPhysicsBody {
public:
    virtual ~IPhysicsBody() = default;
    virtual void applyPhysics() = 0;
};

// 저장 가능한 것
class ISaveable {
public:
    virtual ~ISaveable() = default;
    virtual void save() = 0;
    virtual void load() = 0;
};

// 이제 각 클래스는 필요한 인터페이스만 구현!

// 플레이어: 거의 모든 인터페이스 필요
class Player : public IUpdatable, public IRenderable, public IMovable,
               public ICombatable, public IControllable, public ISaveable {
    std::string name;
    float x, y;
    int hp;

public:
    Player(const std::string& n) : name(n), x(0), y(0), hp(100) {}

    void update(float dt) override {
        std::cout << "Player update" << std::endl;
    }

    void render() override {
        std::cout << "Player render at (" << x << ", " << y << ")" << std::endl;
    }

    void move(float dx, float dy) override {
        x += dx; y += dy;
        std::cout << "Player moved to (" << x << ", " << y << ")" << std::endl;
    }

    void attack() override {
        std::cout << "Player attacks!" << std::endl;
    }

    void takeDamage(int damage) override {
        hp -= damage;
        std::cout << "Player took " << damage << " damage. HP: " << hp << std::endl;
    }

    void handleInput() override {
        std::cout << "Player handling input" << std::endl;
    }

    void save() override {
        std::cout << "Player saved" << std::endl;
    }

    void load() override {
        std::cout << "Player loaded" << std::endl;
    }
};

// 배경: 렌더링만 필요
class Background : public IRenderable {
    std::string texture;

public:
    Background(const std::string& tex) : texture(tex) {}

    void render() override {
        std::cout << "Background render: " << texture << std::endl;
    }
};

// 움직이는 플랫폼: 업데이트, 렌더링, 이동
class MovingPlatform : public IUpdatable, public IRenderable, public IMovable {
    float x, y;
    float speed;

public:
    MovingPlatform(float startX, float startY) : x(startX), y(startY), speed(2.0f) {}

    void update(float dt) override {
        x += speed * dt;
        std::cout << "Platform update" << std::endl;
    }

    void render() override {
        std::cout << "Platform render at (" << x << ", " << y << ")" << std::endl;
    }

    void move(float dx, float dy) override {
        x += dx; y += dy;
    }
};

// 적 AI: 전투, 이동, 물리 (입력 불필요)
class Enemy : public IUpdatable, public IRenderable, public IMovable,
              public ICombatable, public IPhysicsBody {
    float x, y;
    int hp;

public:
    Enemy(float startX, float startY) : x(startX), y(startY), hp(50) {}

    void update(float dt) override {
        std::cout << "Enemy AI update" << std::endl;
    }

    void render() override {
        std::cout << "Enemy render" << std::endl;
    }

    void move(float dx, float dy) override {
        x += dx; y += dy;
    }

    void attack() override {
        std::cout << "Enemy attacks!" << std::endl;
    }

    void takeDamage(int damage) override {
        hp -= damage;
        std::cout << "Enemy took " << damage << " damage. HP: " << hp << std::endl;
    }

    void applyPhysics() override {
        std::cout << "Enemy physics applied" << std::endl;
    }
};

int main() {
    std::cout << "=== ISP (인터페이스 분리 원칙) ===" << std::endl;

    Player player("Hero");
    Background bg("forest.png");
    MovingPlatform platform(100, 200);
    Enemy enemy(300, 100);

    std::cout << "\n--- Player (모든 기능) ---" << std::endl;
    player.handleInput();
    player.update(0.016f);
    player.move(10, 0);
    player.attack();
    player.render();
    player.save();

    std::cout << "\n--- Background (렌더링만) ---" << std::endl;
    bg.render();

    std::cout << "\n--- MovingPlatform (이동, 렌더링) ---" << std::endl;
    platform.update(0.016f);
    platform.move(5, 0);
    platform.render();

    std::cout << "\n--- Enemy (전투, AI) ---" << std::endl;
    enemy.update(0.016f);
    enemy.attack();
    enemy.applyPhysics();
    enemy.render();

    std::cout << "\n=== ISP의 장점 ===" << std::endl;
    std::cout << "- 불필요한 의존성 제거" << std::endl;
    std::cout << "- 클래스가 가벼워짐" << std::endl;
    std::cout << "- 변경의 영향 범위 축소" << std::endl;
    std::cout << "- 테스트 용이" << std::endl;

    return 0;
}
