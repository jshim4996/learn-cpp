/**
 * Chapter 32 - 2D RPG 게임
 *
 * 전투 시스템
 *
 * 컴파일: g++ -std=c++17 Combat.cpp -o CombatTest
 */
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <memory>

// 전투 커맨드
enum class BattleCommand {
    Attack,
    Magic,
    Item,
    Defend,
    Flee
};

// 스킬 타입
enum class SkillType {
    Physical,
    Fire,
    Ice,
    Thunder,
    Heal,
    Buff,
    Debuff
};

// 스킬
struct Skill {
    std::string name;
    SkillType type;
    int mpCost;
    int power;
    std::string description;
};

// 전투 유닛 기본
class BattleUnit {
protected:
    std::string name;
    int hp, maxHP;
    int mp, maxMP;
    int attack, defense;
    int magic, magicDefense;
    int speed;
    bool defending = false;
    bool alive = true;

    std::vector<Skill> skills;

public:
    BattleUnit(const std::string& n, int hp, int mp, int atk, int def, int mag, int mdef, int spd)
        : name(n), hp(hp), maxHP(hp), mp(mp), maxMP(mp),
          attack(atk), defense(def), magic(mag), magicDefense(mdef), speed(spd) {}

    virtual ~BattleUnit() = default;

    // 물리 공격
    int physicalAttack() const {
        return attack + (rand() % 5 - 2);  // 약간의 랜덤성
    }

    // 데미지 받기
    void takeDamage(int damage, SkillType type = SkillType::Physical) {
        int actualDef = defending ? defense * 2 : defense;
        if (type != SkillType::Physical) {
            actualDef = defending ? magicDefense * 2 : magicDefense;
        }

        int actualDamage = std::max(1, damage - actualDef / 2);
        hp -= actualDamage;

        std::cout << name << "은(는) " << actualDamage << " 데미지를 받았다!" << std::endl;

        if (hp <= 0) {
            hp = 0;
            alive = false;
            std::cout << name << "은(는) 쓰러졌다!" << std::endl;
        }
    }

    // 회복
    void heal(int amount) {
        hp = std::min(maxHP, hp + amount);
        std::cout << name << "은(는) " << amount << " HP를 회복했다!" << std::endl;
    }

    // MP 회복
    void restoreMP(int amount) {
        mp = std::min(maxMP, mp + amount);
    }

    // 스킬 사용
    bool useSkill(int index, BattleUnit& target) {
        if (index < 0 || index >= static_cast<int>(skills.size())) return false;

        const Skill& skill = skills[index];

        if (mp < skill.mpCost) {
            std::cout << "MP가 부족하다!" << std::endl;
            return false;
        }

        mp -= skill.mpCost;
        std::cout << name << "의 " << skill.name << "!" << std::endl;

        if (skill.type == SkillType::Heal) {
            target.heal(skill.power + magic / 2);
        } else {
            int damage = skill.power + magic;
            target.takeDamage(damage, skill.type);
        }

        return true;
    }

    // 방어
    void defend() {
        defending = true;
        std::cout << name << "은(는) 방어 태세를 취했다!" << std::endl;
    }

    void resetDefend() {
        defending = false;
    }

    // 스킬 추가
    void addSkill(const Skill& skill) {
        skills.push_back(skill);
    }

    // 상태 출력
    void printStatus() const {
        std::cout << name << " - HP: " << hp << "/" << maxHP
                  << " MP: " << mp << "/" << maxMP << std::endl;
    }

    void printSkills() const {
        for (size_t i = 0; i < skills.size(); i++) {
            std::cout << "  " << (i + 1) << ". " << skills[i].name
                      << " (MP: " << skills[i].mpCost << ") - "
                      << skills[i].description << std::endl;
        }
    }

    // Getters
    const std::string& getName() const { return name; }
    int getHP() const { return hp; }
    int getMaxHP() const { return maxHP; }
    int getMP() const { return mp; }
    int getSpeed() const { return speed; }
    int getAttack() const { return attack; }
    bool isAlive() const { return alive; }
    const std::vector<Skill>& getSkills() const { return skills; }
};

// 플레이어
class BattlePlayer : public BattleUnit {
private:
    int level = 1;
    int exp = 0;
    int expToNext = 100;

public:
    BattlePlayer(const std::string& n)
        : BattleUnit(n, 100, 30, 15, 10, 12, 8, 10) {
        // 기본 스킬
        addSkill({"파이어볼", SkillType::Fire, 5, 20, "불꽃 공격"});
        addSkill({"힐", SkillType::Heal, 8, 30, "HP 회복"});
        addSkill({"아이스", SkillType::Ice, 7, 25, "얼음 공격"});
    }

    void gainExp(int amount) {
        exp += amount;
        std::cout << "경험치 +" << amount << std::endl;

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

        hp = maxHP;
        mp = maxMP;

        std::cout << "\n*** 레벨 업! Lv." << level << " ***" << std::endl;
    }

    int getLevel() const { return level; }
};

// 적
class BattleEnemy : public BattleUnit {
private:
    int expReward;
    int goldReward;
    std::vector<std::string> dropItems;

public:
    BattleEnemy(const std::string& n, int hp, int atk, int def, int spd, int exp, int gold)
        : BattleUnit(n, hp, 0, atk, def, 5, 5, spd), expReward(exp), goldReward(gold) {}

    // AI 행동
    BattleCommand decideAction() const {
        // 간단한 AI: 80% 공격, 20% 방어
        if (rand() % 100 < 80) {
            return BattleCommand::Attack;
        }
        return BattleCommand::Defend;
    }

    void addDropItem(const std::string& item) {
        dropItems.push_back(item);
    }

    int getExpReward() const { return expReward; }
    int getGoldReward() const { return goldReward; }

    std::string getRandomDrop() const {
        if (dropItems.empty()) return "";
        if (rand() % 100 < 30) {  // 30% 확률
            return dropItems[rand() % dropItems.size()];
        }
        return "";
    }
};

// 전투 시스템
class BattleSystem {
private:
    BattlePlayer* player;
    std::vector<std::unique_ptr<BattleEnemy>> enemies;
    int turn = 0;
    bool battleOver = false;
    bool playerVictory = false;

public:
    void startBattle(BattlePlayer* p, std::vector<std::unique_ptr<BattleEnemy>> e) {
        player = p;
        enemies = std::move(e);
        turn = 0;
        battleOver = false;
        playerVictory = false;

        std::cout << "\n========== 전투 시작! ==========" << std::endl;
        std::cout << "적이 나타났다!" << std::endl;
        for (const auto& enemy : enemies) {
            std::cout << "  " << enemy->getName() << std::endl;
        }
        std::cout << "================================" << std::endl;
    }

    void processTurn(BattleCommand playerCmd, int targetIndex = 0, int skillIndex = -1) {
        if (battleOver) return;

        turn++;
        std::cout << "\n=== Turn " << turn << " ===" << std::endl;

        // 방어 리셋
        player->resetDefend();
        for (auto& enemy : enemies) {
            enemy->resetDefend();
        }

        // 행동 순서 결정 (속도 기반)
        std::vector<std::pair<BattleUnit*, bool>> turnOrder;  // unit, isPlayer
        turnOrder.push_back({player, true});
        for (auto& enemy : enemies) {
            if (enemy->isAlive()) {
                turnOrder.push_back({enemy.get(), false});
            }
        }

        // 속도 순 정렬
        std::sort(turnOrder.begin(), turnOrder.end(),
            [](const auto& a, const auto& b) {
                return a.first->getSpeed() > b.first->getSpeed();
            });

        // 턴 실행
        for (const auto& [unit, isPlayer] : turnOrder) {
            if (!unit->isAlive()) continue;
            if (battleOver) break;

            if (isPlayer) {
                executePlayerAction(playerCmd, targetIndex, skillIndex);
            } else {
                executeEnemyAction(static_cast<BattleEnemy*>(unit));
            }

            checkBattleEnd();
        }

        // 상태 출력
        if (!battleOver) {
            printBattleStatus();
        }
    }

    bool isBattleOver() const { return battleOver; }
    bool isVictory() const { return playerVictory; }

    void printBattleStatus() const {
        std::cout << "\n--- 상태 ---" << std::endl;
        player->printStatus();
        for (const auto& enemy : enemies) {
            if (enemy->isAlive()) {
                enemy->printStatus();
            }
        }
    }

    void printBattleMenu() const {
        std::cout << "\n[행동 선택]" << std::endl;
        std::cout << "  1. 공격" << std::endl;
        std::cout << "  2. 마법" << std::endl;
        std::cout << "  3. 아이템" << std::endl;
        std::cout << "  4. 방어" << std::endl;
        std::cout << "  5. 도망" << std::endl;
    }

private:
    void executePlayerAction(BattleCommand cmd, int targetIndex, int skillIndex) {
        std::cout << "\n[" << player->getName() << "의 행동]" << std::endl;

        BattleEnemy* target = getAliveEnemy(targetIndex);

        switch (cmd) {
            case BattleCommand::Attack:
                if (target) {
                    std::cout << player->getName() << "의 공격!" << std::endl;
                    target->takeDamage(player->physicalAttack());
                }
                break;

            case BattleCommand::Magic:
                if (target && skillIndex >= 0) {
                    player->useSkill(skillIndex, *target);
                }
                break;

            case BattleCommand::Defend:
                player->defend();
                break;

            case BattleCommand::Flee:
                if (rand() % 100 < 50) {
                    std::cout << "도망쳤다!" << std::endl;
                    battleOver = true;
                } else {
                    std::cout << "도망칠 수 없다!" << std::endl;
                }
                break;

            default:
                break;
        }
    }

    void executeEnemyAction(BattleEnemy* enemy) {
        std::cout << "\n[" << enemy->getName() << "의 행동]" << std::endl;

        BattleCommand action = enemy->decideAction();

        switch (action) {
            case BattleCommand::Attack:
                std::cout << enemy->getName() << "의 공격!" << std::endl;
                player->takeDamage(enemy->physicalAttack());
                break;

            case BattleCommand::Defend:
                enemy->defend();
                break;

            default:
                break;
        }
    }

    BattleEnemy* getAliveEnemy(int preferredIndex) {
        if (preferredIndex >= 0 && preferredIndex < static_cast<int>(enemies.size())) {
            if (enemies[preferredIndex]->isAlive()) {
                return enemies[preferredIndex].get();
            }
        }

        for (auto& enemy : enemies) {
            if (enemy->isAlive()) return enemy.get();
        }
        return nullptr;
    }

    void checkBattleEnd() {
        // 플레이어 사망
        if (!player->isAlive()) {
            battleOver = true;
            playerVictory = false;
            std::cout << "\n패배..." << std::endl;
            return;
        }

        // 모든 적 처치
        bool allEnemiesDead = true;
        for (const auto& enemy : enemies) {
            if (enemy->isAlive()) {
                allEnemiesDead = false;
                break;
            }
        }

        if (allEnemiesDead) {
            battleOver = true;
            playerVictory = true;
            std::cout << "\n승리!" << std::endl;

            // 보상
            int totalExp = 0, totalGold = 0;
            for (const auto& enemy : enemies) {
                totalExp += enemy->getExpReward();
                totalGold += enemy->getGoldReward();
            }
            std::cout << "획득: " << totalGold << " Gold" << std::endl;
            player->gainExp(totalExp);
        }
    }
};

int main() {
    std::cout << "=== RPG Combat System Test ===" << std::endl;
    srand(time(nullptr));

    // 플레이어 생성
    BattlePlayer player("용사");
    player.printStatus();
    std::cout << "\n스킬 목록:" << std::endl;
    player.printSkills();

    // 전투 시스템
    BattleSystem battle;

    // 적 생성
    std::vector<std::unique_ptr<BattleEnemy>> enemies;
    auto goblin = std::make_unique<BattleEnemy>("고블린", 40, 10, 5, 8, 30, 20);
    goblin->addDropItem("포션");
    enemies.push_back(std::move(goblin));

    // 전투 시작
    battle.startBattle(&player, std::move(enemies));
    battle.printBattleStatus();
    battle.printBattleMenu();

    // 전투 시뮬레이션
    std::cout << "\n--- 전투 시뮬레이션 ---" << std::endl;

    // Turn 1: 공격
    std::cout << "\n[선택: 공격]" << std::endl;
    battle.processTurn(BattleCommand::Attack, 0);

    if (!battle.isBattleOver()) {
        // Turn 2: 마법
        std::cout << "\n[선택: 마법 - 파이어볼]" << std::endl;
        battle.processTurn(BattleCommand::Magic, 0, 0);
    }

    if (!battle.isBattleOver()) {
        // Turn 3: 공격
        std::cout << "\n[선택: 공격]" << std::endl;
        battle.processTurn(BattleCommand::Attack, 0);
    }

    // 전투 결과
    std::cout << "\n=== 전투 결과 ===" << std::endl;
    player.printStatus();

    return 0;
}
