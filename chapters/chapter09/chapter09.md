# Chapter 09. 객체지향 설계 원칙 (SOLID)

> SOLID 원칙으로 유지보수하기 좋은 코드 작성

---

## 학습 목표
- SOLID 5가지 원칙 이해
- 각 원칙의 적용 방법
- 게임 개발에서의 활용

---

## 09-1. 단일 책임 원칙 (SRP)

> Single Responsibility Principle
> 클래스는 하나의 책임만 가져야 한다

### 위반 예시
```cpp
// 나쁜 예: 여러 책임
class Player {
    void move();
    void render();
    void saveToFile();
    void loadFromFile();
    void playSound();
};
```

### 개선
```cpp
// 좋은 예: 책임 분리
class Player {
    void move();
    void update();
};

class PlayerRenderer {
    void render(const Player& player);
};

class PlayerSaveManager {
    void save(const Player& player);
    void load(Player& player);
};
```

---

## 09-2. 개방폐쇄 원칙 (OCP)

> Open/Closed Principle
> 확장에는 열려있고, 수정에는 닫혀있어야 한다

### 위반 예시
```cpp
// 나쁜 예: 새 무기 추가 시 수정 필요
void attack(const std::string& weaponType) {
    if (weaponType == "sword") { /* ... */ }
    else if (weaponType == "bow") { /* ... */ }
    // 새 무기마다 else if 추가해야 함
}
```

### 개선
```cpp
// 좋은 예: 확장 가능
class Weapon {
public:
    virtual void attack() = 0;
};

class Sword : public Weapon {
    void attack() override { /* ... */ }
};

class Bow : public Weapon {
    void attack() override { /* ... */ }
};

// 새 무기는 클래스만 추가하면 됨
class Staff : public Weapon {
    void attack() override { /* ... */ }
};
```

---

## 09-3. 리스코프 치환 원칙 (LSP)

> Liskov Substitution Principle
> 자식 클래스는 부모 클래스를 대체할 수 있어야 한다

### 위반 예시
```cpp
class Bird {
public:
    virtual void fly() { /* 날기 */ }
};

class Penguin : public Bird {
    void fly() override {
        throw std::exception();  // 펭귄은 못 날아!
    }
};
```

### 개선
```cpp
class Bird {
public:
    virtual void move() = 0;
};

class FlyingBird : public Bird {
public:
    void move() override { fly(); }
    virtual void fly() { /* 날기 */ }
};

class Penguin : public Bird {
    void move() override { walk(); }
    void walk() { /* 걷기 */ }
};
```

---

## 09-4. 인터페이스 분리 원칙 (ISP)

> Interface Segregation Principle
> 클라이언트는 사용하지 않는 인터페이스에 의존하면 안 된다

### 위반 예시
```cpp
class IGameObject {
public:
    virtual void update() = 0;
    virtual void render() = 0;
    virtual void playSound() = 0;  // 모든 객체가 소리 내나?
    virtual void saveGame() = 0;   // 모든 객체가 저장 가능?
};
```

### 개선
```cpp
class IUpdatable {
public:
    virtual void update() = 0;
};

class IRenderable {
public:
    virtual void render() = 0;
};

class IAudible {
public:
    virtual void playSound() = 0;
};

// 필요한 인터페이스만 구현
class Player : public IUpdatable, public IRenderable, public IAudible {
    // ...
};

class Background : public IRenderable {
    // update나 playSound 불필요
};
```

---

## 09-5. 의존성 역전 원칙 (DIP)

> Dependency Inversion Principle
> 고수준 모듈이 저수준 모듈에 의존하면 안 된다

### 위반 예시
```cpp
class MySQLDatabase {
public:
    void save(const std::string& data) { /* ... */ }
};

class GameSaver {
    MySQLDatabase db;  // 구체 클래스에 의존
public:
    void save() {
        db.save("game data");
    }
};
```

### 개선
```cpp
// 추상화에 의존
class IDatabase {
public:
    virtual void save(const std::string& data) = 0;
};

class MySQLDatabase : public IDatabase {
    void save(const std::string& data) override { /* ... */ }
};

class FileDatabase : public IDatabase {
    void save(const std::string& data) override { /* ... */ }
};

class GameSaver {
    IDatabase* db;  // 인터페이스에 의존
public:
    GameSaver(IDatabase* database) : db(database) {}
    void save() {
        db->save("game data");
    }
};
```

---

## 실무 포인트
> 게임에서 SOLID는 확장 가능한 시스템 설계에 필수.
> 완벽하게 적용하기보다 상황에 맞게 적절히 활용.

---

## 예제 파일
- `examples/SRP.cpp` - 단일 책임 원칙
- `examples/OCP.cpp` - 개방폐쇄 원칙
- `examples/LSP.cpp` - 리스코프 치환 원칙
- `examples/ISP.cpp` - 인터페이스 분리 원칙
- `examples/DIP.cpp` - 의존성 역전 원칙

---

## 다음 단계
→ Chapter 10: 템플릿
