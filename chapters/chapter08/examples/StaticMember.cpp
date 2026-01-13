/**
 * Chapter 08 - 정적 멤버
 *
 * 컴파일: g++ -o StaticMember StaticMember.cpp
 * 실행: ./StaticMember
 */
#include <iostream>
#include <string>
#include <vector>

class Enemy {
private:
    std::string name;
    int hp;

    // 정적 멤버 변수 - 모든 인스턴스가 공유
    static int totalCount;
    static int totalKilled;

public:
    Enemy(const std::string& n, int health) : name(n), hp(health) {
        totalCount++;
        std::cout << name << " 생성 (총 " << totalCount << "마리)" << std::endl;
    }

    ~Enemy() {
        totalCount--;
        std::cout << name << " 소멸 (남은 " << totalCount << "마리)" << std::endl;
    }

    void takeDamage(int damage) {
        hp -= damage;
        if (hp <= 0) {
            totalKilled++;
            std::cout << name << " 처치! (총 " << totalKilled << "마리 처치)" << std::endl;
        }
    }

    // 정적 멤버 함수 - 인스턴스 없이 호출 가능
    static int getTotalCount() { return totalCount; }
    static int getTotalKilled() { return totalKilled; }
    static void resetStats() {
        totalKilled = 0;
        std::cout << "통계 초기화" << std::endl;
    }
};

// 정적 멤버 변수 정의 (클래스 외부)
int Enemy::totalCount = 0;
int Enemy::totalKilled = 0;

// 싱글톤 패턴 예제
class GameManager {
private:
    static GameManager* instance;
    int score;
    bool isRunning;

    // 생성자 private
    GameManager() : score(0), isRunning(true) {
        std::cout << "GameManager 생성" << std::endl;
    }

public:
    // 복사/이동 금지
    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;

    static GameManager* getInstance() {
        if (instance == nullptr) {
            instance = new GameManager();
        }
        return instance;
    }

    static void destroyInstance() {
        delete instance;
        instance = nullptr;
    }

    void addScore(int amount) {
        score += amount;
        std::cout << "점수 +" << amount << " (총: " << score << ")" << std::endl;
    }

    int getScore() const { return score; }
    bool getIsRunning() const { return isRunning; }
    void quit() { isRunning = false; }
};

GameManager* GameManager::instance = nullptr;

int main() {
    std::cout << "=== 정적 멤버 변수 ===" << std::endl;

    std::cout << "초기 적 수: " << Enemy::getTotalCount() << std::endl;

    {
        Enemy goblin1("고블린1", 30);
        Enemy goblin2("고블린2", 30);
        Enemy orc("오크", 50);

        std::cout << "\n현재 적 수: " << Enemy::getTotalCount() << std::endl;

        goblin1.takeDamage(50);
        orc.takeDamage(100);

        std::cout << "처치한 적: " << Enemy::getTotalKilled() << std::endl;
    }

    std::cout << "\n스코프 종료 후 적 수: " << Enemy::getTotalCount() << std::endl;

    std::cout << "\n=== 싱글톤 패턴 ===" << std::endl;

    // 어디서든 같은 인스턴스 접근
    GameManager::getInstance()->addScore(100);
    GameManager::getInstance()->addScore(50);

    std::cout << "최종 점수: " << GameManager::getInstance()->getScore() << std::endl;

    // 정리
    GameManager::destroyInstance();

    std::cout << "\n=== 정적 멤버의 용도 ===" << std::endl;
    std::cout << "- 모든 인스턴스 공유 데이터 (카운터 등)" << std::endl;
    std::cout << "- 유틸리티 함수 (인스턴스 불필요)" << std::endl;
    std::cout << "- 싱글톤 패턴" << std::endl;
    std::cout << "- 상수 정의" << std::endl;

    return 0;
}
