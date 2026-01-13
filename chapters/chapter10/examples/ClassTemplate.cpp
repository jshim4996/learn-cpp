/**
 * Chapter 10 - 클래스 템플릿
 *
 * 컴파일: g++ -std=c++17 -o ClassTemplate ClassTemplate.cpp
 * 실행: ./ClassTemplate
 */
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <memory>

// 기본 클래스 템플릿 - 2D 벡터
template<typename T>
class Vector2 {
public:
    T x, y;

    Vector2() : x(T()), y(T()) {}
    Vector2(T x, T y) : x(x), y(y) {}

    Vector2 operator+(const Vector2& other) const {
        return Vector2(x + other.x, y + other.y);
    }

    Vector2 operator-(const Vector2& other) const {
        return Vector2(x - other.x, y - other.y);
    }

    Vector2 operator*(T scalar) const {
        return Vector2(x * scalar, y * scalar);
    }

    T dot(const Vector2& other) const {
        return x * other.x + y * other.y;
    }

    T lengthSquared() const {
        return x * x + y * y;
    }

    void print() const {
        std::cout << "(" << x << ", " << y << ")";
    }
};

// 타입 별칭
using Vector2f = Vector2<float>;
using Vector2i = Vector2<int>;
using Vector2d = Vector2<double>;

// 게임용 오브젝트 풀 템플릿
template<typename T, size_t MaxSize = 100>
class ObjectPool {
    std::vector<T> pool;
    std::vector<bool> inUse;
    size_t activeCount;

public:
    ObjectPool() : activeCount(0) {
        pool.resize(MaxSize);
        inUse.resize(MaxSize, false);
    }

    T* acquire() {
        for (size_t i = 0; i < MaxSize; i++) {
            if (!inUse[i]) {
                inUse[i] = true;
                activeCount++;
                return &pool[i];
            }
        }
        return nullptr;  // 풀이 가득 참
    }

    void release(T* obj) {
        for (size_t i = 0; i < MaxSize; i++) {
            if (&pool[i] == obj && inUse[i]) {
                inUse[i] = false;
                activeCount--;
                return;
            }
        }
    }

    size_t getActiveCount() const { return activeCount; }
    size_t getCapacity() const { return MaxSize; }
};

// 간단한 스택 템플릿
template<typename T>
class Stack {
    std::vector<T> data;

public:
    void push(const T& item) {
        data.push_back(item);
    }

    T pop() {
        if (data.empty()) {
            throw std::runtime_error("Stack is empty!");
        }
        T item = data.back();
        data.pop_back();
        return item;
    }

    T& top() {
        if (data.empty()) {
            throw std::runtime_error("Stack is empty!");
        }
        return data.back();
    }

    bool empty() const { return data.empty(); }
    size_t size() const { return data.size(); }
};

// 게임 상태 머신용 템플릿
template<typename StateType>
class StateMachine {
    StateType currentState;
    StateType previousState;

public:
    StateMachine(StateType initial) : currentState(initial), previousState(initial) {}

    void changeState(StateType newState) {
        previousState = currentState;
        currentState = newState;
        std::cout << "State changed from " << static_cast<int>(previousState)
                  << " to " << static_cast<int>(currentState) << std::endl;
    }

    StateType getState() const { return currentState; }
    StateType getPreviousState() const { return previousState; }

    void revertState() {
        StateType temp = currentState;
        currentState = previousState;
        previousState = temp;
    }
};

// 열거형 상태
enum class PlayerState { Idle, Walking, Running, Jumping, Attacking, Dead };

// 컴포넌트 컨테이너 템플릿
template<typename T>
class ComponentContainer {
    std::vector<std::unique_ptr<T>> components;

public:
    template<typename U, typename... Args>
    U* add(Args&&... args) {
        static_assert(std::is_base_of<T, U>::value, "U must derive from T");
        auto component = std::make_unique<U>(std::forward<Args>(args)...);
        U* ptr = component.get();
        components.push_back(std::move(component));
        return ptr;
    }

    template<typename U>
    U* get() {
        for (auto& comp : components) {
            U* cast = dynamic_cast<U*>(comp.get());
            if (cast) return cast;
        }
        return nullptr;
    }

    void update(float dt) {
        for (auto& comp : components) {
            // 가정: T에 update 메서드가 있음
        }
    }

    size_t count() const { return components.size(); }
};

// 컴포넌트 기본 클래스
class Component {
public:
    virtual ~Component() = default;
    virtual void update(float dt) = 0;
    virtual std::string getName() const = 0;
};

class TransformComponent : public Component {
public:
    float x, y, rotation;

    TransformComponent(float x = 0, float y = 0) : x(x), y(y), rotation(0) {}

    void update(float dt) override {
        // 변환 업데이트
    }

    std::string getName() const override { return "Transform"; }
};

class HealthComponent : public Component {
public:
    int hp, maxHp;

    HealthComponent(int max = 100) : hp(max), maxHp(max) {}

    void update(float dt) override {
        // 체력 재생 등
    }

    std::string getName() const override { return "Health"; }

    void takeDamage(int damage) {
        hp -= damage;
        if (hp < 0) hp = 0;
    }
};

// 간단한 Bullet 구조체 (오브젝트 풀용)
struct Bullet {
    float x, y;
    float vx, vy;
    bool active;

    Bullet() : x(0), y(0), vx(0), vy(0), active(false) {}

    void fire(float startX, float startY, float velX, float velY) {
        x = startX;
        y = startY;
        vx = velX;
        vy = velY;
        active = true;
    }

    void update(float dt) {
        if (active) {
            x += vx * dt;
            y += vy * dt;
        }
    }
};

int main() {
    std::cout << "=== 클래스 템플릿 기본 ===" << std::endl;

    Vector2f pos(100.0f, 200.0f);
    Vector2f vel(5.0f, -3.0f);

    std::cout << "Position: ";
    pos.print();
    std::cout << std::endl;

    Vector2f newPos = pos + vel;
    std::cout << "After move: ";
    newPos.print();
    std::cout << std::endl;

    Vector2i tilePos(5, 3);
    std::cout << "Tile position: ";
    tilePos.print();
    std::cout << std::endl;

    std::cout << "\n=== 오브젝트 풀 ===" << std::endl;

    ObjectPool<Bullet, 10> bulletPool;

    std::cout << "Pool capacity: " << bulletPool.getCapacity() << std::endl;

    // 총알 발사
    Bullet* b1 = bulletPool.acquire();
    Bullet* b2 = bulletPool.acquire();
    Bullet* b3 = bulletPool.acquire();

    if (b1) b1->fire(0, 0, 100, 0);
    if (b2) b2->fire(0, 0, 100, 50);
    if (b3) b3->fire(0, 0, 100, -50);

    std::cout << "Active bullets: " << bulletPool.getActiveCount() << std::endl;

    // 총알 해제
    bulletPool.release(b2);
    std::cout << "After release: " << bulletPool.getActiveCount() << std::endl;

    std::cout << "\n=== 스택 템플릿 ===" << std::endl;

    Stack<int> undoStack;
    undoStack.push(100);
    undoStack.push(200);
    undoStack.push(300);

    std::cout << "Stack size: " << undoStack.size() << std::endl;
    std::cout << "Top: " << undoStack.top() << std::endl;
    std::cout << "Pop: " << undoStack.pop() << std::endl;
    std::cout << "Pop: " << undoStack.pop() << std::endl;

    std::cout << "\n=== 상태 머신 ===" << std::endl;

    StateMachine<PlayerState> playerFSM(PlayerState::Idle);

    playerFSM.changeState(PlayerState::Walking);
    playerFSM.changeState(PlayerState::Running);
    playerFSM.changeState(PlayerState::Jumping);

    std::cout << "Current state: " << static_cast<int>(playerFSM.getState()) << std::endl;

    playerFSM.revertState();
    std::cout << "After revert: " << static_cast<int>(playerFSM.getState()) << std::endl;

    std::cout << "\n=== 컴포넌트 컨테이너 ===" << std::endl;

    ComponentContainer<Component> entity;

    auto* transform = entity.add<TransformComponent>(100.0f, 200.0f);
    auto* health = entity.add<HealthComponent>(100);

    std::cout << "Components added: " << entity.count() << std::endl;

    auto* foundTransform = entity.get<TransformComponent>();
    if (foundTransform) {
        std::cout << "Found Transform at (" << foundTransform->x << ", "
                  << foundTransform->y << ")" << std::endl;
    }

    auto* foundHealth = entity.get<HealthComponent>();
    if (foundHealth) {
        foundHealth->takeDamage(30);
        std::cout << "Health after damage: " << foundHealth->hp << "/" << foundHealth->maxHp << std::endl;
    }

    std::cout << "\n=== 클래스 템플릿 장점 ===" << std::endl;
    std::cout << "- 타입 안전성 보장" << std::endl;
    std::cout << "- 코드 재사용" << std::endl;
    std::cout << "- 컴파일 타임 다형성" << std::endl;
    std::cout << "- 제네릭 컨테이너/알고리즘 구현" << std::endl;

    return 0;
}
