/**
 * Chapter 28 - ECS 기초
 *
 * Entity-Component-System 아키텍처 기초
 *
 * 컴파일: g++ -std=c++17 ECSBasic.cpp -o ECSBasic
 */
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <typeindex>
#include <algorithm>

// Entity ID
using EntityID = uint32_t;

// 컴포넌트 기본 클래스
class Component {
public:
    virtual ~Component() = default;
    virtual std::string getName() const = 0;
};

// Position 컴포넌트
class PositionComponent : public Component {
public:
    float x = 0, y = 0;

    PositionComponent(float x = 0, float y = 0) : x(x), y(y) {}
    std::string getName() const override { return "Position"; }
};

// Velocity 컴포넌트
class VelocityComponent : public Component {
public:
    float vx = 0, vy = 0;

    VelocityComponent(float vx = 0, float vy = 0) : vx(vx), vy(vy) {}
    std::string getName() const override { return "Velocity"; }
};

// Sprite 컴포넌트
class SpriteComponent : public Component {
public:
    std::string textureName;
    int width = 32, height = 32;

    SpriteComponent(const std::string& tex, int w = 32, int h = 32)
        : textureName(tex), width(w), height(h) {}
    std::string getName() const override { return "Sprite"; }
};

// Health 컴포넌트
class HealthComponent : public Component {
public:
    int current = 100;
    int max = 100;

    HealthComponent(int hp = 100) : current(hp), max(hp) {}
    std::string getName() const override { return "Health"; }
};

// Collider 컴포넌트
class ColliderComponent : public Component {
public:
    float width = 32, height = 32;
    float offsetX = 0, offsetY = 0;
    bool trigger = false;

    ColliderComponent(float w = 32, float h = 32) : width(w), height(h) {}
    std::string getName() const override { return "Collider"; }
};

// 태그 컴포넌트
class TagComponent : public Component {
public:
    std::string tag;

    TagComponent(const std::string& t) : tag(t) {}
    std::string getName() const override { return "Tag"; }
};

// 엔티티 클래스
class Entity {
private:
    EntityID id;
    std::unordered_map<std::type_index, std::shared_ptr<Component>> components;
    bool active = true;

public:
    Entity(EntityID entityId) : id(entityId) {}

    EntityID getID() const { return id; }
    bool isActive() const { return active; }
    void setActive(bool a) { active = a; }

    // 컴포넌트 추가
    template<typename T, typename... Args>
    T* addComponent(Args&&... args) {
        auto component = std::make_shared<T>(std::forward<Args>(args)...);
        components[std::type_index(typeid(T))] = component;
        return component.get();
    }

    // 컴포넌트 가져오기
    template<typename T>
    T* getComponent() {
        auto it = components.find(std::type_index(typeid(T)));
        if (it != components.end()) {
            return static_cast<T*>(it->second.get());
        }
        return nullptr;
    }

    // 컴포넌트 확인
    template<typename T>
    bool hasComponent() const {
        return components.find(std::type_index(typeid(T))) != components.end();
    }

    // 컴포넌트 제거
    template<typename T>
    void removeComponent() {
        components.erase(std::type_index(typeid(T)));
    }

    // 디버그 출력
    void printComponents() const {
        std::cout << "Entity " << id << " components: ";
        for (const auto& [type, comp] : components) {
            std::cout << comp->getName() << " ";
        }
        std::cout << std::endl;
    }
};

// 시스템 기본 클래스
class System {
public:
    virtual ~System() = default;
    virtual void update(std::vector<std::shared_ptr<Entity>>& entities, float deltaTime) = 0;
    virtual std::string getName() const = 0;
};

// Movement 시스템
class MovementSystem : public System {
public:
    void update(std::vector<std::shared_ptr<Entity>>& entities, float deltaTime) override {
        for (auto& entity : entities) {
            if (!entity->isActive()) continue;

            auto* pos = entity->getComponent<PositionComponent>();
            auto* vel = entity->getComponent<VelocityComponent>();

            if (pos && vel) {
                pos->x += vel->vx * deltaTime;
                pos->y += vel->vy * deltaTime;
            }
        }
    }

    std::string getName() const override { return "Movement"; }
};

// Render 시스템
class RenderSystem : public System {
public:
    void update(std::vector<std::shared_ptr<Entity>>& entities, float deltaTime) override {
        std::cout << "--- Render ---" << std::endl;
        for (auto& entity : entities) {
            if (!entity->isActive()) continue;

            auto* pos = entity->getComponent<PositionComponent>();
            auto* sprite = entity->getComponent<SpriteComponent>();

            if (pos && sprite) {
                std::cout << "  Draw " << sprite->textureName
                          << " at (" << pos->x << ", " << pos->y << ")"
                          << " size " << sprite->width << "x" << sprite->height << std::endl;
            }
        }
    }

    std::string getName() const override { return "Render"; }
};

// Collision 시스템
class CollisionSystem : public System {
public:
    void update(std::vector<std::shared_ptr<Entity>>& entities, float deltaTime) override {
        // 간단한 O(n^2) 충돌 체크
        for (size_t i = 0; i < entities.size(); i++) {
            if (!entities[i]->isActive()) continue;

            auto* posA = entities[i]->getComponent<PositionComponent>();
            auto* colA = entities[i]->getComponent<ColliderComponent>();
            if (!posA || !colA) continue;

            for (size_t j = i + 1; j < entities.size(); j++) {
                if (!entities[j]->isActive()) continue;

                auto* posB = entities[j]->getComponent<PositionComponent>();
                auto* colB = entities[j]->getComponent<ColliderComponent>();
                if (!posB || !colB) continue;

                // AABB 충돌 체크
                if (checkAABB(posA->x, posA->y, colA->width, colA->height,
                              posB->x, posB->y, colB->width, colB->height)) {
                    onCollision(entities[i].get(), entities[j].get());
                }
            }
        }
    }

    std::string getName() const override { return "Collision"; }

private:
    bool checkAABB(float x1, float y1, float w1, float h1,
                   float x2, float y2, float w2, float h2) {
        return !(x1 + w1 < x2 || x2 + w2 < x1 ||
                 y1 + h1 < y2 || y2 + h2 < y1);
    }

    void onCollision(Entity* a, Entity* b) {
        auto* tagA = a->getComponent<TagComponent>();
        auto* tagB = b->getComponent<TagComponent>();

        std::string nameA = tagA ? tagA->tag : std::to_string(a->getID());
        std::string nameB = tagB ? tagB->tag : std::to_string(b->getID());

        std::cout << "  Collision: " << nameA << " <-> " << nameB << std::endl;
    }
};

// 월드 (엔티티와 시스템 관리)
class World {
private:
    std::vector<std::shared_ptr<Entity>> entities;
    std::vector<std::shared_ptr<System>> systems;
    EntityID nextID = 1;

public:
    // 엔티티 생성
    Entity* createEntity() {
        auto entity = std::make_shared<Entity>(nextID++);
        entities.push_back(entity);
        return entity.get();
    }

    // 엔티티 삭제
    void destroyEntity(EntityID id) {
        entities.erase(
            std::remove_if(entities.begin(), entities.end(),
                [id](const auto& e) { return e->getID() == id; }),
            entities.end()
        );
    }

    // 시스템 추가
    template<typename T, typename... Args>
    void addSystem(Args&&... args) {
        systems.push_back(std::make_shared<T>(std::forward<Args>(args)...));
        std::cout << "Added system: " << systems.back()->getName() << std::endl;
    }

    // 업데이트
    void update(float deltaTime) {
        for (auto& system : systems) {
            system->update(entities, deltaTime);
        }

        // 비활성 엔티티 정리
        entities.erase(
            std::remove_if(entities.begin(), entities.end(),
                [](const auto& e) { return !e->isActive(); }),
            entities.end()
        );
    }

    // 태그로 엔티티 찾기
    Entity* findByTag(const std::string& tag) {
        for (auto& entity : entities) {
            auto* tagComp = entity->getComponent<TagComponent>();
            if (tagComp && tagComp->tag == tag) {
                return entity.get();
            }
        }
        return nullptr;
    }

    size_t getEntityCount() const { return entities.size(); }
};

int main() {
    std::cout << "=== ECS 기초 ===" << std::endl;

    World world;

    // 시스템 등록
    std::cout << "\n--- 시스템 등록 ---" << std::endl;
    world.addSystem<MovementSystem>();
    world.addSystem<CollisionSystem>();
    world.addSystem<RenderSystem>();

    // 플레이어 엔티티 생성
    std::cout << "\n--- 엔티티 생성 ---" << std::endl;

    Entity* player = world.createEntity();
    player->addComponent<TagComponent>("Player");
    player->addComponent<PositionComponent>(100, 100);
    player->addComponent<VelocityComponent>(50, 0);
    player->addComponent<SpriteComponent>("player.png", 32, 48);
    player->addComponent<ColliderComponent>(32, 48);
    player->addComponent<HealthComponent>(100);
    player->printComponents();

    // 적 엔티티 생성
    Entity* enemy = world.createEntity();
    enemy->addComponent<TagComponent>("Enemy");
    enemy->addComponent<PositionComponent>(150, 100);
    enemy->addComponent<VelocityComponent>(-30, 0);
    enemy->addComponent<SpriteComponent>("enemy.png");
    enemy->addComponent<ColliderComponent>();
    enemy->addComponent<HealthComponent>(50);
    enemy->printComponents();

    // 아이템 엔티티 생성
    Entity* coin = world.createEntity();
    coin->addComponent<TagComponent>("Coin");
    coin->addComponent<PositionComponent>(200, 100);
    coin->addComponent<SpriteComponent>("coin.png", 16, 16);
    auto* coinCollider = coin->addComponent<ColliderComponent>(16, 16);
    coinCollider->trigger = true;
    coin->printComponents();

    std::cout << "\nTotal entities: " << world.getEntityCount() << std::endl;

    // 게임 루프 시뮬레이션
    std::cout << "\n--- 게임 루프 ---" << std::endl;

    float dt = 0.1f;
    for (int frame = 0; frame < 5; frame++) {
        std::cout << "\nFrame " << frame << ":" << std::endl;
        world.update(dt);
    }

    // 컴포넌트 접근
    std::cout << "\n--- 컴포넌트 접근 ---" << std::endl;

    auto* playerPos = player->getComponent<PositionComponent>();
    if (playerPos) {
        std::cout << "Player position: (" << playerPos->x << ", " << playerPos->y << ")" << std::endl;
    }

    auto* playerHealth = player->getComponent<HealthComponent>();
    if (playerHealth) {
        playerHealth->current -= 20;
        std::cout << "Player health: " << playerHealth->current << "/" << playerHealth->max << std::endl;
    }

    // 태그로 찾기
    Entity* foundEnemy = world.findByTag("Enemy");
    if (foundEnemy) {
        std::cout << "Found enemy with ID: " << foundEnemy->getID() << std::endl;
    }

    std::cout << "\n=== ECS 장점 ===" << std::endl;
    std::cout << "- 조합 기반 설계 (상속 대신)" << std::endl;
    std::cout << "- 데이터 지역성 (캐시 친화적)" << std::endl;
    std::cout << "- 시스템별 로직 분리" << std::endl;
    std::cout << "- 유연한 게임 오브젝트" << std::endl;

    std::cout << "\n=== ECS 패턴 ===" << std::endl;
    std::cout << "Entity: ID만 가진 컨테이너" << std::endl;
    std::cout << "Component: 순수 데이터" << std::endl;
    std::cout << "System: 로직 (컴포넌트 조합 처리)" << std::endl;

    return 0;
}
