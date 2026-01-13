/**
 * Chapter 24 - 타일맵 충돌
 *
 * 타일맵 기반 충돌 처리
 *
 * 컴파일: g++ -std=c++17 TilemapCollision.cpp -o TilemapCollision
 */
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

// 타일 종류
enum class TileType {
    Empty = 0,
    Solid = 1,
    Platform = 2,  // 위에서만 충돌
    Spike = 3,
    Ladder = 4
};

// AABB 구조체
struct AABB {
    float x, y, width, height;

    float left() const { return x; }
    float right() const { return x + width; }
    float top() const { return y; }
    float bottom() const { return y + height; }
    float centerX() const { return x + width / 2; }
    float centerY() const { return y + height / 2; }
};

// 타일 정보
struct Tile {
    TileType type = TileType::Empty;
    bool solid = false;
    bool oneWay = false;  // 한방향 플랫폼

    Tile() = default;
    Tile(TileType t) : type(t) {
        switch (t) {
            case TileType::Solid:
                solid = true;
                break;
            case TileType::Platform:
                solid = true;
                oneWay = true;
                break;
            default:
                break;
        }
    }
};

// 타일맵
class Tilemap {
private:
    int width, height;
    int tileSize;
    std::vector<Tile> tiles;

public:
    Tilemap(int w, int h, int size = 32)
        : width(w), height(h), tileSize(size), tiles(w * h) {}

    Tile& getTile(int x, int y) {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            return tiles[y * width + x];
        }
        static Tile empty;
        return empty;
    }

    const Tile& getTile(int x, int y) const {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            return tiles[y * width + x];
        }
        static Tile empty;
        return empty;
    }

    void setTile(int x, int y, TileType type) {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            tiles[y * width + x] = Tile(type);
        }
    }

    // 월드 좌표 -> 타일 좌표
    int toTileX(float worldX) const {
        return static_cast<int>(std::floor(worldX / tileSize));
    }

    int toTileY(float worldY) const {
        return static_cast<int>(std::floor(worldY / tileSize));
    }

    // 타일의 월드 AABB
    AABB getTileAABB(int tileX, int tileY) const {
        return {
            static_cast<float>(tileX * tileSize),
            static_cast<float>(tileY * tileSize),
            static_cast<float>(tileSize),
            static_cast<float>(tileSize)
        };
    }

    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getTileSize() const { return tileSize; }

    void loadFromArray(const std::vector<std::vector<int>>& data) {
        for (int y = 0; y < height && y < static_cast<int>(data.size()); y++) {
            for (int x = 0; x < width && x < static_cast<int>(data[y].size()); x++) {
                setTile(x, y, static_cast<TileType>(data[y][x]));
            }
        }
    }
};

// 충돌 결과
struct CollisionResult {
    bool collided = false;
    bool onGround = false;
    bool hitCeiling = false;
    bool hitLeft = false;
    bool hitRight = false;
    bool onLadder = false;
    bool hitSpike = false;
    float pushX = 0;
    float pushY = 0;
};

// 타일맵 충돌 감지기
class TilemapCollider {
private:
    const Tilemap* tilemap;

public:
    TilemapCollider(const Tilemap* tm) : tilemap(tm) {}

    // AABB와 타일맵 충돌 검사
    CollisionResult checkCollision(const AABB& box, float velX, float velY) {
        CollisionResult result;

        // 충돌 가능한 타일 범위 계산
        int startX = tilemap->toTileX(box.left());
        int endX = tilemap->toTileX(box.right());
        int startY = tilemap->toTileY(box.top());
        int endY = tilemap->toTileY(box.bottom());

        // 범위 확장 (안전 마진)
        startX = std::max(0, startX - 1);
        endX = std::min(tilemap->getWidth() - 1, endX + 1);
        startY = std::max(0, startY - 1);
        endY = std::min(tilemap->getHeight() - 1, endY + 1);

        // 각 타일 검사
        for (int y = startY; y <= endY; y++) {
            for (int x = startX; x <= endX; x++) {
                const Tile& tile = tilemap->getTile(x, y);

                if (tile.type == TileType::Spike) {
                    AABB tileBox = tilemap->getTileAABB(x, y);
                    if (intersects(box, tileBox)) {
                        result.hitSpike = true;
                    }
                }

                if (tile.type == TileType::Ladder) {
                    AABB tileBox = tilemap->getTileAABB(x, y);
                    if (intersects(box, tileBox)) {
                        result.onLadder = true;
                    }
                }

                if (!tile.solid) continue;

                AABB tileBox = tilemap->getTileAABB(x, y);

                // 단방향 플랫폼 처리
                if (tile.oneWay) {
                    // 위에서 떨어질 때만 충돌
                    if (velY <= 0) continue;  // 위로 이동 중이면 무시
                    if (box.bottom() - velY > tileBox.top() + 1) continue;  // 이미 아래에 있으면 무시
                }

                // AABB 충돌 검사
                if (intersects(box, tileBox)) {
                    result.collided = true;

                    // 충돌 방향 및 밀어내기 계산
                    resolvePenetration(box, tileBox, velX, velY, result);
                }
            }
        }

        return result;
    }

    // 분리축 이동 충돌 (X, Y 분리)
    void moveAndCollide(AABB& box, float& velX, float& velY) {
        // X축 이동
        box.x += velX;
        CollisionResult resultX = checkCollision(box, velX, 0);
        if (resultX.collided) {
            box.x += resultX.pushX;
            velX = 0;
        }

        // Y축 이동
        box.y += velY;
        CollisionResult resultY = checkCollision(box, 0, velY);
        if (resultY.collided) {
            box.y += resultY.pushY;
            velY = 0;
        }
    }

private:
    bool intersects(const AABB& a, const AABB& b) const {
        return !(a.right() <= b.left() || a.left() >= b.right() ||
                 a.bottom() <= b.top() || a.top() >= b.bottom());
    }

    void resolvePenetration(const AABB& box, const AABB& tile,
                            float velX, float velY, CollisionResult& result) {
        // 겹침량 계산
        float overlapLeft = box.right() - tile.left();
        float overlapRight = tile.right() - box.left();
        float overlapTop = box.bottom() - tile.top();
        float overlapBottom = tile.bottom() - box.top();

        // 최소 겹침 방향 찾기
        float minOverlapX = (overlapLeft < overlapRight) ? -overlapLeft : overlapRight;
        float minOverlapY = (overlapTop < overlapBottom) ? -overlapTop : overlapBottom;

        // 이동 방향에 따른 해결
        if (std::abs(minOverlapX) < std::abs(minOverlapY)) {
            result.pushX = minOverlapX;
            if (minOverlapX < 0) result.hitRight = true;
            else result.hitLeft = true;
        } else {
            result.pushY = minOverlapY;
            if (minOverlapY < 0) result.onGround = true;
            else result.hitCeiling = true;
        }
    }
};

// 플레이어 (충돌 테스트용)
class Player {
public:
    AABB bounds = {100, 100, 24, 32};
    float velX = 0, velY = 0;
    bool onGround = false;
    float gravity = 500;
    float jumpForce = -300;
    float moveSpeed = 150;

    void update(float dt, TilemapCollider& collider) {
        // 중력
        if (!onGround) {
            velY += gravity * dt;
        }

        // 이동 및 충돌
        AABB newBounds = bounds;
        newBounds.x += velX * dt;
        newBounds.y += velY * dt;

        CollisionResult result = collider.checkCollision(newBounds, velX * dt, velY * dt);

        if (result.collided) {
            newBounds.x += result.pushX;
            newBounds.y += result.pushY;

            if (result.hitLeft || result.hitRight) velX = 0;
            if (result.onGround || result.hitCeiling) velY = 0;
        }

        bounds = newBounds;
        onGround = result.onGround;

        // 상태 출력
        std::cout << "Player: (" << bounds.x << ", " << bounds.y << ")";
        if (onGround) std::cout << " [Ground]";
        if (result.hitSpike) std::cout << " [SPIKE!]";
        if (result.onLadder) std::cout << " [Ladder]";
        std::cout << std::endl;
    }

    void jump() {
        if (onGround) {
            velY = jumpForce;
            onGround = false;
        }
    }
};

int main() {
    std::cout << "=== 타일맵 충돌 ===" << std::endl;

    // 타일맵 생성
    Tilemap tilemap(16, 12, 32);

    std::vector<std::vector<int>> levelData = {
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 2, 2, 2, 0, 0, 0, 0, 4, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 4, 2, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 1},
        {1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 3, 3, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
    };

    tilemap.loadFromArray(levelData);

    std::cout << "\n맵 범례:" << std::endl;
    std::cout << "1 = Solid, 2 = Platform, 3 = Spike, 4 = Ladder" << std::endl;

    // 충돌 검사기 생성
    TilemapCollider collider(&tilemap);

    // 플레이어 생성
    Player player;
    player.bounds = {64, 64, 24, 32};

    std::cout << "\n--- 낙하 시뮬레이션 ---" << std::endl;
    float dt = 0.016f;  // 60 FPS

    for (int frame = 0; frame < 30; frame++) {
        std::cout << "Frame " << frame << ": ";
        player.update(dt, collider);
    }

    std::cout << "\n--- 점프 시뮬레이션 ---" << std::endl;
    player.bounds = {100, 288, 24, 32};  // 바닥에 위치
    player.velY = 0;
    player.onGround = true;

    player.jump();
    std::cout << "Jumped!" << std::endl;

    for (int frame = 0; frame < 40; frame++) {
        std::cout << "Frame " << frame << ": ";
        player.update(dt, collider);
    }

    std::cout << "\n=== 타일맵 충돌 팁 ===" << std::endl;
    std::cout << "1. X, Y 축 분리 처리" << std::endl;
    std::cout << "2. 단방향 플랫폼 (oneWay)" << std::endl;
    std::cout << "3. 슬로프는 특별 처리 필요" << std::endl;
    std::cout << "4. 코너 케이스 주의" << std::endl;

    return 0;
}
