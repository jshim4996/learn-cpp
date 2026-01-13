/**
 * Chapter 32 - 2D RPG 게임
 *
 * 인벤토리 시스템
 *
 * 컴파일: g++ -std=c++17 Inventory.cpp -o InventoryTest
 */
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <algorithm>

// 아이템 타입
enum class ItemType {
    Consumable,   // 소비 아이템 (포션 등)
    Equipment,    // 장비
    KeyItem,      // 중요 아이템
    Material,     // 재료
    Quest         // 퀘스트 아이템
};

// 장비 슬롯
enum class EquipSlot {
    None,
    Weapon,
    Head,
    Body,
    Accessory
};

// 아이템 기본 클래스
class Item {
protected:
    std::string id;
    std::string name;
    std::string description;
    ItemType type;
    int maxStack;
    int sellPrice;
    int buyPrice;

public:
    Item(const std::string& id, const std::string& name, const std::string& desc,
         ItemType type, int maxStack = 99, int buy = 0, int sell = 0)
        : id(id), name(name), description(desc), type(type),
          maxStack(maxStack), buyPrice(buy), sellPrice(sell) {}

    virtual ~Item() = default;

    // Getters
    const std::string& getID() const { return id; }
    const std::string& getName() const { return name; }
    const std::string& getDescription() const { return description; }
    ItemType getType() const { return type; }
    int getMaxStack() const { return maxStack; }
    int getBuyPrice() const { return buyPrice; }
    int getSellPrice() const { return sellPrice; }

    virtual void printInfo() const {
        std::cout << "[" << name << "]" << std::endl;
        std::cout << "  " << description << std::endl;
    }
};

// 소비 아이템
class ConsumableItem : public Item {
private:
    int hpRestore = 0;
    int mpRestore = 0;
    std::string effect;

public:
    ConsumableItem(const std::string& id, const std::string& name, const std::string& desc,
                   int hp, int mp, int buy, int sell)
        : Item(id, name, desc, ItemType::Consumable, 99, buy, sell),
          hpRestore(hp), mpRestore(mp) {}

    int getHPRestore() const { return hpRestore; }
    int getMPRestore() const { return mpRestore; }

    void printInfo() const override {
        Item::printInfo();
        if (hpRestore > 0) std::cout << "  HP +" << hpRestore << std::endl;
        if (mpRestore > 0) std::cout << "  MP +" << mpRestore << std::endl;
    }
};

// 장비 아이템
class EquipmentItem : public Item {
private:
    EquipSlot slot;
    int attackBonus = 0;
    int defenseBonus = 0;
    int magicBonus = 0;
    int speedBonus = 0;
    int hpBonus = 0;

public:
    EquipmentItem(const std::string& id, const std::string& name, const std::string& desc,
                  EquipSlot slot, int buy, int sell)
        : Item(id, name, desc, ItemType::Equipment, 1, buy, sell), slot(slot) {}

    void setStats(int atk, int def, int mag, int spd, int hp) {
        attackBonus = atk;
        defenseBonus = def;
        magicBonus = mag;
        speedBonus = spd;
        hpBonus = hp;
    }

    EquipSlot getSlot() const { return slot; }
    int getAttackBonus() const { return attackBonus; }
    int getDefenseBonus() const { return defenseBonus; }
    int getMagicBonus() const { return magicBonus; }
    int getSpeedBonus() const { return speedBonus; }
    int getHPBonus() const { return hpBonus; }

    void printInfo() const override {
        Item::printInfo();
        std::string slotName;
        switch (slot) {
            case EquipSlot::Weapon: slotName = "무기"; break;
            case EquipSlot::Head: slotName = "머리"; break;
            case EquipSlot::Body: slotName = "몸통"; break;
            case EquipSlot::Accessory: slotName = "악세서리"; break;
            default: slotName = "기타"; break;
        }
        std::cout << "  [" << slotName << "]" << std::endl;
        if (attackBonus != 0) std::cout << "  ATK +" << attackBonus << std::endl;
        if (defenseBonus != 0) std::cout << "  DEF +" << defenseBonus << std::endl;
        if (magicBonus != 0) std::cout << "  MAG +" << magicBonus << std::endl;
        if (speedBonus != 0) std::cout << "  SPD +" << speedBonus << std::endl;
        if (hpBonus != 0) std::cout << "  HP +" << hpBonus << std::endl;
    }
};

// 인벤토리 슬롯
struct InventorySlot {
    std::shared_ptr<Item> item;
    int count = 0;

    bool isEmpty() const { return item == nullptr || count <= 0; }
};

// 인벤토리 시스템
class Inventory {
private:
    std::vector<InventorySlot> slots;
    int maxSlots;
    int gold = 0;

    // 장착 장비
    std::unordered_map<EquipSlot, std::shared_ptr<EquipmentItem>> equipment;

public:
    explicit Inventory(int size = 20) : maxSlots(size) {
        slots.resize(size);
    }

    // 아이템 추가
    bool addItem(std::shared_ptr<Item> item, int count = 1) {
        if (!item) return false;

        // 스택 가능한 아이템인지 확인
        if (item->getMaxStack() > 1) {
            // 기존 슬롯에 추가 시도
            for (auto& slot : slots) {
                if (!slot.isEmpty() && slot.item->getID() == item->getID()) {
                    int canAdd = item->getMaxStack() - slot.count;
                    if (canAdd > 0) {
                        int toAdd = std::min(canAdd, count);
                        slot.count += toAdd;
                        count -= toAdd;

                        if (count <= 0) {
                            std::cout << item->getName() << " 획득!" << std::endl;
                            return true;
                        }
                    }
                }
            }
        }

        // 빈 슬롯에 추가
        for (auto& slot : slots) {
            if (slot.isEmpty()) {
                slot.item = item;
                slot.count = std::min(count, item->getMaxStack());
                count -= slot.count;

                std::cout << item->getName() << " 획득!" << std::endl;

                if (count <= 0) return true;
            }
        }

        if (count > 0) {
            std::cout << "인벤토리가 가득 찼다!" << std::endl;
            return false;
        }

        return true;
    }

    // 아이템 제거
    bool removeItem(const std::string& itemId, int count = 1) {
        for (auto& slot : slots) {
            if (!slot.isEmpty() && slot.item->getID() == itemId) {
                if (slot.count >= count) {
                    slot.count -= count;
                    if (slot.count <= 0) {
                        slot.item = nullptr;
                    }
                    return true;
                }
            }
        }
        return false;
    }

    // 아이템 사용
    bool useItem(int slotIndex, int& playerHP, int& playerMP, int maxHP, int maxMP) {
        if (slotIndex < 0 || slotIndex >= static_cast<int>(slots.size())) return false;

        InventorySlot& slot = slots[slotIndex];
        if (slot.isEmpty()) return false;

        if (slot.item->getType() != ItemType::Consumable) {
            std::cout << "사용할 수 없는 아이템이다." << std::endl;
            return false;
        }

        auto consumable = std::dynamic_pointer_cast<ConsumableItem>(slot.item);
        if (!consumable) return false;

        std::cout << consumable->getName() << "을(를) 사용했다!" << std::endl;

        if (consumable->getHPRestore() > 0) {
            int restore = consumable->getHPRestore();
            playerHP = std::min(maxHP, playerHP + restore);
            std::cout << "HP +" << restore << " (현재: " << playerHP << ")" << std::endl;
        }

        if (consumable->getMPRestore() > 0) {
            int restore = consumable->getMPRestore();
            playerMP = std::min(maxMP, playerMP + restore);
            std::cout << "MP +" << restore << " (현재: " << playerMP << ")" << std::endl;
        }

        slot.count--;
        if (slot.count <= 0) {
            slot.item = nullptr;
        }

        return true;
    }

    // 장비 장착
    bool equip(int slotIndex) {
        if (slotIndex < 0 || slotIndex >= static_cast<int>(slots.size())) return false;

        InventorySlot& slot = slots[slotIndex];
        if (slot.isEmpty()) return false;

        if (slot.item->getType() != ItemType::Equipment) {
            std::cout << "장착할 수 없는 아이템이다." << std::endl;
            return false;
        }

        auto equip = std::dynamic_pointer_cast<EquipmentItem>(slot.item);
        if (!equip) return false;

        EquipSlot equipSlot = equip->getSlot();

        // 기존 장비 해제
        if (equipment.count(equipSlot) && equipment[equipSlot]) {
            std::cout << equipment[equipSlot]->getName() << " 해제" << std::endl;
            addItem(equipment[equipSlot]);
        }

        // 새 장비 장착
        equipment[equipSlot] = equip;
        slot.item = nullptr;
        slot.count = 0;

        std::cout << equip->getName() << " 장착!" << std::endl;
        return true;
    }

    // 장비 해제
    bool unequip(EquipSlot slot) {
        if (!equipment.count(slot) || !equipment[slot]) {
            std::cout << "장착된 장비가 없다." << std::endl;
            return false;
        }

        std::cout << equipment[slot]->getName() << " 해제" << std::endl;
        addItem(equipment[slot]);
        equipment[slot] = nullptr;
        return true;
    }

    // 아이템 개수 확인
    int getItemCount(const std::string& itemId) const {
        int total = 0;
        for (const auto& slot : slots) {
            if (!slot.isEmpty() && slot.item->getID() == itemId) {
                total += slot.count;
            }
        }
        return total;
    }

    // 아이템 소유 여부
    bool hasItem(const std::string& itemId, int count = 1) const {
        return getItemCount(itemId) >= count;
    }

    // 골드
    void addGold(int amount) {
        gold += amount;
        std::cout << "+" << amount << " Gold (현재: " << gold << ")" << std::endl;
    }

    bool spendGold(int amount) {
        if (gold >= amount) {
            gold -= amount;
            std::cout << "-" << amount << " Gold (현재: " << gold << ")" << std::endl;
            return true;
        }
        std::cout << "골드가 부족하다!" << std::endl;
        return false;
    }

    int getGold() const { return gold; }

    // 장비 스탯 계산
    int getTotalAttackBonus() const {
        int total = 0;
        for (const auto& [slot, item] : equipment) {
            if (item) total += item->getAttackBonus();
        }
        return total;
    }

    int getTotalDefenseBonus() const {
        int total = 0;
        for (const auto& [slot, item] : equipment) {
            if (item) total += item->getDefenseBonus();
        }
        return total;
    }

    // 인벤토리 출력
    void print() const {
        std::cout << "\n=== 인벤토리 (" << getUsedSlots() << "/" << maxSlots << ") ===" << std::endl;
        std::cout << "Gold: " << gold << std::endl;

        std::cout << "\n[소지품]" << std::endl;
        int index = 0;
        for (const auto& slot : slots) {
            if (!slot.isEmpty()) {
                std::cout << "  " << index << ". " << slot.item->getName();
                if (slot.count > 1) {
                    std::cout << " x" << slot.count;
                }
                std::cout << std::endl;
            }
            index++;
        }

        std::cout << "\n[장비]" << std::endl;
        printEquipSlot(EquipSlot::Weapon, "무기");
        printEquipSlot(EquipSlot::Head, "머리");
        printEquipSlot(EquipSlot::Body, "몸통");
        printEquipSlot(EquipSlot::Accessory, "악세서리");

        std::cout << "\n[장비 보너스]" << std::endl;
        std::cout << "  ATK +" << getTotalAttackBonus() << std::endl;
        std::cout << "  DEF +" << getTotalDefenseBonus() << std::endl;
    }

    int getUsedSlots() const {
        int count = 0;
        for (const auto& slot : slots) {
            if (!slot.isEmpty()) count++;
        }
        return count;
    }

private:
    void printEquipSlot(EquipSlot slot, const std::string& name) const {
        std::cout << "  " << name << ": ";
        if (equipment.count(slot) && equipment.at(slot)) {
            std::cout << equipment.at(slot)->getName();
        } else {
            std::cout << "(비어있음)";
        }
        std::cout << std::endl;
    }
};

// 아이템 데이터베이스
class ItemDatabase {
private:
    std::unordered_map<std::string, std::shared_ptr<Item>> items;

public:
    void registerItem(std::shared_ptr<Item> item) {
        items[item->getID()] = item;
    }

    std::shared_ptr<Item> getItem(const std::string& id) const {
        if (items.count(id)) {
            return items.at(id);
        }
        return nullptr;
    }

    void printAll() const {
        std::cout << "\n=== 아이템 목록 ===" << std::endl;
        for (const auto& [id, item] : items) {
            item->printInfo();
            std::cout << std::endl;
        }
    }
};

int main() {
    std::cout << "=== RPG Inventory System Test ===" << std::endl;

    // 아이템 데이터베이스 초기화
    ItemDatabase db;

    // 소비 아이템 등록
    auto potion = std::make_shared<ConsumableItem>(
        "potion", "포션", "HP를 30 회복한다.", 30, 0, 50, 25);
    db.registerItem(potion);

    auto manaPotion = std::make_shared<ConsumableItem>(
        "mana_potion", "마나포션", "MP를 20 회복한다.", 0, 20, 80, 40);
    db.registerItem(manaPotion);

    auto elixir = std::make_shared<ConsumableItem>(
        "elixir", "엘릭서", "HP와 MP를 완전 회복한다.", 999, 999, 500, 250);
    db.registerItem(elixir);

    // 장비 아이템 등록
    auto ironSword = std::make_shared<EquipmentItem>(
        "iron_sword", "철검", "단단한 철로 만든 검.", EquipSlot::Weapon, 300, 150);
    ironSword->setStats(10, 0, 0, 0, 0);
    db.registerItem(ironSword);

    auto steelSword = std::make_shared<EquipmentItem>(
        "steel_sword", "강철검", "강철로 만든 날카로운 검.", EquipSlot::Weapon, 800, 400);
    steelSword->setStats(20, 0, 2, 0, 0);
    db.registerItem(steelSword);

    auto leatherArmor = std::make_shared<EquipmentItem>(
        "leather_armor", "가죽 갑옷", "가죽으로 만든 가벼운 갑옷.", EquipSlot::Body, 200, 100);
    leatherArmor->setStats(0, 5, 0, 0, 10);
    db.registerItem(leatherArmor);

    auto ironHelm = std::make_shared<EquipmentItem>(
        "iron_helm", "철 투구", "철로 만든 투구.", EquipSlot::Head, 150, 75);
    ironHelm->setStats(0, 3, 0, 0, 5);
    db.registerItem(ironHelm);

    // 인벤토리 테스트
    Inventory inventory(20);
    inventory.addGold(500);

    std::cout << "\n--- 아이템 획득 ---" << std::endl;
    inventory.addItem(db.getItem("potion"), 5);
    inventory.addItem(db.getItem("mana_potion"), 3);
    inventory.addItem(db.getItem("iron_sword"));
    inventory.addItem(db.getItem("leather_armor"));
    inventory.addItem(db.getItem("iron_helm"));

    inventory.print();

    // 장비 장착
    std::cout << "\n--- 장비 장착 ---" << std::endl;
    inventory.equip(2);  // 철검
    inventory.equip(3);  // 가죽 갑옷
    inventory.equip(4);  // 철 투구

    inventory.print();

    // 아이템 사용
    std::cout << "\n--- 아이템 사용 ---" << std::endl;
    int playerHP = 50, playerMP = 10;
    int maxHP = 100, maxMP = 30;
    std::cout << "현재 HP: " << playerHP << "/" << maxHP
              << ", MP: " << playerMP << "/" << maxMP << std::endl;

    inventory.useItem(0, playerHP, playerMP, maxHP, maxMP);  // 포션 사용

    std::cout << "\n--- 아이템 확인 ---" << std::endl;
    std::cout << "포션 보유: " << inventory.getItemCount("potion") << "개" << std::endl;
    std::cout << "마나포션 보유 여부: " << (inventory.hasItem("mana_potion") ? "Yes" : "No") << std::endl;

    // 장비 교체
    std::cout << "\n--- 장비 교체 ---" << std::endl;
    inventory.addItem(db.getItem("steel_sword"));
    inventory.equip(0);  // 강철검으로 교체

    inventory.print();

    // 골드 사용
    std::cout << "\n--- 상점 구매 ---" << std::endl;
    if (inventory.spendGold(80)) {
        inventory.addItem(db.getItem("mana_potion"), 1);
    }

    std::cout << "\n=== 인벤토리 시스템 기능 ===" << std::endl;
    std::cout << "- 아이템 스택" << std::endl;
    std::cout << "- 장비 장착/해제" << std::endl;
    std::cout << "- 소비 아이템 사용" << std::endl;
    std::cout << "- 골드 관리" << std::endl;
    std::cout << "- 장비 스탯 보너스" << std::endl;

    return 0;
}
