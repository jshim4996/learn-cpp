/**
 * Chapter 09 - SRP (Single Responsibility Principle)
 * 단일 책임 원칙: 클래스는 하나의 책임만 가져야 한다
 *
 * 컴파일: g++ -o SRP SRP.cpp
 * 실행: ./SRP
 */
#include <iostream>
#include <string>
#include <vector>
#include <fstream>

// ❌ 나쁜 예: 하나의 클래스가 여러 책임을 가짐
class BadPlayer {
    std::string name;
    int hp;
    int x, y;

public:
    BadPlayer(const std::string& n) : name(n), hp(100), x(0), y(0) {}

    // 책임 1: 게임 로직
    void move(int dx, int dy) { x += dx; y += dy; }
    void takeDamage(int damage) { hp -= damage; }

    // 책임 2: 렌더링 (다른 책임!)
    void render() {
        std::cout << "Drawing " << name << " at (" << x << ", " << y << ")" << std::endl;
    }

    // 책임 3: 파일 저장 (또 다른 책임!)
    void saveToFile(const std::string& filename) {
        std::cout << "Saving " << name << " to " << filename << std::endl;
    }

    // 책임 4: 네트워크 전송 (또 또 다른 책임!)
    void sendOverNetwork() {
        std::cout << "Sending " << name << " data over network" << std::endl;
    }
};

// ✅ 좋은 예: 각 클래스가 하나의 책임만 가짐

// 책임 1: 플레이어 데이터와 게임 로직
class Player {
    std::string name;
    int hp;
    int x, y;

public:
    Player(const std::string& n) : name(n), hp(100), x(0), y(0) {}

    void move(int dx, int dy) { x += dx; y += dy; }
    void takeDamage(int damage) { hp -= damage; }

    // Getter for other classes
    std::string getName() const { return name; }
    int getHP() const { return hp; }
    int getX() const { return x; }
    int getY() const { return y; }
};

// 책임 2: 렌더링만 담당
class PlayerRenderer {
public:
    void render(const Player& player) {
        std::cout << "Drawing " << player.getName()
                  << " at (" << player.getX() << ", " << player.getY() << ")"
                  << " HP: " << player.getHP() << std::endl;
    }
};

// 책임 3: 저장/로드만 담당
class PlayerSerializer {
public:
    void saveToFile(const Player& player, const std::string& filename) {
        std::cout << "Saving " << player.getName() << " to " << filename << std::endl;
        // 실제로는 파일에 저장
    }

    Player loadFromFile(const std::string& filename) {
        std::cout << "Loading player from " << filename << std::endl;
        return Player("LoadedPlayer");
    }
};

// 책임 4: 네트워크 통신만 담당
class PlayerNetworkHandler {
public:
    void send(const Player& player) {
        std::cout << "Sending " << player.getName() << " data over network" << std::endl;
    }

    void receive() {
        std::cout << "Receiving player data from network" << std::endl;
    }
};

int main() {
    std::cout << "=== SRP (단일 책임 원칙) ===" << std::endl;

    std::cout << "\n--- 나쁜 예: 하나의 클래스가 모든 것을 함 ---" << std::endl;
    BadPlayer badPlayer("BadHero");
    badPlayer.move(10, 20);
    badPlayer.render();
    badPlayer.saveToFile("save.dat");
    badPlayer.sendOverNetwork();

    std::cout << "\n--- 좋은 예: 책임 분리 ---" << std::endl;
    Player player("GoodHero");
    PlayerRenderer renderer;
    PlayerSerializer serializer;
    PlayerNetworkHandler networkHandler;

    player.move(10, 20);
    renderer.render(player);
    serializer.saveToFile(player, "save.dat");
    networkHandler.send(player);

    std::cout << "\n=== SRP의 장점 ===" << std::endl;
    std::cout << "- 클래스가 변경되는 이유가 하나뿐" << std::endl;
    std::cout << "- 테스트하기 쉬움" << std::endl;
    std::cout << "- 재사용성 증가" << std::endl;
    std::cout << "- 유지보수 용이" << std::endl;

    return 0;
}
