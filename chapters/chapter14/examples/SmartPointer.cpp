/**
 * Chapter 14 - 스마트 포인터
 *
 * 컴파일: g++ -std=c++17 -o SmartPointer SmartPointer.cpp
 * 실행: ./SmartPointer
 */
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class GameObject {
public:
    std::string name;

    GameObject(const std::string& n) : name(n) {
        std::cout << "  [Created] " << name << std::endl;
    }

    ~GameObject() {
        std::cout << "  [Destroyed] " << name << std::endl;
    }

    void update() {
        std::cout << "  " << name << " updated" << std::endl;
    }
};

// 팩토리 함수
std::unique_ptr<GameObject> createEnemy(const std::string& type) {
    return std::make_unique<GameObject>("Enemy_" + type);
}

// unique_ptr을 인자로 받기 (소유권 이전)
void processObject(std::unique_ptr<GameObject> obj) {
    std::cout << "Processing " << obj->name << std::endl;
}  // obj 소멸

// shared_ptr을 인자로 받기 (소유권 공유)
void shareObject(std::shared_ptr<GameObject> obj) {
    std::cout << "Shared processing " << obj->name << std::endl;
    std::cout << "  Reference count: " << obj.use_count() << std::endl;
}

int main() {
    std::cout << "=== unique_ptr (단독 소유) ===" << std::endl;
    {
        // 생성
        std::unique_ptr<GameObject> player = std::make_unique<GameObject>("Player");

        // 사용
        player->update();
        std::cout << "Player name: " << player->name << std::endl;

        // 포인터 접근
        GameObject* rawPtr = player.get();  // 원시 포인터 얻기 (소유권 유지)
        std::cout << "Via raw pointer: " << rawPtr->name << std::endl;

        // 소유권 이전 (move)
        std::unique_ptr<GameObject> player2 = std::move(player);
        // player는 이제 nullptr

        if (!player) {
            std::cout << "player is now nullptr" << std::endl;
        }
        player2->update();

        // 해제 및 재할당
        player2.reset();  // 명시적 해제
        player2 = std::make_unique<GameObject>("Player_New");

    }  // 자동 해제

    std::cout << "\n=== shared_ptr (공유 소유) ===" << std::endl;
    {
        std::shared_ptr<GameObject> enemy1 = std::make_shared<GameObject>("SharedEnemy");
        std::cout << "Reference count: " << enemy1.use_count() << std::endl;

        {
            std::shared_ptr<GameObject> enemy2 = enemy1;  // 복사 (소유권 공유)
            std::cout << "After copy - count: " << enemy1.use_count() << std::endl;

            std::shared_ptr<GameObject> enemy3 = enemy1;
            std::cout << "After another copy - count: " << enemy1.use_count() << std::endl;

        }  // enemy2, enemy3 범위 종료

        std::cout << "After scope exit - count: " << enemy1.use_count() << std::endl;

    }  // 마지막 참조 해제, 객체 소멸

    std::cout << "\n=== weak_ptr (약한 참조) ===" << std::endl;
    {
        std::shared_ptr<GameObject> item = std::make_shared<GameObject>("Item");
        std::weak_ptr<GameObject> weakItem = item;  // 참조 카운트 증가 안 함

        std::cout << "shared count: " << item.use_count() << std::endl;

        // weak_ptr 사용
        if (auto locked = weakItem.lock()) {  // shared_ptr로 변환
            std::cout << "Item still exists: " << locked->name << std::endl;
        }

        // 원본 해제
        item.reset();

        // weak_ptr 체크
        if (weakItem.expired()) {
            std::cout << "Item has been destroyed" << std::endl;
        }
    }

    std::cout << "\n=== 게임에서 활용 ===" << std::endl;

    // 오브젝트 관리
    std::vector<std::unique_ptr<GameObject>> gameObjects;
    gameObjects.push_back(std::make_unique<GameObject>("Hero"));
    gameObjects.push_back(std::make_unique<GameObject>("Enemy1"));
    gameObjects.push_back(std::make_unique<GameObject>("Enemy2"));

    std::cout << "\nUpdating all objects:" << std::endl;
    for (auto& obj : gameObjects) {
        obj->update();
    }

    // 특정 오브젝트 제거
    std::cout << "\nRemoving Enemy1:" << std::endl;
    gameObjects.erase(gameObjects.begin() + 1);

    std::cout << "\nRemaining objects:" << std::endl;
    for (auto& obj : gameObjects) {
        std::cout << "  " << obj->name << std::endl;
    }

    // 팩토리 패턴
    std::cout << "\nUsing factory:" << std::endl;
    auto goblin = createEnemy("Goblin");
    auto orc = createEnemy("Orc");
    goblin->update();

    // 소유권 이전
    std::cout << "\nTransferring ownership:" << std::endl;
    processObject(std::move(goblin));
    // goblin은 이제 nullptr

    std::cout << "\n=== 순환 참조 방지 ===" << std::endl;

    // 순환 참조 문제 예시 (weak_ptr로 해결)
    struct Node {
        std::string name;
        std::shared_ptr<Node> next;
        std::weak_ptr<Node> prev;  // weak_ptr로 순환 참조 방지

        Node(const std::string& n) : name(n) {
            std::cout << "  Node " << name << " created" << std::endl;
        }
        ~Node() {
            std::cout << "  Node " << name << " destroyed" << std::endl;
        }
    };

    {
        auto node1 = std::make_shared<Node>("A");
        auto node2 = std::make_shared<Node>("B");

        node1->next = node2;
        node2->prev = node1;  // weak_ptr 사용

        std::cout << "node1 count: " << node1.use_count() << std::endl;
        std::cout << "node2 count: " << node2.use_count() << std::endl;
    }

    std::cout << "\n=== 스마트 포인터 가이드 ===" << std::endl;
    std::cout << "- unique_ptr: 단독 소유, 기본 선택" << std::endl;
    std::cout << "- shared_ptr: 공유 소유 필요 시" << std::endl;
    std::cout << "- weak_ptr: 순환 참조 방지, 캐시 등" << std::endl;
    std::cout << "- make_unique/make_shared 사용 권장" << std::endl;

    return 0;
}
