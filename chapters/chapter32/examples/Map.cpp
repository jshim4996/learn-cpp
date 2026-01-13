/**
 * Chapter 32 - 2D RPG 게임
 *
 * 맵 시스템
 *
 * 컴파일: g++ -std=c++17 Map.cpp -o MapTest
 */
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>

// 타일 타입
enum class RPGTileType {
    Ground,     // 이동 가능
    Wall,       // 벽
    Water,      // 물 (일부 아이템으로 통과)
    Door,       // 문
    Stairs,     // 계단 (층 이동)
    Warp,       // 워프 포인트
    Event       // 이벤트 타일
};

// 이벤트 타입
enum class MapEventType {
    None,
    NPCTalk,      // NPC 대화
    Treasure,     // 보물 상자
    Battle,       // 전투 (고정 적)
    Shop,         // 상점 진입
    Inn,          // 여관 진입
    Warp,         // 맵 이동
    Cutscene      // 컷씬
};

// 맵 이벤트
struct MapEvent {
    MapEventType type = MapEventType::None;
    int x, y;
    std::string data;  // 이벤트 데이터 (NPC ID, 상자 내용 등)
    bool triggered = false;
    bool repeatable = true;

    MapEvent() = default;
    MapEvent(MapEventType t, int x, int y, const std::string& d, bool rep = true)
        : type(t), x(x), y(y), data(d), repeatable(rep) {}
};

// 워프 포인트
struct WarpPoint {
    int fromX, fromY;
    std::string targetMap;
    int toX, toY;
};

// 맵 클래스
class RPGMap {
private:
    std::string name;
    std::string displayName;
    std::string bgmName;

    int width, height;
    int tileSize = 32;
    std::vector<RPGTileType> tiles;

    // 이벤트
    std::vector<MapEvent> events;

    // 워프 포인트
    std::vector<WarpPoint> warps;

    // 랜덤 인카운터
    bool randomEncounters = false;
    int encounterRate = 10;  // 10%
    std::vector<std::string> encounterList;

public:
    RPGMap(const std::string& n, const std::string& display, int w, int h)
        : name(n), displayName(display), width(w), height(h),
          tiles(w * h, RPGTileType::Ground) {}

    // 타일 접근
    RPGTileType getTile(int x, int y) const {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            return tiles[y * width + x];
        }
        return RPGTileType::Wall;
    }

    void setTile(int x, int y, RPGTileType type) {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            tiles[y * width + x] = type;
        }
    }

    // 이동 가능 여부
    bool canWalk(int x, int y) const {
        RPGTileType tile = getTile(x, y);
        return tile == RPGTileType::Ground ||
               tile == RPGTileType::Door ||
               tile == RPGTileType::Stairs ||
               tile == RPGTileType::Warp ||
               tile == RPGTileType::Event;
    }

    // 이벤트 추가
    void addEvent(MapEventType type, int x, int y, const std::string& data, bool repeatable = true) {
        events.emplace_back(type, x, y, data, repeatable);
        setTile(x, y, RPGTileType::Event);
    }

    // 이벤트 확인
    MapEvent* getEventAt(int x, int y) {
        for (auto& event : events) {
            if (event.x == x && event.y == y) {
                if (!event.triggered || event.repeatable) {
                    return &event;
                }
            }
        }
        return nullptr;
    }

    // 워프 추가
    void addWarp(int fromX, int fromY, const std::string& target, int toX, int toY) {
        warps.push_back({fromX, fromY, target, toX, toY});
        setTile(fromX, fromY, RPGTileType::Warp);
    }

    // 워프 확인
    WarpPoint* getWarpAt(int x, int y) {
        for (auto& warp : warps) {
            if (warp.fromX == x && warp.fromY == y) {
                return &warp;
            }
        }
        return nullptr;
    }

    // 랜덤 인카운터 설정
    void setRandomEncounters(bool enabled, int rate, const std::vector<std::string>& enemies) {
        randomEncounters = enabled;
        encounterRate = rate;
        encounterList = enemies;
    }

    // 랜덤 인카운터 체크 (이동할 때마다)
    bool checkRandomEncounter() const {
        if (!randomEncounters) return false;
        return (rand() % 100) < encounterRate;
    }

    std::string getRandomEnemy() const {
        if (encounterList.empty()) return "";
        return encounterList[rand() % encounterList.size()];
    }

    // 맵 정보 출력
    void printInfo() const {
        std::cout << "=== " << displayName << " ===" << std::endl;
        std::cout << "Internal name: " << name << std::endl;
        std::cout << "Size: " << width << "x" << height << std::endl;
        std::cout << "Events: " << events.size() << std::endl;
        std::cout << "Warps: " << warps.size() << std::endl;
        std::cout << "Random battles: " << (randomEncounters ? "Yes" : "No") << std::endl;
    }

    // 맵 렌더링 (ASCII)
    void printMap() const {
        std::cout << "+" << std::string(width, '-') << "+" << std::endl;
        for (int y = 0; y < height; y++) {
            std::cout << "|";
            for (int x = 0; x < width; x++) {
                char c = '.';
                switch (getTile(x, y)) {
                    case RPGTileType::Ground: c = '.'; break;
                    case RPGTileType::Wall: c = '#'; break;
                    case RPGTileType::Water: c = '~'; break;
                    case RPGTileType::Door: c = 'D'; break;
                    case RPGTileType::Stairs: c = '>'; break;
                    case RPGTileType::Warp: c = 'W'; break;
                    case RPGTileType::Event: c = 'E'; break;
                }
                std::cout << c;
            }
            std::cout << "|" << std::endl;
        }
        std::cout << "+" << std::string(width, '-') << "+" << std::endl;
    }

    // Getters
    const std::string& getName() const { return name; }
    const std::string& getDisplayName() const { return displayName; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
};

// 맵 매니저
class MapManager {
private:
    std::unordered_map<std::string, std::unique_ptr<RPGMap>> maps;
    RPGMap* currentMap = nullptr;
    int playerX = 0, playerY = 0;

public:
    void addMap(std::unique_ptr<RPGMap> map) {
        std::string name = map->getName();
        maps[name] = std::move(map);
    }

    bool loadMap(const std::string& name, int startX, int startY) {
        if (maps.find(name) == maps.end()) {
            std::cout << "Map not found: " << name << std::endl;
            return false;
        }

        currentMap = maps[name].get();
        playerX = startX;
        playerY = startY;

        std::cout << "\n[" << currentMap->getDisplayName() << " 진입]" << std::endl;
        return true;
    }

    bool movePlayer(int dx, int dy) {
        if (!currentMap) return false;

        int newX = playerX + dx;
        int newY = playerY + dy;

        if (!currentMap->canWalk(newX, newY)) {
            std::cout << "이동할 수 없다!" << std::endl;
            return false;
        }

        playerX = newX;
        playerY = newY;

        // 워프 체크
        WarpPoint* warp = currentMap->getWarpAt(playerX, playerY);
        if (warp) {
            std::cout << warp->targetMap << "(으)로 이동!" << std::endl;
            loadMap(warp->targetMap, warp->toX, warp->toY);
            return true;
        }

        // 이벤트 체크
        MapEvent* event = currentMap->getEventAt(playerX, playerY);
        if (event) {
            triggerEvent(*event);
        }

        // 랜덤 인카운터 체크
        if (currentMap->checkRandomEncounter()) {
            std::cout << "\n[전투 발생!] " << currentMap->getRandomEnemy() << " 출현!" << std::endl;
        }

        return true;
    }

    void printCurrentPosition() const {
        if (currentMap) {
            std::cout << "현재 위치: " << currentMap->getDisplayName()
                      << " (" << playerX << ", " << playerY << ")" << std::endl;
        }
    }

    RPGMap* getCurrentMap() { return currentMap; }

private:
    void triggerEvent(MapEvent& event) {
        std::cout << "\n[이벤트 발생]" << std::endl;

        switch (event.type) {
            case MapEventType::NPCTalk:
                std::cout << "NPC와 대화: " << event.data << std::endl;
                break;
            case MapEventType::Treasure:
                std::cout << "보물 상자 발견! " << event.data << " 획득!" << std::endl;
                event.triggered = true;
                break;
            case MapEventType::Battle:
                std::cout << event.data << "와(과) 전투!" << std::endl;
                break;
            case MapEventType::Shop:
                std::cout << "상점 진입" << std::endl;
                break;
            case MapEventType::Inn:
                std::cout << "여관 진입" << std::endl;
                break;
            case MapEventType::Cutscene:
                std::cout << "컷씬 재생: " << event.data << std::endl;
                event.triggered = true;
                break;
            default:
                break;
        }
    }
};

int main() {
    std::cout << "=== RPG Map System Test ===" << std::endl;

    MapManager mapManager;

    // 마을 맵 생성
    auto village = std::make_unique<RPGMap>("village", "평화로운 마을", 15, 10);

    // 벽 배치
    for (int x = 0; x < 15; x++) {
        village->setTile(x, 0, RPGTileType::Wall);
        village->setTile(x, 9, RPGTileType::Wall);
    }
    for (int y = 0; y < 10; y++) {
        village->setTile(0, y, RPGTileType::Wall);
        village->setTile(14, y, RPGTileType::Wall);
    }

    // 건물 (상점, 여관)
    for (int x = 2; x < 6; x++) {
        village->setTile(x, 2, RPGTileType::Wall);
        village->setTile(x, 3, RPGTileType::Wall);
    }
    village->setTile(4, 3, RPGTileType::Door);

    for (int x = 9; x < 13; x++) {
        village->setTile(x, 2, RPGTileType::Wall);
        village->setTile(x, 3, RPGTileType::Wall);
    }
    village->setTile(11, 3, RPGTileType::Door);

    // 이벤트
    village->addEvent(MapEventType::Shop, 4, 3, "무기상점");
    village->addEvent(MapEventType::Inn, 11, 3, "여관");
    village->addEvent(MapEventType::NPCTalk, 7, 5, "촌장");
    village->addEvent(MapEventType::Treasure, 12, 7, "포션 x3", false);

    // 출구 (숲으로)
    village->addWarp(7, 0, "forest", 7, 14);

    village->printInfo();
    village->printMap();

    mapManager.addMap(std::move(village));

    // 숲 맵 생성
    auto forest = std::make_unique<RPGMap>("forest", "어두운 숲", 15, 15);
    forest->setRandomEncounters(true, 15, {"슬라임", "고블린", "늑대"});
    forest->addWarp(7, 14, "village", 7, 1);

    mapManager.addMap(std::move(forest));

    // 게임 시뮬레이션
    std::cout << "\n--- 게임 시뮬레이션 ---" << std::endl;

    mapManager.loadMap("village", 7, 5);
    mapManager.printCurrentPosition();

    // 이동
    std::cout << "\n위로 이동..." << std::endl;
    mapManager.movePlayer(0, -1);
    mapManager.printCurrentPosition();

    std::cout << "\n오른쪽으로 이동..." << std::endl;
    for (int i = 0; i < 5; i++) {
        mapManager.movePlayer(1, 0);
    }
    mapManager.printCurrentPosition();

    std::cout << "\n아래로 이동 (보물상자)..." << std::endl;
    mapManager.movePlayer(0, 1);
    mapManager.movePlayer(0, 1);
    mapManager.movePlayer(0, 1);
    mapManager.printCurrentPosition();

    std::cout << "\n=== 맵 시스템 기능 ===" << std::endl;
    std::cout << "- 타일 기반 이동" << std::endl;
    std::cout << "- 워프 포인트" << std::endl;
    std::cout << "- 이벤트 트리거" << std::endl;
    std::cout << "- 랜덤 인카운터" << std::endl;

    return 0;
}
