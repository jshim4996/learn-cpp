# Chapter 06. 객체지향과 클래스

> 객체지향은 게임 개발의 핵심 패러다임

---

## 학습 목표
- 객체지향 프로그래밍 개념 이해
- 클래스와 인스턴스 생성
- 멤버 변수와 멤버 함수

---

## 06-1. 객체지향 이전의 프로그래밍 패러다임

### 절차적 프로그래밍
```cpp
// 데이터와 함수가 분리됨
struct PlayerData {
    int x, y;
    int hp;
};

void movePlayer(PlayerData* player, int dx, int dy) {
    player->x += dx;
    player->y += dy;
}

void damagePlayer(PlayerData* player, int damage) {
    player->hp -= damage;
}
```

### 문제점
- 데이터와 동작이 분리되어 관리 어려움
- 코드 재사용 어려움
- 규모가 커지면 복잡도 증가

---

## 06-2. 객체지향 프로그래밍

### OOP의 핵심 개념
- **캡슐화**: 데이터와 동작을 하나로 묶음
- **상속**: 기존 클래스를 확장
- **다형성**: 같은 인터페이스, 다른 동작
- **추상화**: 복잡한 내부를 숨기고 인터페이스 제공

### 객체지향으로 개선
```cpp
class Player {
private:
    int x, y;
    int hp;

public:
    void move(int dx, int dy) {
        x += dx;
        y += dy;
    }

    void takeDamage(int damage) {
        hp -= damage;
    }
};
```

---

## 06-3. 클래스와 인스턴스

### 클래스 정의
```cpp
class Enemy {
public:
    // 멤버 변수
    int x, y;
    int hp;
    std::string name;

    // 멤버 함수
    void move(int dx, int dy) {
        x += dx;
        y += dy;
    }

    void attack() {
        std::cout << name << "이(가) 공격!" << std::endl;
    }
};
```

### 인스턴스 생성
```cpp
// 스택에 생성
Enemy goblin;
goblin.x = 100;
goblin.y = 200;
goblin.hp = 50;
goblin.name = "고블린";
goblin.attack();

// 힙에 생성
Enemy* orc = new Enemy();
orc->x = 300;
orc->name = "오크";
delete orc;
```

### 멤버 초기화
```cpp
class Player {
public:
    int x = 0;      // C++11 기본값
    int y = 0;
    int hp = 100;

    // 초기화 리스트
    Player() : x(0), y(0), hp(100) {}
    Player(int startX, int startY) : x(startX), y(startY), hp(100) {}
};

Player player1;           // 기본 생성
Player player2(50, 50);   // 매개변수로 생성
```

---

## 실무 포인트
> 게임 오브젝트(플레이어, 적, 아이템)는 모두 클래스로 설계.
> 힙 할당 시 메모리 누수 주의 - 스마트 포인터 사용 권장.

---

## 예제 파일
- `examples/ClassBasic.cpp` - 클래스 기본
- `examples/ObjectCreate.cpp` - 객체 생성

---

## 다음 단계
→ Chapter 07: 객체지향 프로그래밍 특징
