/**
 * Chapter 24 - 타일맵 기초
 *
 * 타일맵의 기본 개념과 데이터 구조
 *
 * 컴파일: g++ -std=c++17 TilemapBasic.cpp -o TilemapBasic
 */
#include <iostream>
#include <vector>
#include <string>

// 타일 종류
enum class TileType {
    Empty = 0,
    Ground = 1,
    Wall = 2,
    Water = 3,
    Spike = 4,
    Platform = 5
};

std::string tileToString(TileType type) {
    switch (type) {
        case TileType::Empty: return " ";
        case TileType::Ground: return "#";
        case TileType::Wall: return "█";
        case TileType::Water: return "~";
        case TileType::Spike: return "^";
        case TileType::Platform: return "=";
    }
    return "?";
}

std::string tileToName(TileType type) {
    switch (type) {
        case TileType::Empty: return "Empty";
        case TileType::Ground: return "Ground";
        case TileType::Wall: return "Wall";
        case TileType::Water: return "Water";
        case TileType::Spike: return "Spike";
        case TileType::Platform: return "Platform";
    }
    return "Unknown";
}

// 타일 정보
struct Tile {
    TileType type = TileType::Empty;
    bool solid = false;      // 충돌 여부
    bool dangerous = false;  // 데미지 여부
    int spriteIndex = 0;     // 스프라이트 시트 인덱스

    Tile() = default;
    Tile(TileType t) : type(t) {
        // 타입에 따른 기본 속성 설정
        switch (t) {
            case TileType::Ground:
            case TileType::Wall:
                solid = true;
                break;
            case TileType::Spike:
                dangerous = true;
                break;
            case TileType::Platform:
                solid = true;  // 위에서만 충돌 (특별 처리 필요)
                break;
            default:
                break;
        }
    }
};

// 타일맵 클래스
class Tilemap {
private:
    int width;
    int height;
    int tileSize;
    std::vector<Tile> tiles;

public:
    Tilemap(int w, int h, int size = 32)
        : width(w), height(h), tileSize(size), tiles(w * h) {}

    // 타일 접근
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

    // 타일 설정
    void setTile(int x, int y, TileType type) {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            tiles[y * width + x] = Tile(type);
        }
    }

    // 월드 좌표에서 타일 좌표로 변환
    int worldToTileX(float worldX) const {
        return static_cast<int>(worldX) / tileSize;
    }

    int worldToTileY(float worldY) const {
        return static_cast<int>(worldY) / tileSize;
    }

    // 타일 좌표에서 월드 좌표로 변환
    float tileToWorldX(int tileX) const {
        return static_cast<float>(tileX * tileSize);
    }

    float tileToWorldY(int tileY) const {
        return static_cast<float>(tileY * tileSize);
    }

    // 2D 배열로 맵 생성
    void loadFromArray(const std::vector<std::vector<int>>& data) {
        for (int y = 0; y < height && y < static_cast<int>(data.size()); y++) {
            for (int x = 0; x < width && x < static_cast<int>(data[y].size()); x++) {
                setTile(x, y, static_cast<TileType>(data[y][x]));
            }
        }
    }

    // 맵 출력 (콘솔)
    void print() const {
        std::cout << "+" << std::string(width, '-') << "+" << std::endl;
        for (int y = 0; y < height; y++) {
            std::cout << "|";
            for (int x = 0; x < width; x++) {
                std::cout << tileToString(getTile(x, y).type);
            }
            std::cout << "|" << std::endl;
        }
        std::cout << "+" << std::string(width, '-') << "+" << std::endl;
    }

    // 타일맵 정보
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getTileSize() const { return tileSize; }
    int getPixelWidth() const { return width * tileSize; }
    int getPixelHeight() const { return height * tileSize; }
};

int main() {
    std::cout << "=== 타일맵 기초 ===" << std::endl;

    // 기본 타일맵 생성
    std::cout << "\n--- 기본 타일맵 ---" << std::endl;

    Tilemap map(16, 10, 32);  // 16x10 타일, 32px 크기

    std::cout << "Map size: " << map.getWidth() << "x" << map.getHeight() << " tiles" << std::endl;
    std::cout << "Tile size: " << map.getTileSize() << "px" << std::endl;
    std::cout << "Total size: " << map.getPixelWidth() << "x" << map.getPixelHeight() << "px" << std::endl;

    // 배열로 맵 데이터 정의
    std::cout << "\n--- 맵 데이터 로드 ---" << std::endl;

    std::vector<std::vector<int>> levelData = {
        {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2},
        {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2},
        {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2},
        {2, 0, 0, 0, 5, 5, 5, 0, 0, 0, 0, 0, 0, 0, 0, 2},
        {2, 0, 0, 0, 0, 0, 0, 0, 0, 5, 5, 0, 0, 0, 0, 2},
        {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2},
        {2, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 2},
        {2, 0, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0, 2},
        {2, 1, 1, 1, 1, 1, 1, 3, 3, 1, 1, 4, 4, 1, 1, 2},
        {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}
    };

    map.loadFromArray(levelData);
    map.print();

    // 타일 정보 확인
    std::cout << "\n--- 타일 정보 ---" << std::endl;

    // 특정 위치 타일 확인
    int checkX = 7, checkY = 7;
    const Tile& tile = map.getTile(checkX, checkY);
    std::cout << "Tile at (" << checkX << ", " << checkY << "): "
              << tileToName(tile.type)
              << " (solid: " << tile.solid << ", dangerous: " << tile.dangerous << ")" << std::endl;

    checkX = 11; checkY = 8;
    const Tile& tile2 = map.getTile(checkX, checkY);
    std::cout << "Tile at (" << checkX << ", " << checkY << "): "
              << tileToName(tile2.type)
              << " (solid: " << tile2.solid << ", dangerous: " << tile2.dangerous << ")" << std::endl;

    // 좌표 변환
    std::cout << "\n--- 좌표 변환 ---" << std::endl;

    float worldX = 150.5f, worldY = 200.0f;
    int tileX = map.worldToTileX(worldX);
    int tileY = map.worldToTileY(worldY);

    std::cout << "World (" << worldX << ", " << worldY << ") -> Tile (" << tileX << ", " << tileY << ")" << std::endl;

    float backX = map.tileToWorldX(tileX);
    float backY = map.tileToWorldY(tileY);
    std::cout << "Tile (" << tileX << ", " << tileY << ") -> World (" << backX << ", " << backY << ")" << std::endl;

    // 범례
    std::cout << "\n=== 타일 범례 ===" << std::endl;
    std::cout << tileToString(TileType::Empty) << " - 빈 공간" << std::endl;
    std::cout << tileToString(TileType::Ground) << " - 바닥" << std::endl;
    std::cout << tileToString(TileType::Wall) << " - 벽" << std::endl;
    std::cout << tileToString(TileType::Water) << " - 물" << std::endl;
    std::cout << tileToString(TileType::Spike) << " - 가시" << std::endl;
    std::cout << tileToString(TileType::Platform) << " - 플랫폼" << std::endl;

    std::cout << "\n=== 타일맵 활용 ===" << std::endl;
    std::cout << "- 레벨 디자인" << std::endl;
    std::cout << "- 충돌 영역 정의" << std::endl;
    std::cout << "- 효율적인 렌더링" << std::endl;

    return 0;
}
