/**
 * Chapter 12 - map 컨테이너
 *
 * 컴파일: g++ -std=c++17 -o Map Map.cpp
 * 실행: ./Map
 */
#include <iostream>
#include <map>
#include <unordered_map>
#include <string>

int main() {
    std::cout << "=== std::map 기본 ===" << std::endl;

    // map 생성 (자동 정렬됨 - 키 기준)
    std::map<std::string, int> inventory;

    // 요소 추가
    inventory["Sword"] = 1;
    inventory["Potion"] = 5;
    inventory["Gold"] = 100;
    inventory.insert({"Shield", 1});
    inventory.insert(std::make_pair("Arrow", 50));

    // 요소 접근
    std::cout << "Potions: " << inventory["Potion"] << std::endl;
    std::cout << "Gold: " << inventory.at("Gold") << std::endl;

    // 존재하지 않는 키 접근 (주의!)
    // inventory["Unknown"]은 0으로 생성됨!

    // 존재 여부 확인
    if (inventory.find("Sword") != inventory.end()) {
        std::cout << "Has Sword!" << std::endl;
    }

    // C++20: contains()
    // if (inventory.contains("Sword")) { ... }

    // count() 사용 (0 또는 1)
    if (inventory.count("Shield") > 0) {
        std::cout << "Has Shield!" << std::endl;
    }

    std::cout << "\n=== map 순회 ===" << std::endl;

    std::cout << "Inventory (sorted by key):" << std::endl;
    for (const auto& [item, count] : inventory) {  // C++17 구조적 바인딩
        std::cout << "  " << item << ": " << count << std::endl;
    }

    // 기존 방식
    std::cout << "\nIterator style:" << std::endl;
    for (auto it = inventory.begin(); it != inventory.end(); ++it) {
        std::cout << "  " << it->first << ": " << it->second << std::endl;
    }

    std::cout << "\n=== map 수정 ===" << std::endl;

    // 값 수정
    inventory["Potion"] += 3;  // 5 -> 8
    std::cout << "Potions after adding: " << inventory["Potion"] << std::endl;

    // 요소 삭제
    inventory.erase("Arrow");
    std::cout << "Arrow removed. Size: " << inventory.size() << std::endl;

    std::cout << "\n=== std::unordered_map ===" << std::endl;

    // unordered_map (해시 테이블 - 더 빠른 접근)
    std::unordered_map<std::string, int> stats;

    stats["HP"] = 100;
    stats["MP"] = 50;
    stats["STR"] = 15;
    stats["DEX"] = 12;
    stats["INT"] = 8;

    std::cout << "Character stats:" << std::endl;
    for (const auto& [stat, value] : stats) {
        std::cout << "  " << stat << ": " << value << std::endl;
    }

    std::cout << "\n=== 게임에서 활용 ===" << std::endl;

    // 키 매핑
    std::map<int, std::string> keyBindings;
    keyBindings[32] = "Jump";     // Space
    keyBindings[65] = "Left";     // A
    keyBindings[68] = "Right";    // D
    keyBindings[87] = "Up";       // W
    keyBindings[83] = "Down";     // S

    std::cout << "Key bindings:" << std::endl;
    for (const auto& [keyCode, action] : keyBindings) {
        std::cout << "  Key " << keyCode << " -> " << action << std::endl;
    }

    // 스프라이트/텍스처 캐시
    std::unordered_map<std::string, int> textureCache;  // 텍스처 ID 캐시

    auto loadTexture = [&textureCache](const std::string& path) -> int {
        // 이미 로드되어 있으면 캐시에서 반환
        auto it = textureCache.find(path);
        if (it != textureCache.end()) {
            std::cout << "  Cache hit: " << path << std::endl;
            return it->second;
        }

        // 새로 로드 (시뮬레이션)
        int textureId = textureCache.size() + 1;
        textureCache[path] = textureId;
        std::cout << "  Loading: " << path << " -> ID " << textureId << std::endl;
        return textureId;
    };

    std::cout << "\nTexture loading:" << std::endl;
    loadTexture("player.png");
    loadTexture("enemy.png");
    loadTexture("player.png");  // 캐시 히트
    loadTexture("coin.png");

    // 게임 설정
    std::map<std::string, std::string> gameSettings;
    gameSettings["resolution"] = "1920x1080";
    gameSettings["fullscreen"] = "true";
    gameSettings["volume"] = "80";
    gameSettings["difficulty"] = "normal";

    std::cout << "\nGame settings:" << std::endl;
    for (const auto& [key, value] : gameSettings) {
        std::cout << "  " << key << " = " << value << std::endl;
    }

    // 레벨 데이터
    std::map<int, std::string> levels;
    levels[1] = "Tutorial";
    levels[2] = "Forest";
    levels[3] = "Cave";
    levels[4] = "Castle";
    levels[5] = "Boss";

    int currentLevel = 3;
    std::cout << "\nCurrent level: " << levels[currentLevel] << std::endl;

    // 다음 레벨 찾기
    auto nextLevel = levels.find(currentLevel + 1);
    if (nextLevel != levels.end()) {
        std::cout << "Next level: " << nextLevel->second << std::endl;
    }

    // 아이템 데이터베이스
    struct ItemData {
        std::string name;
        int price;
        std::string type;
    };

    std::unordered_map<int, ItemData> itemDB;
    itemDB[1001] = {"Iron Sword", 100, "weapon"};
    itemDB[1002] = {"Steel Sword", 250, "weapon"};
    itemDB[2001] = {"Health Potion", 50, "consumable"};
    itemDB[2002] = {"Mana Potion", 50, "consumable"};
    itemDB[3001] = {"Leather Armor", 150, "armor"};

    std::cout << "\nItem Database:" << std::endl;
    for (const auto& [id, item] : itemDB) {
        std::cout << "  [" << id << "] " << item.name
                  << " (" << item.type << ") - " << item.price << "G" << std::endl;
    }

    return 0;
}
