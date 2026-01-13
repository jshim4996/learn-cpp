# Chapter 07. 객체지향 프로그래밍 특징

> OOP의 핵심: 캡슐화, 상속, 다형성

---

## 학습 목표
- 추상화와 캡슐화 이해
- 상속과 다형성 구현
- 생성자/소멸자 작성
- 연산자 오버로딩

---

## 07-1. 추상화와 캡슐화

### 캡슐화
```cpp
class Player {
private:  // 외부 접근 불가
    int hp;
    int maxHp;

public:   // 외부 접근 가능
    void takeDamage(int damage) {
        hp -= damage;
        if (hp < 0) hp = 0;
    }

    void heal(int amount) {
        hp += amount;
        if (hp > maxHp) hp = maxHp;
    }

    int getHp() const { return hp; }
};
```

---

## 07-2. 상속성과 다형성

### 상속
```cpp
class Entity {
protected:
    int x, y;
public:
    virtual void update() {
        // 기본 업데이트
    }
};

class Player : public Entity {
public:
    void update() override {
        // 플레이어 업데이트
    }
};

class Enemy : public Entity {
public:
    void update() override {
        // 적 업데이트
    }
};
```

### 다형성
```cpp
std::vector<Entity*> entities;
entities.push_back(new Player());
entities.push_back(new Enemy());

for (Entity* e : entities) {
    e->update();  // 각자의 update() 호출
}
```

---

## 07-3. 생성자와 소멸자

### 생성자
```cpp
class Bullet {
    int x, y;
    int speed;
public:
    // 기본 생성자
    Bullet() : x(0), y(0), speed(10) {}

    // 매개변수 생성자
    Bullet(int startX, int startY, int spd)
        : x(startX), y(startY), speed(spd) {}

    // 복사 생성자
    Bullet(const Bullet& other)
        : x(other.x), y(other.y), speed(other.speed) {}
};
```

### 소멸자
```cpp
class ResourceHolder {
    int* data;
public:
    ResourceHolder() {
        data = new int[100];
    }

    ~ResourceHolder() {
        delete[] data;  // 메모리 해제
        std::cout << "소멸자 호출" << std::endl;
    }
};
```

---

## 07-4. 자신을 가리키는 this 포인터

```cpp
class Player {
    int hp;
public:
    Player& setHp(int hp) {
        this->hp = hp;  // this로 구분
        return *this;   // 자기 자신 반환 (체이닝)
    }

    Player& heal(int amount) {
        this->hp += amount;
        return *this;
    }
};

// 메서드 체이닝
Player player;
player.setHp(100).heal(20);
```

---

## 07-5. 함수와 연산자 오버로딩

### 함수 오버로딩
```cpp
class Math {
public:
    int add(int a, int b) { return a + b; }
    double add(double a, double b) { return a + b; }
    int add(int a, int b, int c) { return a + b + c; }
};
```

### 연산자 오버로딩
```cpp
class Vector2 {
public:
    float x, y;

    Vector2 operator+(const Vector2& other) const {
        return {x + other.x, y + other.y};
    }

    Vector2 operator*(float scalar) const {
        return {x * scalar, y * scalar};
    }

    bool operator==(const Vector2& other) const {
        return x == other.x && y == other.y;
    }
};

Vector2 a{1, 2};
Vector2 b{3, 4};
Vector2 c = a + b;  // {4, 6}
```

---

## 07-6. 접근 지정자와 프렌드

### 접근 지정자
```cpp
class MyClass {
public:     // 어디서든 접근 가능
    int publicVar;

protected:  // 자신과 자식 클래스만
    int protectedVar;

private:    // 자신만 접근 가능
    int privateVar;
};
```

### friend 키워드
```cpp
class Player {
    friend class GameManager;  // GameManager는 private 접근 가능
    friend void debugPrint(const Player& p);

private:
    int secretHp;
};

void debugPrint(const Player& p) {
    std::cout << p.secretHp << std::endl;  // 접근 가능
}
```

---

## 실무 포인트
> 게임에서 Vector2, Vector3는 연산자 오버로딩 필수.
> 상속보다 컴포지션을 선호하는 추세 (Chapter 08).

---

## 예제 파일
- `examples/Encapsulation.cpp` - 캡슐화
- `examples/Inheritance.cpp` - 상속
- `examples/Polymorphism.cpp` - 다형성
- `examples/Constructor.cpp` - 생성자/소멸자
- `examples/OperatorOverload.cpp` - 연산자 오버로딩

---

## 다음 단계
→ Chapter 08: 객체지향을 돕는 기능들
