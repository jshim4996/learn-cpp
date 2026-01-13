/**
 * Chapter 16 - 함수 키워드 (default, delete, override, final)
 *
 * 컴파일: g++ -std=c++17 -o FunctionKeywords FunctionKeywords.cpp
 * 실행: ./FunctionKeywords
 */
#include <iostream>
#include <string>
#include <memory>

// ===== default =====

class DefaultExample {
public:
    int value;

    // 기본 생성자 명시적 요청
    DefaultExample() = default;

    // 사용자 정의 생성자
    DefaultExample(int v) : value(v) {}

    // 기본 복사 생성자/대입 연산자 명시
    DefaultExample(const DefaultExample&) = default;
    DefaultExample& operator=(const DefaultExample&) = default;

    // 기본 이동 생성자/대입 연산자 명시
    DefaultExample(DefaultExample&&) = default;
    DefaultExample& operator=(DefaultExample&&) = default;

    // 기본 소멸자 명시
    ~DefaultExample() = default;
};

// ===== delete =====

class NonCopyable {
public:
    int data;

    NonCopyable() : data(0) {}
    NonCopyable(int d) : data(d) {}

    // 복사 금지
    NonCopyable(const NonCopyable&) = delete;
    NonCopyable& operator=(const NonCopyable&) = delete;

    // 이동은 허용
    NonCopyable(NonCopyable&&) = default;
    NonCopyable& operator=(NonCopyable&&) = default;
};

// 특정 타입 변환 금지
class NoImplicitConversion {
public:
    NoImplicitConversion(int x) {}

    // double로부터 생성 금지
    NoImplicitConversion(double) = delete;
};

// 싱글톤 패턴
class Singleton {
private:
    Singleton() { std::cout << "Singleton created" << std::endl; }

public:
    // 복사/이동 금지
    Singleton(const Singleton&) = delete;
    Singleton(Singleton&&) = delete;
    Singleton& operator=(const Singleton&) = delete;
    Singleton& operator=(Singleton&&) = delete;

    static Singleton& getInstance() {
        static Singleton instance;
        return instance;
    }

    void doSomething() {
        std::cout << "Singleton doing something" << std::endl;
    }
};

// ===== override =====

class Entity {
public:
    virtual void update() {
        std::cout << "Entity::update()" << std::endl;
    }

    virtual void render() const {
        std::cout << "Entity::render()" << std::endl;
    }

    virtual void onCollision(Entity* other) {
        std::cout << "Entity::onCollision()" << std::endl;
    }

    virtual ~Entity() = default;
};

class Player : public Entity {
public:
    // override: 부모의 가상 함수를 재정의함을 명시
    void update() override {
        std::cout << "Player::update() - 입력 처리" << std::endl;
    }

    void render() const override {
        std::cout << "Player::render() - 스프라이트 그리기" << std::endl;
    }

    // 오타 방지! override 없이는 새 함수가 됨
    // void updata() override { }  // 컴파일 에러! 부모에 updata 없음

    // const 누락 방지
    // void render() override { }  // 컴파일 에러! const가 다름

    void onCollision(Entity* other) override {
        std::cout << "Player::onCollision() - 데미지 처리" << std::endl;
    }
};

class Enemy : public Entity {
public:
    void update() override {
        std::cout << "Enemy::update() - AI 처리" << std::endl;
    }

    void render() const override {
        std::cout << "Enemy::render()" << std::endl;
    }
};

// ===== final =====

// final 클래스: 상속 불가
class FinalClass final {
public:
    void method() {
        std::cout << "FinalClass::method()" << std::endl;
    }
};

// class CannotInherit : public FinalClass { };  // 컴파일 에러!

class BaseClass {
public:
    virtual void canOverride() {
        std::cout << "BaseClass::canOverride()" << std::endl;
    }

    // final 메서드: 자식에서 재정의 불가
    virtual void cannotOverride() final {
        std::cout << "BaseClass::cannotOverride()" << std::endl;
    }

    virtual ~BaseClass() = default;
};

class DerivedClass : public BaseClass {
public:
    void canOverride() override {
        std::cout << "DerivedClass::canOverride()" << std::endl;
    }

    // void cannotOverride() override { }  // 컴파일 에러! final 메서드
};

// 게임 예제: 코어 시스템
class CoreSystem {
public:
    // 코어 초기화는 수정 불가
    virtual void coreInit() final {
        std::cout << "Core initialization (cannot override)" << std::endl;
        init();  // 자식에서 커스터마이징 가능
    }

    // 자식에서 구현
    virtual void init() {
        std::cout << "Default init" << std::endl;
    }

    virtual ~CoreSystem() = default;
};

class GameSystem : public CoreSystem {
public:
    void init() override {
        std::cout << "GameSystem custom init" << std::endl;
    }
};

int main() {
    std::cout << "=== default ===" << std::endl;

    DefaultExample obj1;         // 기본 생성자
    DefaultExample obj2(42);     // 사용자 정의 생성자
    DefaultExample obj3 = obj2;  // 복사 생성자

    std::cout << "obj2.value = " << obj2.value << std::endl;
    std::cout << "obj3.value = " << obj3.value << std::endl;

    std::cout << "\n=== delete (복사 금지) ===" << std::endl;

    NonCopyable nc1(100);
    // NonCopyable nc2 = nc1;  // 컴파일 에러! 복사 금지

    NonCopyable nc2 = std::move(nc1);  // 이동은 OK
    std::cout << "nc2.data = " << nc2.data << std::endl;

    std::cout << "\n=== delete (암시적 변환 금지) ===" << std::endl;

    NoImplicitConversion nic1(10);      // OK
    // NoImplicitConversion nic2(3.14);  // 컴파일 에러! double 금지

    std::cout << "암시적 변환 금지 예제" << std::endl;

    std::cout << "\n=== Singleton (delete 활용) ===" << std::endl;

    Singleton& s1 = Singleton::getInstance();
    Singleton& s2 = Singleton::getInstance();

    s1.doSomething();
    s2.doSomething();

    std::cout << "Same instance: " << (&s1 == &s2 ? "yes" : "no") << std::endl;

    std::cout << "\n=== override ===" << std::endl;

    std::unique_ptr<Entity> entity = std::make_unique<Entity>();
    std::unique_ptr<Entity> player = std::make_unique<Player>();
    std::unique_ptr<Entity> enemy = std::make_unique<Enemy>();

    entity->update();
    player->update();
    enemy->update();

    std::cout << "\n";
    entity->render();
    player->render();
    enemy->render();

    std::cout << "\n=== final 클래스 ===" << std::endl;

    FinalClass fc;
    fc.method();
    std::cout << "FinalClass는 상속 불가" << std::endl;

    std::cout << "\n=== final 메서드 ===" << std::endl;

    DerivedClass dc;
    dc.canOverride();
    dc.cannotOverride();  // BaseClass 버전 호출

    std::cout << "\n=== 게임 시스템 (final 활용) ===" << std::endl;

    GameSystem gs;
    gs.coreInit();  // 코어 초기화 후 커스텀 init 호출

    std::cout << "\n=== 키워드 요약 ===" << std::endl;
    std::cout << "- default: 컴파일러 기본 구현 사용" << std::endl;
    std::cout << "- delete: 함수 사용 금지" << std::endl;
    std::cout << "- override: 가상 함수 재정의 명시 (오타 방지)" << std::endl;
    std::cout << "- final: 상속/재정의 금지" << std::endl;

    return 0;
}
