/**
 * Chapter 29 - 아이템 클래스
 *
 * 수집 아이템 및 파워업 시스템
 *
 * 컴파일: g++ -std=c++17 Item.cpp -o Item
 */
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <cmath>
#include <functional>

// 아이템 종류
enum class ItemType {
    Coin,
    Gem,
    Heart,
    PowerUp,
    Key,
    Chest,
    Weapon
};

std::string itemTypeToString(ItemType type) {
    switch (type) {
        case ItemType::Coin: return "Coin";
        case ItemType::Gem: return "Gem";
        case ItemType::Heart: return "Heart";
        case ItemType::PowerUp: return "PowerUp";
        case ItemType::Key: return "Key";
        case ItemType::Chest: return "Chest";
        case ItemType::Weapon: return "Weapon";
    }
    return "Unknown";
}

// 플레이어 참조 (간단한 구조체)
struct PlayerRef {
    float x, y;
    float width = 32, height = 48;
    int& coins;
    int& hp;
    int& maxHP;
    int& attack;

    bool hasKey = false;
};

// 아이템 기본 클래스
class Item {
protected:
    float x, y;
    float width = 16, height = 16;
    ItemType type;
    bool collected = false;
    bool active = true;

    // 애니메이션
    float bobOffset = 0;
    float bobSpeed = 3.0f;
    float bobAmount = 4.0f;
    float baseY;

    // 자석 효과
    bool magnetized = false;
    float magnetSpeed = 300.0f;

public:
    Item(ItemType t, float x, float y)
        : x(x), y(y), baseY(y), type(t) {}

    virtual ~Item() = default;

    // 수집 시 효과 (서브클래스에서 구현)
    virtual void onCollect(PlayerRef& player) = 0;

    // 수집 메시지
    virtual std::string getCollectMessage() const = 0;

    // 업데이트
    virtual void update(float deltaTime) {
        if (!active) return;

        // 둥실둥실 애니메이션
        bobOffset += bobSpeed * deltaTime;
        y = baseY + std::sin(bobOffset) * bobAmount;
    }

    // 자석 효과로 플레이어에게 끌려감
    void magnetTo(float targetX, float targetY, float deltaTime) {
        if (!magnetized) {
            magnetized = true;
        }

        float dx = targetX - x;
        float dy = targetY - y;
        float dist = std::sqrt(dx * dx + dy * dy);

        if (dist > 5) {
            x += (dx / dist) * magnetSpeed * deltaTime;
            y += (dy / dist) * magnetSpeed * deltaTime;
        }
    }

    // 충돌 체크
    bool checkCollision(float px, float py, float pw, float ph) const {
        return !(x + width < px || px + pw < x ||
                 y + height < py || py + ph < y);
    }

    // Getters
    float getX() const { return x; }
    float getY() const { return y; }
    ItemType getType() const { return type; }
    bool isCollected() const { return collected; }
    bool isActive() const { return active; }

    void setCollected() {
        collected = true;
        active = false;
    }
};

// 코인
class CoinItem : public Item {
private:
    int value;

public:
    CoinItem(float x, float y, int val = 1)
        : Item(ItemType::Coin, x, y), value(val) {}

    void onCollect(PlayerRef& player) override {
        player.coins += value;
    }

    std::string getCollectMessage() const override {
        return "+" + std::to_string(value) + " Coin";
    }
};

// 보석 (고가치 코인)
class GemItem : public Item {
private:
    int value;
    std::string color;

public:
    GemItem(float x, float y, const std::string& c, int val)
        : Item(ItemType::Gem, x, y), value(val), color(c) {
        width = height = 24;
    }

    void onCollect(PlayerRef& player) override {
        player.coins += value;
    }

    std::string getCollectMessage() const override {
        return color + " Gem +" + std::to_string(value);
    }
};

// 체력 회복
class HeartItem : public Item {
private:
    int healAmount;

public:
    HeartItem(float x, float y, int heal = 20)
        : Item(ItemType::Heart, x, y), healAmount(heal) {
        width = height = 20;
    }

    void onCollect(PlayerRef& player) override {
        player.hp = std::min(player.maxHP, player.hp + healAmount);
    }

    std::string getCollectMessage() const override {
        return "+" + std::to_string(healAmount) + " HP";
    }
};

// 파워업 기본 클래스
class PowerUpItem : public Item {
protected:
    float duration;
    std::string effectName;

public:
    PowerUpItem(float x, float y, const std::string& name, float dur)
        : Item(ItemType::PowerUp, x, y), duration(dur), effectName(name) {
        width = height = 24;
    }

    float getDuration() const { return duration; }
    const std::string& getEffectName() const { return effectName; }
};

// 공격력 증가 파워업
class AttackBoostItem : public PowerUpItem {
private:
    int boostAmount;

public:
    AttackBoostItem(float x, float y, int boost = 5, float dur = 10.0f)
        : PowerUpItem(x, y, "Attack Boost", dur), boostAmount(boost) {}

    void onCollect(PlayerRef& player) override {
        player.attack += boostAmount;
        // 실제로는 타이머 후 복구
    }

    std::string getCollectMessage() const override {
        return effectName + " +" + std::to_string(boostAmount) + " for " + std::to_string(duration) + "s";
    }
};

// 스피드 부스트
class SpeedBoostItem : public PowerUpItem {
private:
    float multiplier;

public:
    SpeedBoostItem(float x, float y, float mult = 1.5f, float dur = 8.0f)
        : PowerUpItem(x, y, "Speed Boost", dur), multiplier(mult) {}

    void onCollect(PlayerRef& player) override {
        // 실제로는 플레이어 속도 증가
    }

    std::string getCollectMessage() const override {
        return effectName + " x" + std::to_string(multiplier);
    }
};

// 열쇠
class KeyItem : public Item {
private:
    std::string keyColor;

public:
    KeyItem(float x, float y, const std::string& color = "Gold")
        : Item(ItemType::Key, x, y), keyColor(color) {
        width = 12;
        height = 24;
    }

    void onCollect(PlayerRef& player) override {
        player.hasKey = true;
    }

    std::string getCollectMessage() const override {
        return keyColor + " Key obtained!";
    }
};

// 보물 상자
class ChestItem : public Item {
private:
    bool opened = false;
    bool requiresKey;
    std::vector<std::unique_ptr<Item>> contents;

public:
    ChestItem(float x, float y, bool needsKey = true)
        : Item(ItemType::Chest, x, y), requiresKey(needsKey) {
        width = height = 32;
        bobAmount = 0;  // 상자는 움직이지 않음
    }

    void addContent(std::unique_ptr<Item> item) {
        contents.push_back(std::move(item));
    }

    void onCollect(PlayerRef& player) override {
        if (requiresKey && !player.hasKey) {
            std::cout << "  Need a key to open this chest!" << std::endl;
            return;
        }

        if (!opened) {
            opened = true;
            if (requiresKey) {
                player.hasKey = false;  // 열쇠 소모
            }

            std::cout << "  Chest opened! Contents:" << std::endl;
            for (auto& item : contents) {
                std::cout << "    - " << item->getCollectMessage() << std::endl;
                item->onCollect(player);
            }
            setCollected();
        }
    }

    std::string getCollectMessage() const override {
        return opened ? "Empty Chest" : (requiresKey ? "Locked Chest" : "Chest");
    }
};

// 무기 아이템
class WeaponItem : public Item {
private:
    std::string weaponName;
    int attackBonus;
    std::string description;

public:
    WeaponItem(float x, float y, const std::string& name, int bonus, const std::string& desc)
        : Item(ItemType::Weapon, x, y), weaponName(name), attackBonus(bonus), description(desc) {
        width = height = 28;
    }

    void onCollect(PlayerRef& player) override {
        player.attack += attackBonus;
        std::cout << "  Equipped: " << weaponName << std::endl;
        std::cout << "  " << description << std::endl;
    }

    std::string getCollectMessage() const override {
        return weaponName + " (ATK +" + std::to_string(attackBonus) + ")";
    }
};

// 아이템 매니저
class ItemManager {
private:
    std::vector<std::unique_ptr<Item>> items;
    float magnetRange = 50.0f;

public:
    void addItem(std::unique_ptr<Item> item) {
        items.push_back(std::move(item));
    }

    void update(float deltaTime, PlayerRef& player) {
        float playerCenterX = player.x + player.width / 2;
        float playerCenterY = player.y + player.height / 2;

        for (auto& item : items) {
            if (!item->isActive()) continue;

            item->update(deltaTime);

            // 자석 효과 (가까운 코인)
            if (item->getType() == ItemType::Coin || item->getType() == ItemType::Gem) {
                float dx = playerCenterX - item->getX();
                float dy = playerCenterY - item->getY();
                float dist = std::sqrt(dx * dx + dy * dy);

                if (dist < magnetRange) {
                    item->magnetTo(playerCenterX, playerCenterY, deltaTime);
                }
            }

            // 충돌 체크
            if (item->checkCollision(player.x, player.y, player.width, player.height)) {
                std::cout << "Collected: " << item->getCollectMessage() << std::endl;
                item->onCollect(player);
                item->setCollected();
            }
        }

        // 수집된 아이템 제거
        items.erase(
            std::remove_if(items.begin(), items.end(),
                [](const auto& item) { return item->isCollected(); }),
            items.end()
        );
    }

    size_t getItemCount() const { return items.size(); }
};

int main() {
    std::cout << "=== 아이템 클래스 ===" << std::endl;

    // 플레이어 상태
    int coins = 0, hp = 80, maxHP = 100, attack = 10;
    PlayerRef player{100, 300, 32, 48, coins, hp, maxHP, attack};

    ItemManager itemManager;

    // 아이템 생성
    std::cout << "\n--- 아이템 생성 ---" << std::endl;

    itemManager.addItem(std::make_unique<CoinItem>(150, 300, 1));
    itemManager.addItem(std::make_unique<CoinItem>(170, 300, 5));
    itemManager.addItem(std::make_unique<GemItem>(200, 300, "Ruby", 50));
    itemManager.addItem(std::make_unique<HeartItem>(250, 300, 20));
    itemManager.addItem(std::make_unique<AttackBoostItem>(300, 300));
    itemManager.addItem(std::make_unique<KeyItem>(350, 300, "Gold"));

    // 보물 상자 (내용물 포함)
    auto chest = std::make_unique<ChestItem>(400, 300, true);
    chest->addContent(std::make_unique<GemItem>(0, 0, "Diamond", 100));
    chest->addContent(std::make_unique<WeaponItem>(0, 0, "Fire Sword", 15, "Burns enemies on hit"));
    itemManager.addItem(std::move(chest));

    std::cout << "Total items: " << itemManager.getItemCount() << std::endl;

    // 플레이어 이동 및 수집 시뮬레이션
    std::cout << "\n--- 아이템 수집 ---" << std::endl;
    std::cout << "Initial - Coins: " << coins << ", HP: " << hp << ", ATK: " << attack << std::endl;

    float dt = 0.05f;

    // 플레이어가 아이템들을 지나가며 수집
    for (int step = 0; step < 20; step++) {
        player.x += 15;  // 오른쪽으로 이동
        itemManager.update(dt, player);
    }

    std::cout << "\nAfter collection - Coins: " << coins << ", HP: " << hp << ", ATK: " << attack << std::endl;
    std::cout << "Has key: " << (player.hasKey ? "Yes" : "No") << std::endl;

    // 상자 열기 시도
    std::cout << "\n--- 상자 열기 ---" << std::endl;
    player.x = 395;  // 상자 근처
    itemManager.update(dt, player);

    std::cout << "\nFinal - Coins: " << coins << ", HP: " << hp << ", ATK: " << attack << std::endl;
    std::cout << "Remaining items: " << itemManager.getItemCount() << std::endl;

    std::cout << "\n=== 아이템 시스템 팁 ===" << std::endl;
    std::cout << "- 자석 효과로 수집 편의성" << std::endl;
    std::cout << "- 애니메이션으로 눈에 띄게" << std::endl;
    std::cout << "- 수집 효과음/파티클" << std::endl;
    std::cout << "- 드롭 테이블로 랜덤 드롭" << std::endl;

    return 0;
}
