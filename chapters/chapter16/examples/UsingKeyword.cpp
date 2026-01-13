/**
 * Chapter 16 - using 키워드
 *
 * 컴파일: g++ -std=c++17 -o UsingKeyword UsingKeyword.cpp
 * 실행: ./UsingKeyword
 */
#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <memory>
#include <functional>

// ===== 타입 별칭 (using vs typedef) =====

// typedef (기존 방식)
typedef int PlayerID;
typedef std::vector<int> IntVector;
typedef int (*FunctionPointer)(int, int);

// using (모던 방식) - 권장
using EnemyID = int;
using StringVector = std::vector<std::string>;
using FuncPtr = int(*)(int, int);

// 템플릿 별칭 (using만 가능!)
template<typename T>
using Vec = std::vector<T>;

template<typename K, typename V>
using Dict = std::map<K, V>;

template<typename T>
using UniquePtr = std::unique_ptr<T>;

template<typename T>
using SharedPtr = std::shared_ptr<T>;

// 함수 타입 별칭
using Callback = std::function<void(int)>;
using UpdateFunc = std::function<void(float)>;
using DamageCalc = std::function<int(int, int)>;

// 게임용 타입 별칭
using Position = std::pair<float, float>;
using Inventory = std::map<std::string, int>;
using EnemyList = std::vector<std::string>;

// 클래스 내부 타입 별칭
class GameObject {
public:
    using ID = unsigned int;
    using Ptr = std::shared_ptr<GameObject>;
    using WeakPtr = std::weak_ptr<GameObject>;
    using Container = std::vector<Ptr>;

    ID id;
    std::string name;

    GameObject(ID i, const std::string& n) : id(i), name(n) {}

    static Ptr create(ID id, const std::string& name) {
        return std::make_shared<GameObject>(id, name);
    }
};

// 상속에서 using
class Base {
protected:
    int value;

public:
    Base(int v) : value(v) {}

    void publicMethod() {
        std::cout << "Base::publicMethod" << std::endl;
    }

protected:
    void protectedMethod() {
        std::cout << "Base::protectedMethod" << std::endl;
    }
};

class Derived : public Base {
public:
    using Base::Base;  // 생성자 상속

    using Base::protectedMethod;  // protected를 public으로 노출

    void useBase() {
        protectedMethod();  // 이제 public으로 호출 가능
    }
};

// 네임스페이스 using
namespace Game {
    namespace Physics {
        struct Vector2 {
            float x, y;
        };

        float dot(const Vector2& a, const Vector2& b) {
            return a.x * b.x + a.y * b.y;
        }
    }

    namespace Audio {
        void playSound(const std::string& name) {
            std::cout << "Playing: " << name << std::endl;
        }
    }
}

int add(int a, int b) { return a + b; }

int main() {
    std::cout << "=== 타입 별칭 기본 ===" << std::endl;

    // 기본 별칭
    PlayerID playerId = 1001;
    EnemyID enemyId = 2001;

    std::cout << "Player ID: " << playerId << std::endl;
    std::cout << "Enemy ID: " << enemyId << std::endl;

    // 컨테이너 별칭
    IntVector scores = {100, 85, 92};
    StringVector names = {"Alice", "Bob", "Charlie"};

    std::cout << "Scores: " << scores.size() << " items" << std::endl;
    std::cout << "Names: " << names.size() << " items" << std::endl;

    std::cout << "\n=== 템플릿 별칭 ===" << std::endl;

    Vec<int> numbers = {1, 2, 3, 4, 5};
    Vec<std::string> items = {"Sword", "Shield"};
    Dict<std::string, int> inventory = {{"Potion", 5}, {"Gold", 100}};

    std::cout << "Numbers: " << numbers.size() << " items" << std::endl;
    std::cout << "Inventory: " << inventory.size() << " entries" << std::endl;

    // 스마트 포인터 별칭
    UniquePtr<int> uniqueNum = std::make_unique<int>(42);
    SharedPtr<std::string> sharedStr = std::make_shared<std::string>("Hello");

    std::cout << "Unique: " << *uniqueNum << std::endl;
    std::cout << "Shared: " << *sharedStr << std::endl;

    std::cout << "\n=== 함수 타입 별칭 ===" << std::endl;

    // 콜백 함수
    Callback onDamage = [](int damage) {
        std::cout << "Took " << damage << " damage!" << std::endl;
    };
    onDamage(50);

    // 업데이트 함수
    UpdateFunc playerUpdate = [](float dt) {
        std::cout << "Player update, dt=" << dt << std::endl;
    };
    playerUpdate(0.016f);

    // 데미지 계산 함수
    DamageCalc calcDamage = [](int attack, int defense) {
        return std::max(0, attack - defense);
    };
    std::cout << "Damage: " << calcDamage(50, 20) << std::endl;

    // 함수 포인터 (기존 방식 vs using)
    FuncPtr addPtr = add;
    std::cout << "Function pointer: " << addPtr(10, 20) << std::endl;

    std::cout << "\n=== 게임용 별칭 ===" << std::endl;

    Position playerPos = {100.0f, 200.0f};
    std::cout << "Position: (" << playerPos.first << ", " << playerPos.second << ")" << std::endl;

    Inventory bag;
    bag["Sword"] = 1;
    bag["Potion"] = 10;
    bag["Gold"] = 500;

    std::cout << "Inventory:" << std::endl;
    for (const auto& [item, count] : bag) {
        std::cout << "  " << item << ": " << count << std::endl;
    }

    std::cout << "\n=== 클래스 내부 타입 ===" << std::endl;

    GameObject::Ptr obj1 = GameObject::create(1, "Player");
    GameObject::Ptr obj2 = GameObject::create(2, "Enemy");

    GameObject::Container objects;
    objects.push_back(obj1);
    objects.push_back(obj2);

    std::cout << "Game objects:" << std::endl;
    for (const auto& obj : objects) {
        std::cout << "  ID:" << obj->id << " Name:" << obj->name << std::endl;
    }

    std::cout << "\n=== 생성자 상속 (using Base::Base) ===" << std::endl;

    Derived d(42);  // Base 생성자 사용
    d.publicMethod();
    d.protectedMethod();  // public으로 노출됨

    std::cout << "\n=== 네임스페이스 using ===" << std::endl;

    // using namespace (전체)
    using namespace Game::Audio;
    playSound("explosion.wav");

    // using 특정 항목
    using Game::Physics::Vector2;
    using Game::Physics::dot;

    Vector2 v1{3.0f, 4.0f};
    Vector2 v2{1.0f, 2.0f};
    std::cout << "Dot product: " << dot(v1, v2) << std::endl;

    std::cout << "\n=== using vs typedef ===" << std::endl;
    std::cout << "- using이 더 읽기 쉬움" << std::endl;
    std::cout << "- using은 템플릿 별칭 지원" << std::endl;
    std::cout << "- 모던 C++에서는 using 권장" << std::endl;

    return 0;
}
