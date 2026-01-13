/**
 * Chapter 31 - 횡스크롤 액션 게임
 *
 * 스테이지 구현
 *
 * 컴파일: g++ -std=c++17 Stage.cpp -o StageTest
 */
#include <iostream>
#include <string>
#include <vector>
#include <memory>

// 타일 타입
enum class TileType {
    Empty, Solid, Platform, Spike, Checkpoint, Goal
};

// 적 스폰 포인트
struct SpawnPoint {
    float x, y;
    std::string enemyType;
    bool spawned = false;
};

// 스테이지 클래스
class Stage {
private:
    int stageNumber;
    std::string name;
    std::string bgmName;

    // 맵 데이터
    int width, height;
    int tileSize = 32;
    std::vector<TileType> tiles;

    // 스폰 포인트
    std::vector<SpawnPoint> spawnPoints;

    // 체크포인트
    float lastCheckpointX = 0, lastCheckpointY = 0;
    bool checkpointActivated = false;

    // 카메라 경계
    float cameraMinX = 0, cameraMaxX = 0;
    float cameraMinY = 0, cameraMaxY = 0;

    // 배경 레이어
    struct BgLayer {
        std::string texture;
        float parallaxX, parallaxY;
    };
    std::vector<BgLayer> bgLayers;

public:
    Stage(int num, const std::string& n, int w, int h)
        : stageNumber(num), name(n), width(w), height(h),
          tiles(w * h, TileType::Empty) {
        cameraMaxX = static_cast<float>(w * tileSize - 800);  // 화면 너비 800 가정
        cameraMaxY = static_cast<float>(h * tileSize - 600);
    }

    // 맵 로드 (예시)
    void loadFromData(const std::vector<std::vector<int>>& data) {
        for (int y = 0; y < height && y < static_cast<int>(data.size()); y++) {
            for (int x = 0; x < width && x < static_cast<int>(data[y].size()); x++) {
                tiles[y * width + x] = static_cast<TileType>(data[y][x]);
            }
        }
        std::cout << "Stage " << stageNumber << " loaded: " << name << std::endl;
        std::cout << "  Size: " << width << "x" << height << " tiles" << std::endl;
    }

    // 적 스폰 포인트 추가
    void addSpawnPoint(float x, float y, const std::string& type) {
        spawnPoints.push_back({x, y, type, false});
    }

    // 배경 레이어 추가
    void addBgLayer(const std::string& tex, float px, float py) {
        bgLayers.push_back({tex, px, py});
    }

    // 타일 접근
    TileType getTile(int x, int y) const {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            return tiles[y * width + x];
        }
        return TileType::Solid;  // 범위 밖은 벽
    }

    // 월드 좌표 -> 타일 좌표
    int toTileX(float worldX) const {
        return static_cast<int>(worldX) / tileSize;
    }

    int toTileY(float worldY) const {
        return static_cast<int>(worldY) / tileSize;
    }

    // 화면에 보이는 스폰 포인트의 적 스폰
    std::vector<SpawnPoint*> getActiveSpawns(float cameraX) {
        std::vector<SpawnPoint*> active;
        float spawnTriggerDist = 600;  // 카메라 앞 600px

        for (auto& sp : spawnPoints) {
            if (!sp.spawned && sp.x < cameraX + spawnTriggerDist && sp.x > cameraX) {
                active.push_back(&sp);
            }
        }
        return active;
    }

    // 체크포인트 확인
    bool checkCheckpoint(float playerX, float playerY) {
        int tileX = toTileX(playerX);
        int tileY = toTileY(playerY);

        if (getTile(tileX, tileY) == TileType::Checkpoint) {
            if (!checkpointActivated || playerX > lastCheckpointX) {
                lastCheckpointX = playerX;
                lastCheckpointY = playerY;
                checkpointActivated = true;
                std::cout << "Checkpoint activated at (" << playerX << ", " << playerY << ")!" << std::endl;
                return true;
            }
        }
        return false;
    }

    // 골 도달 확인
    bool checkGoal(float playerX, float playerY) const {
        int tileX = toTileX(playerX);
        int tileY = toTileY(playerY);
        return getTile(tileX, tileY) == TileType::Goal;
    }

    // 가시 확인
    bool checkSpike(float playerX, float playerY, float w, float h) const {
        // 4모서리 체크
        std::vector<std::pair<int, int>> corners = {
            {toTileX(playerX), toTileY(playerY)},
            {toTileX(playerX + w), toTileY(playerY)},
            {toTileX(playerX), toTileY(playerY + h)},
            {toTileX(playerX + w), toTileY(playerY + h)}
        };

        for (const auto& [tx, ty] : corners) {
            if (getTile(tx, ty) == TileType::Spike) {
                return true;
            }
        }
        return false;
    }

    // 스테이지 정보
    void printInfo() const {
        std::cout << "=== Stage " << stageNumber << ": " << name << " ===" << std::endl;
        std::cout << "Size: " << width << "x" << height << " tiles ("
                  << width * tileSize << "x" << height * tileSize << " px)" << std::endl;
        std::cout << "Spawn points: " << spawnPoints.size() << std::endl;
        std::cout << "BG layers: " << bgLayers.size() << std::endl;
    }

    // Getters
    int getNumber() const { return stageNumber; }
    const std::string& getName() const { return name; }
    float getCheckpointX() const { return lastCheckpointX; }
    float getCheckpointY() const { return lastCheckpointY; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getTileSize() const { return tileSize; }

    void setBGM(const std::string& bgm) { bgmName = bgm; }
    const std::string& getBGM() const { return bgmName; }
};

// 스테이지 매니저
class StageManager {
private:
    std::vector<std::unique_ptr<Stage>> stages;
    int currentStageIndex = 0;

public:
    void addStage(std::unique_ptr<Stage> stage) {
        stages.push_back(std::move(stage));
    }

    Stage* getCurrentStage() {
        if (currentStageIndex < static_cast<int>(stages.size())) {
            return stages[currentStageIndex].get();
        }
        return nullptr;
    }

    bool nextStage() {
        if (currentStageIndex + 1 < static_cast<int>(stages.size())) {
            currentStageIndex++;
            std::cout << "Moving to Stage " << (currentStageIndex + 1) << std::endl;
            return true;
        }
        std::cout << "All stages complete!" << std::endl;
        return false;
    }

    void resetToStage(int index) {
        if (index >= 0 && index < static_cast<int>(stages.size())) {
            currentStageIndex = index;
        }
    }

    int getTotalStages() const { return stages.size(); }
    int getCurrentIndex() const { return currentStageIndex; }
};

int main() {
    std::cout << "=== Stage Test ===" << std::endl;

    StageManager stageManager;

    // 스테이지 1 생성
    auto stage1 = std::make_unique<Stage>(1, "Forest Path", 50, 15);
    stage1->setBGM("forest.ogg");

    // 맵 데이터 (0=Empty, 1=Solid, 2=Platform, 3=Spike, 4=Checkpoint, 5=Goal)
    std::vector<std::vector<int>> mapData = {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2,0,0,0,0,0,0,0,0,0,0,0,4,0,0,1,1},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2,0,0,0,0,0,0,1,1},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {0,0,0,0,0,0,0,0,0,0,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {1,1,1,1,1,1,1,1,1,0,0,0,0,1,1,1,1,1,0,0,0,0,1,1,1,1,0,0,0,1,1,1,1,1,1,0,0,0,1,1,1,1,1,3,3,1,1,1,1,1},
        {1,1,1,1,1,1,1,1,1,0,0,0,0,1,1,1,1,1,0,0,0,0,1,1,1,1,0,0,0,1,1,1,1,1,1,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,1,1,1,1,1,1,1,1,0,0,0,0,1,1,1,1,1,0,0,0,0,1,1,1,1,0,0,0,1,1,1,1,1,1,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1}
    };

    stage1->loadFromData(mapData);

    // 배경 레이어
    stage1->addBgLayer("forest_sky.png", 0.0f, 0.0f);
    stage1->addBgLayer("forest_mountains.png", 0.2f, 0.1f);
    stage1->addBgLayer("forest_trees.png", 0.5f, 0.3f);

    // 적 스폰 포인트
    stage1->addSpawnPoint(400, 352, "Grunt");
    stage1->addSpawnPoint(700, 320, "Jumper");
    stage1->addSpawnPoint(1000, 352, "Grunt");
    stage1->addSpawnPoint(1300, 288, "Shooter");

    stage1->printInfo();

    stageManager.addStage(std::move(stage1));

    // 스테이지 2 생성
    auto stage2 = std::make_unique<Stage>(2, "Cave Depths", 60, 18);
    stage2->setBGM("cave.ogg");
    stageManager.addStage(std::move(stage2));

    // 스테이지 3 생성 (보스)
    auto stage3 = std::make_unique<Stage>(3, "Boss Arena", 25, 15);
    stage3->setBGM("boss.ogg");
    stageManager.addStage(std::move(stage3));

    std::cout << "\nTotal stages: " << stageManager.getTotalStages() << std::endl;

    // 게임플레이 시뮬레이션
    std::cout << "\n--- 게임플레이 시뮬레이션 ---" << std::endl;

    Stage* current = stageManager.getCurrentStage();
    if (current) {
        float playerX = 100, playerY = 352;

        // 이동하면서 스폰 체크
        float cameraX = 0;
        for (int step = 0; step < 10; step++) {
            playerX += 50;
            cameraX = playerX - 200;

            // 스폰 포인트 체크
            auto spawns = current->getActiveSpawns(cameraX);
            for (auto* sp : spawns) {
                std::cout << "Spawn " << sp->enemyType << " at (" << sp->x << ", " << sp->y << ")" << std::endl;
                sp->spawned = true;
            }

            // 체크포인트
            current->checkCheckpoint(playerX, playerY);

            // 가시
            if (current->checkSpike(playerX, playerY, 32, 48)) {
                std::cout << "HIT SPIKE!" << std::endl;
            }

            // 골
            if (current->checkGoal(playerX, playerY)) {
                std::cout << "STAGE CLEAR!" << std::endl;
                stageManager.nextStage();
                break;
            }
        }
    }

    std::cout << "\n=== 스테이지 시스템 팁 ===" << std::endl;
    std::cout << "- 타일 기반 맵 데이터" << std::endl;
    std::cout << "- 스폰 포인트로 적 배치" << std::endl;
    std::cout << "- 체크포인트 시스템" << std::endl;
    std::cout << "- 패럴랙스 배경" << std::endl;

    return 0;
}
