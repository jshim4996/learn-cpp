/**
 * Chapter 08 - 가상 함수와 동적 바인딩
 *
 * 컴파일: g++ -o VirtualFunction VirtualFunction.cpp
 * 실행: ./VirtualFunction
 */
#include <iostream>
#include <vector>
#include <memory>

class Entity {
public:
    // 가상 함수: 자식에서 오버라이드 가능
    virtual void update() {
        std::cout << "Entity::update()" << std::endl;
    }

    // 비가상 함수: 오버라이드해도 정적 바인딩
    void render() {
        std::cout << "Entity::render()" << std::endl;
    }

    // 가상 소멸자: 부모 포인터로 delete 시 필수!
    virtual ~Entity() {
        std::cout << "~Entity()" << std::endl;
    }
};

class Player : public Entity {
public:
    void update() override {
        std::cout << "Player::update() - 입력 처리" << std::endl;
    }

    void render() {  // 비가상이라 숨김
        std::cout << "Player::render() - 스프라이트 그리기" << std::endl;
    }

    ~Player() override {
        std::cout << "~Player()" << std::endl;
    }
};

class Enemy : public Entity {
public:
    void update() override {
        std::cout << "Enemy::update() - AI 처리" << std::endl;
    }

    ~Enemy() override {
        std::cout << "~Enemy()" << std::endl;
    }
};

int main() {
    std::cout << "=== 가상 함수 vs 비가상 함수 ===" << std::endl;

    Player player;
    Entity* entityPtr = &player;

    std::cout << "\n직접 호출:" << std::endl;
    player.update();   // Player::update()
    player.render();   // Player::render()

    std::cout << "\n부모 포인터로 호출:" << std::endl;
    entityPtr->update();   // Player::update() (가상 - 동적 바인딩)
    entityPtr->render();   // Entity::render() (비가상 - 정적 바인딩)

    std::cout << "\n=== 다형성 활용 ===" << std::endl;

    std::vector<std::unique_ptr<Entity>> entities;
    entities.push_back(std::make_unique<Player>());
    entities.push_back(std::make_unique<Enemy>());
    entities.push_back(std::make_unique<Enemy>());

    for (auto& entity : entities) {
        entity->update();  // 각 타입의 update() 호출
    }

    std::cout << "\n=== 가상 소멸자 중요성 ===" << std::endl;
    std::cout << "entities 벡터 소멸 시:" << std::endl;

    // 벡터 클리어 - 소멸자 호출 확인
    entities.clear();

    std::cout << "\n가상 소멸자가 없으면 Player, Enemy 소멸자가 호출되지 않음!" << std::endl;

    return 0;
}
