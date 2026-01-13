/**
 * Chapter 14 - 널 포인터 (nullptr)
 *
 * 컴파일: g++ -std=c++17 -o Nullptr Nullptr.cpp
 * 실행: ./Nullptr
 */
#include <iostream>
#include <string>
#include <memory>

// 오버로딩 문제 시연
void process(int value) {
    std::cout << "process(int): " << value << std::endl;
}

void process(int* ptr) {
    if (ptr) {
        std::cout << "process(int*): " << *ptr << std::endl;
    } else {
        std::cout << "process(int*): nullptr" << std::endl;
    }
}

// 게임 오브젝트
class GameObject {
public:
    std::string name;
    GameObject(const std::string& n) : name(n) {}
    void update() { std::cout << name << " updated" << std::endl; }
};

// 부모 클래스를 인자로 받는 함수
void updateObject(GameObject* obj) {
    if (obj != nullptr) {
        obj->update();
    } else {
        std::cout << "No object to update" << std::endl;
    }
}

int main() {
    std::cout << "=== NULL vs nullptr ===" << std::endl;

    // 기존 NULL 문제
    // NULL은 보통 0으로 정의됨: #define NULL 0
    int* p1 = NULL;    // 작동하지만...
    int* p2 = nullptr; // C++11 권장

    std::cout << "NULL과 nullptr의 차이:" << std::endl;

    // 오버로딩 문제
    int value = 10;
    int* ptr = &value;

    process(0);        // int 버전 호출 (의도는 포인터?)
    process(ptr);      // int* 버전 호출
    // process(NULL);  // 모호함! 컴파일러에 따라 다름
    process(nullptr);  // 명확하게 int* 버전 호출

    std::cout << "\n=== nullptr 기본 사용 ===" << std::endl;

    // 포인터 초기화
    int* empty = nullptr;

    // nullptr 체크
    if (empty == nullptr) {
        std::cout << "Pointer is null" << std::endl;
    }

    // 불리언 컨텍스트
    if (!empty) {
        std::cout << "Pointer is null (boolean check)" << std::endl;
    }

    // 값 할당 후
    int number = 42;
    empty = &number;

    if (empty != nullptr) {
        std::cout << "Pointer value: " << *empty << std::endl;
    }

    std::cout << "\n=== 게임에서 nullptr 활용 ===" << std::endl;

    // 게임 오브젝트 포인터
    GameObject* player = new GameObject("Player");
    GameObject* enemy = nullptr;

    updateObject(player);   // 업데이트 됨
    updateObject(enemy);    // nullptr 처리

    // 조건부 실행
    if (enemy != nullptr) {
        enemy->update();
    } else {
        std::cout << "Enemy not spawned yet" << std::endl;
    }

    // 삼항 연산자와 nullptr
    std::string targetName = (enemy != nullptr) ? enemy->name : "No target";
    std::cout << "Target: " << targetName << std::endl;

    delete player;
    player = nullptr;  // 삭제 후 nullptr로 설정 (권장)

    std::cout << "\n=== nullptr과 스마트 포인터 ===" << std::endl;

    // unique_ptr
    std::unique_ptr<GameObject> smartPlayer = std::make_unique<GameObject>("SmartPlayer");
    std::unique_ptr<GameObject> smartEnemy = nullptr;

    if (smartPlayer) {  // nullptr 체크 (암시적)
        smartPlayer->update();
    }

    if (!smartEnemy) {
        std::cout << "Smart enemy is null" << std::endl;
    }

    // shared_ptr
    std::shared_ptr<GameObject> sharedObj = nullptr;
    if (sharedObj == nullptr) {
        std::cout << "Shared object is null" << std::endl;
        sharedObj = std::make_shared<GameObject>("SharedObject");
    }

    // reset으로 nullptr 설정
    smartPlayer.reset();  // nullptr로 리셋
    if (!smartPlayer) {
        std::cout << "Smart player reset to null" << std::endl;
    }

    std::cout << "\n=== nullptr 안전 패턴 ===" << std::endl;

    // 안전한 삭제 패턴
    auto safeDelete = [](GameObject*& ptr) {
        if (ptr != nullptr) {
            delete ptr;
            ptr = nullptr;
            std::cout << "Safely deleted and nullified" << std::endl;
        }
    };

    GameObject* temp = new GameObject("Temp");
    safeDelete(temp);
    safeDelete(temp);  // 두 번 호출해도 안전

    // optional 대신 포인터 사용 시
    auto findEnemy = [](const std::string& name) -> GameObject* {
        if (name == "Goblin") {
            return new GameObject("Goblin");
        }
        return nullptr;  // 못 찾으면 nullptr
    };

    GameObject* found = findEnemy("Goblin");
    if (found != nullptr) {
        std::cout << "Found: " << found->name << std::endl;
        delete found;
    }

    found = findEnemy("Dragon");
    if (found == nullptr) {
        std::cout << "Dragon not found" << std::endl;
    }

    std::cout << "\n=== nullptr 타입 ===" << std::endl;

    // nullptr_t 타입
    std::nullptr_t nullValue = nullptr;
    int* p3 = nullValue;
    double* p4 = nullValue;

    std::cout << "nullptr can be assigned to any pointer type" << std::endl;
    std::cout << "sizeof(nullptr): " << sizeof(nullptr) << " bytes" << std::endl;

    std::cout << "\n=== nullptr 사용 가이드 ===" << std::endl;
    std::cout << "- NULL 대신 항상 nullptr 사용" << std::endl;
    std::cout << "- 포인터 비교 시 == nullptr 사용" << std::endl;
    std::cout << "- delete 후 nullptr 설정 권장" << std::endl;
    std::cout << "- 스마트 포인터 우선 사용" << std::endl;

    return 0;
}
