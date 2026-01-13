# Chapter 08. 객체지향을 돕는 기능들

> 컴포지션, 가상 함수, 추상 클래스로 유연한 설계

---

## 학습 목표
- 컴포지션과 어그리게이션 이해
- 가상 함수와 동적 바인딩
- 추상 클래스와 정적 멤버 사용

---

## 08-1. 컴포지션과 어그리게이션

### 컴포지션 (Composition)
부분이 전체에 종속 - 함께 생성/소멸

```cpp
class Weapon {
public:
    int damage;
    void attack() { /* ... */ }
};

class Player {
private:
    Weapon weapon;  // Player가 Weapon을 소유
public:
    void attack() {
        weapon.attack();
    }
};
```

### 어그리게이션 (Aggregation)
부분이 전체와 독립적으로 존재 가능

```cpp
class Team {
    std::vector<Player*> members;  // 포인터로 참조
public:
    void addMember(Player* p) {
        members.push_back(p);
    }
    // Player는 Team 없이도 존재 가능
};
```

### 상속 vs 컴포지션
```cpp
// 상속: "is-a" 관계
class Dog : public Animal { };  // Dog는 Animal이다

// 컴포지션: "has-a" 관계
class Car {
    Engine engine;  // Car는 Engine을 가진다
};
```

---

## 08-2. 가상 함수와 동적 바인딩

### 가상 함수 (virtual)
```cpp
class Entity {
public:
    virtual void update() {
        std::cout << "Entity update" << std::endl;
    }
    virtual ~Entity() = default;  // 가상 소멸자
};

class Player : public Entity {
public:
    void update() override {
        std::cout << "Player update" << std::endl;
    }
};

Entity* entity = new Player();
entity->update();  // "Player update" 출력 (동적 바인딩)
delete entity;
```

### 동적 바인딩 활용
```cpp
class State {
public:
    virtual void enter() = 0;
    virtual void update() = 0;
    virtual void exit() = 0;
    virtual ~State() = default;
};

class IdleState : public State {
public:
    void enter() override { /* ... */ }
    void update() override { /* ... */ }
    void exit() override { /* ... */ }
};

class RunState : public State { /* ... */ };

// 상태 머신
State* currentState = new IdleState();
currentState->update();  // 현재 상태의 update 호출
```

---

## 08-3. 추상 클래스와 정적 멤버

### 추상 클래스
순수 가상 함수를 가진 클래스 - 인스턴스 생성 불가

```cpp
class GameObject {
public:
    virtual void update() = 0;  // 순수 가상 함수
    virtual void render() = 0;
    virtual ~GameObject() = default;
};

class Player : public GameObject {
public:
    void update() override { /* 구현 필수 */ }
    void render() override { /* 구현 필수 */ }
};

// GameObject obj;  // 에러! 추상 클래스
Player player;      // OK
```

### 정적 멤버
클래스 자체에 속하는 멤버

```cpp
class Enemy {
public:
    static int totalCount;  // 모든 인스턴스 공유

    Enemy() { totalCount++; }
    ~Enemy() { totalCount--; }

    static int getCount() {
        return totalCount;
    }
};

int Enemy::totalCount = 0;  // 정의 필수

Enemy e1, e2, e3;
std::cout << Enemy::getCount() << std::endl;  // 3
```

### 싱글톤 패턴 예시
```cpp
class GameManager {
private:
    static GameManager* instance;
    GameManager() {}  // 생성자 private

public:
    static GameManager* getInstance() {
        if (!instance) {
            instance = new GameManager();
        }
        return instance;
    }

    void run() { /* ... */ }
};

GameManager* GameManager::instance = nullptr;

// 사용
GameManager::getInstance()->run();
```

---

## 실무 포인트
> 게임에서 GameObject 추상 클래스는 모든 게임 객체의 기반.
> 싱글톤은 GameManager, AudioManager 등에 사용.

---

## 예제 파일
- `examples/Composition.cpp` - 컴포지션
- `examples/VirtualFunction.cpp` - 가상 함수
- `examples/AbstractClass.cpp` - 추상 클래스
- `examples/StaticMember.cpp` - 정적 멤버

---

## 다음 단계
→ Chapter 09: 객체지향 설계 원칙 (SOLID)
