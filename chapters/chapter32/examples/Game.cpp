/**
 * Chapter 32 - 2D RPG 게임
 *
 * 게임 클래스 (RPG 버전)
 *
 * 컴파일: g++ -std=c++17 Game.cpp -o RPGGameTest
 */
#include <iostream>
#include <string>
#include <memory>

// 게임 상태
enum class RPGGameState {
    Title,
    Exploring,     // 맵 탐험
    Dialogue,      // NPC 대화
    Battle,        // 전투
    Menu,          // 메뉴
    Shop,          // 상점
    Inn,           // 여관
    GameOver
};

std::string stateToString(RPGGameState state) {
    switch (state) {
        case RPGGameState::Title: return "Title";
        case RPGGameState::Exploring: return "Exploring";
        case RPGGameState::Dialogue: return "Dialogue";
        case RPGGameState::Battle: return "Battle";
        case RPGGameState::Menu: return "Menu";
        case RPGGameState::Shop: return "Shop";
        case RPGGameState::Inn: return "Inn";
        case RPGGameState::GameOver: return "GameOver";
    }
    return "Unknown";
}

// 플레이어 스탯
struct PlayerStats {
    std::string name = "용사";
    int level = 1;
    int exp = 0;
    int expToNext = 100;

    int hp = 100, maxHP = 100;
    int mp = 30, maxMP = 30;
    int attack = 15;
    int defense = 8;
    int magic = 12;
    int speed = 10;

    int gold = 500;

    void gainExp(int amount) {
        exp += amount;
        std::cout << "+" << amount << " EXP" << std::endl;

        while (exp >= expToNext) {
            levelUp();
        }
    }

    void levelUp() {
        exp -= expToNext;
        level++;
        expToNext = level * 100;

        maxHP += 10;
        maxMP += 5;
        attack += 3;
        defense += 2;
        magic += 2;
        speed += 1;

        hp = maxHP;
        mp = maxMP;

        std::cout << "*** LEVEL UP! ***" << std::endl;
        std::cout << "Level " << level << " achieved!" << std::endl;
    }

    void print() const {
        std::cout << name << " Lv." << level << std::endl;
        std::cout << "  HP: " << hp << "/" << maxHP << std::endl;
        std::cout << "  MP: " << mp << "/" << maxMP << std::endl;
        std::cout << "  ATK: " << attack << " DEF: " << defense << std::endl;
        std::cout << "  MAG: " << magic << " SPD: " << speed << std::endl;
        std::cout << "  Gold: " << gold << std::endl;
        std::cout << "  EXP: " << exp << "/" << expToNext << std::endl;
    }
};

// RPG 게임 클래스
class RPGGame {
private:
    RPGGameState state = RPGGameState::Title;
    PlayerStats player;
    bool running = false;

    // 현재 맵
    std::string currentMap = "village";

    // 퀘스트 플래그
    bool hasMainQuestStarted = false;
    bool hasBossKey = false;

public:
    bool init(const std::string& title) {
        std::cout << "Initializing: " << title << std::endl;

        // 리소스 로드
        std::cout << "  Loading maps..." << std::endl;
        std::cout << "  Loading sprites..." << std::endl;
        std::cout << "  Loading dialogues..." << std::endl;
        std::cout << "  Loading battle data..." << std::endl;

        running = true;
        return true;
    }

    void run() {
        std::cout << "\n=== RPG Game Loop ===" << std::endl;

        // 시뮬레이션
        changeState(RPGGameState::Title);

        // 게임 시작
        std::cout << "\n[Press Start]" << std::endl;
        startNewGame();

        // 탐험
        simulateExploring();

        // 상점 방문
        simulateShop();

        // 여관
        simulateInn();

        // 대화
        simulateDialogue();

        // 전투
        simulateBattle();

        // 최종 상태
        std::cout << "\n=== 최종 상태 ===" << std::endl;
        player.print();
    }

    void changeState(RPGGameState newState) {
        std::cout << "\n[State: " << stateToString(newState) << "]" << std::endl;
        state = newState;
    }

    void startNewGame() {
        player = PlayerStats();
        player.name = "영웅";
        currentMap = "hometown";
        changeState(RPGGameState::Exploring);

        std::cout << "새 게임을 시작합니다..." << std::endl;
        std::cout << "\"" << player.name << "의 모험이 시작된다!\"" << std::endl;
    }

private:
    void simulateExploring() {
        std::cout << "\n--- 탐험 ---" << std::endl;
        changeState(RPGGameState::Exploring);

        std::cout << "현재 위치: " << currentMap << std::endl;
        std::cout << "주변을 둘러본다..." << std::endl;
        std::cout << "  - 북쪽: 숲으로 가는 길" << std::endl;
        std::cout << "  - 동쪽: 상점" << std::endl;
        std::cout << "  - 서쪽: 여관" << std::endl;
        std::cout << "  - 마을 광장에 촌장이 서 있다." << std::endl;
    }

    void simulateShop() {
        std::cout << "\n--- 상점 ---" << std::endl;
        changeState(RPGGameState::Shop);

        std::cout << "상점 주인: \"어서오게!\"" << std::endl;
        std::cout << "\n[판매 목록]" << std::endl;
        std::cout << "  1. 포션 (50G) - HP 30 회복" << std::endl;
        std::cout << "  2. 마나포션 (80G) - MP 20 회복" << std::endl;
        std::cout << "  3. 강철 검 (300G) - ATK +10" << std::endl;
        std::cout << "  4. 가죽 갑옷 (200G) - DEF +5" << std::endl;

        // 구매 시뮬레이션
        int potionCost = 50;
        if (player.gold >= potionCost) {
            player.gold -= potionCost;
            std::cout << "\n포션을 구매했다! (-" << potionCost << "G)" << std::endl;
        }
    }

    void simulateInn() {
        std::cout << "\n--- 여관 ---" << std::endl;
        changeState(RPGGameState::Inn);

        std::cout << "여관 주인: \"하룻밤 묵으시려면 30G입니다.\"" << std::endl;

        int innCost = 30;
        if (player.gold >= innCost) {
            player.gold -= innCost;
            player.hp = player.maxHP;
            player.mp = player.maxMP;
            std::cout << "여관에서 휴식을 취했다. HP/MP 완전 회복!" << std::endl;
        }
    }

    void simulateDialogue() {
        std::cout << "\n--- NPC 대화 ---" << std::endl;
        changeState(RPGGameState::Dialogue);

        std::cout << "\n촌장: \"오, " << player.name << "! 잘 왔네.\"" << std::endl;
        std::cout << "촌장: \"마을 북쪽 숲에 몬스터가 나타났다네.\"" << std::endl;
        std::cout << "촌장: \"자네가 물리쳐 주겠나?\"" << std::endl;
        std::cout << "\n  > 맡겨주세요!" << std::endl;
        std::cout << "    아직은..." << std::endl;

        hasMainQuestStarted = true;
        std::cout << "\n[퀘스트 수락: 숲의 몬스터 토벌]" << std::endl;
    }

    void simulateBattle() {
        std::cout << "\n--- 전투 ---" << std::endl;
        changeState(RPGGameState::Battle);

        std::cout << "\n숲 깊은 곳에서 고블린과 조우했다!" << std::endl;

        int enemyHP = 40;
        int enemyATK = 8;
        std::string enemyName = "고블린";

        std::cout << "\n" << enemyName << " HP: " << enemyHP << std::endl;

        // 턴제 전투 시뮬레이션
        int turn = 1;
        while (enemyHP > 0 && player.hp > 0) {
            std::cout << "\n=== Turn " << turn << " ===" << std::endl;

            // 플레이어 턴
            std::cout << "[" << player.name << "의 턴]" << std::endl;
            std::cout << "  > 공격  마법  아이템  방어" << std::endl;

            int damage = player.attack - 3;  // 적 방어력 3
            enemyHP -= damage;
            std::cout << player.name << "의 공격! " << damage << " 데미지!" << std::endl;

            if (enemyHP <= 0) {
                std::cout << "\n" << enemyName << "을(를) 물리쳤다!" << std::endl;
                player.gainExp(50);
                player.gold += 30;
                std::cout << "+30 Gold" << std::endl;
                break;
            }

            // 적 턴
            std::cout << "\n[" << enemyName << "의 턴]" << std::endl;
            int enemyDamage = enemyATK - player.defense / 2;
            enemyDamage = std::max(1, enemyDamage);
            player.hp -= enemyDamage;
            std::cout << enemyName << "의 공격! " << enemyDamage << " 데미지!" << std::endl;
            std::cout << player.name << " HP: " << player.hp << "/" << player.maxHP << std::endl;

            turn++;
        }

        if (player.hp <= 0) {
            changeState(RPGGameState::GameOver);
            std::cout << "\n게임 오버..." << std::endl;
        } else {
            changeState(RPGGameState::Exploring);
        }
    }
};

int main() {
    std::cout << "=== RPG Game Test ===" << std::endl;

    RPGGame game;
    game.init("HongHwa - 2D RPG");
    game.run();

    return 0;
}
