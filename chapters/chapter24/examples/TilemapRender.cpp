/**
 * Chapter 24 - 타일맵 렌더링
 *
 * 타일맵을 화면에 그리는 방법
 *
 * 컴파일: g++ -std=c++17 TilemapRender.cpp -o TilemapRender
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

// 스프라이트 영역 (텍스처 내 위치)
struct SpriteRect {
    int x, y, width, height;

    SpriteRect(int x = 0, int y = 0, int w = 32, int h = 32)
        : x(x), y(y), width(w), height(h) {}
};

// 타일셋 (스프라이트 시트)
class Tileset {
private:
    std::string textureName;
    int tileWidth;
    int tileHeight;
    int columns;
    int rows;
    std::vector<SpriteRect> tileRects;

public:
    Tileset(const std::string& texture, int tileW, int tileH, int texW, int texH)
        : textureName(texture), tileWidth(tileW), tileHeight(tileH) {
        columns = texW / tileW;
        rows = texH / tileH;

        // 모든 타일 영역 미리 계산
        for (int row = 0; row < rows; row++) {
            for (int col = 0; col < columns; col++) {
                tileRects.emplace_back(col * tileW, row * tileH, tileW, tileH);
            }
        }

        std::cout << "Tileset loaded: " << texture << std::endl;
        std::cout << "  Tile size: " << tileW << "x" << tileH << std::endl;
        std::cout << "  Grid: " << columns << "x" << rows << " (" << tileRects.size() << " tiles)" << std::endl;
    }

    SpriteRect getTileRect(int index) const {
        if (index >= 0 && index < static_cast<int>(tileRects.size())) {
            return tileRects[index];
        }
        return SpriteRect();
    }

    int getTileWidth() const { return tileWidth; }
    int getTileHeight() const { return tileHeight; }
};

// 타일 정보
struct Tile {
    TileType type = TileType::Empty;
    int spriteIndex = -1;  // -1이면 그리지 않음
    bool animated = false;
    int animFrames = 1;

    Tile() = default;
    Tile(TileType t, int sprite) : type(t), spriteIndex(sprite) {}
};

// 타일맵 레이어
class TilemapLayer {
private:
    int width;
    int height;
    std::vector<Tile> tiles;
    float parallaxX = 1.0f;  // 패럴랙스 효과
    float parallaxY = 1.0f;
    bool visible = true;

public:
    std::string name;

    TilemapLayer(const std::string& n, int w, int h)
        : width(w), height(h), tiles(w * h), name(n) {}

    Tile& getTile(int x, int y) {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            return tiles[y * width + x];
        }
        static Tile empty;
        return empty;
    }

    void setTile(int x, int y, TileType type, int spriteIndex) {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            tiles[y * width + x] = Tile(type, spriteIndex);
        }
    }

    void setParallax(float px, float py) {
        parallaxX = px;
        parallaxY = py;
    }

    float getParallaxX() const { return parallaxX; }
    float getParallaxY() const { return parallaxY; }

    bool isVisible() const { return visible; }
    void setVisible(bool v) { visible = v; }

    int getWidth() const { return width; }
    int getHeight() const { return height; }
};

// 카메라 (간단 구현)
struct Camera {
    float x = 0, y = 0;
    int viewWidth = 640;
    int viewHeight = 480;
};

// 타일맵 렌더러
class TilemapRenderer {
private:
    Tileset* tileset = nullptr;
    std::vector<TilemapLayer*> layers;
    int tileSize = 32;

public:
    void setTileset(Tileset* ts) {
        tileset = ts;
        tileSize = ts->getTileWidth();
    }

    void addLayer(TilemapLayer* layer) {
        layers.push_back(layer);
    }

    // 화면에 보이는 타일만 렌더링 (culling)
    void render(const Camera& camera) {
        if (!tileset) {
            std::cout << "Error: No tileset!" << std::endl;
            return;
        }

        std::cout << "\n=== 렌더링 시작 ===" << std::endl;
        std::cout << "Camera: (" << camera.x << ", " << camera.y << ")" << std::endl;
        std::cout << "View: " << camera.viewWidth << "x" << camera.viewHeight << std::endl;

        for (auto* layer : layers) {
            if (!layer->isVisible()) continue;

            renderLayer(*layer, camera);
        }
    }

private:
    void renderLayer(TilemapLayer& layer, const Camera& camera) {
        std::cout << "\n[Layer: " << layer.name << "]" << std::endl;

        // 패럴랙스 적용된 카메라 위치
        float camX = camera.x * layer.getParallaxX();
        float camY = camera.y * layer.getParallaxY();

        // 화면에 보이는 타일 범위 계산
        int startTileX = static_cast<int>(camX) / tileSize;
        int startTileY = static_cast<int>(camY) / tileSize;
        int endTileX = (static_cast<int>(camX) + camera.viewWidth) / tileSize + 1;
        int endTileY = (static_cast<int>(camY) + camera.viewHeight) / tileSize + 1;

        // 범위 제한
        startTileX = std::max(0, startTileX);
        startTileY = std::max(0, startTileY);
        endTileX = std::min(layer.getWidth(), endTileX);
        endTileY = std::min(layer.getHeight(), endTileY);

        std::cout << "Rendering tiles: (" << startTileX << "," << startTileY << ") to ("
                  << endTileX << "," << endTileY << ")" << std::endl;

        int tilesRendered = 0;

        for (int y = startTileY; y < endTileY; y++) {
            for (int x = startTileX; x < endTileX; x++) {
                const Tile& tile = layer.getTile(x, y);

                if (tile.spriteIndex < 0) continue;  // 빈 타일 스킵

                // 화면 좌표 계산
                float screenX = x * tileSize - camX;
                float screenY = y * tileSize - camY;

                // 스프라이트 영역
                SpriteRect srcRect = tileset->getTileRect(tile.spriteIndex);

                // 실제 렌더링 (시뮬레이션)
                // renderer.draw(tileset->texture, srcRect, screenX, screenY);

                tilesRendered++;
            }
        }

        std::cout << "Tiles rendered: " << tilesRendered << std::endl;
    }
};

int main() {
    std::cout << "=== 타일맵 렌더링 ===" << std::endl;

    // 타일셋 로드
    std::cout << "\n--- 타일셋 로드 ---" << std::endl;
    Tileset tileset("tileset.png", 32, 32, 256, 128);

    // 레이어 생성
    std::cout << "\n--- 레이어 생성 ---" << std::endl;

    // 배경 레이어 (패럴랙스)
    TilemapLayer bgLayer("Background", 20, 15);
    bgLayer.setParallax(0.5f, 0.5f);  // 절반 속도로 스크롤

    // 메인 레이어
    TilemapLayer mainLayer("Main", 20, 15);

    // 전경 레이어
    TilemapLayer fgLayer("Foreground", 20, 15);

    // 맵 데이터 설정 (간단한 예)
    for (int x = 0; x < 20; x++) {
        // 배경 - 하늘
        for (int y = 0; y < 10; y++) {
            bgLayer.setTile(x, y, TileType::Empty, 0);  // 하늘 타일
        }

        // 메인 - 바닥
        mainLayer.setTile(x, 13, TileType::Ground, 1);  // 잔디
        mainLayer.setTile(x, 14, TileType::Ground, 9);  // 흙

        // 플랫폼
        if (x >= 5 && x <= 8) {
            mainLayer.setTile(x, 10, TileType::Platform, 2);
        }
        if (x >= 12 && x <= 16) {
            mainLayer.setTile(x, 8, TileType::Platform, 2);
        }
    }

    // 렌더러 설정
    TilemapRenderer renderer;
    renderer.setTileset(&tileset);
    renderer.addLayer(&bgLayer);
    renderer.addLayer(&mainLayer);
    renderer.addLayer(&fgLayer);

    // 카메라 설정
    Camera camera;
    camera.viewWidth = 640;
    camera.viewHeight = 480;

    // 렌더링 테스트
    std::cout << "\n--- 렌더링 테스트 1 (카메라 원점) ---" << std::endl;
    camera.x = 0;
    camera.y = 0;
    renderer.render(camera);

    std::cout << "\n--- 렌더링 테스트 2 (카메라 이동) ---" << std::endl;
    camera.x = 100;
    camera.y = 50;
    renderer.render(camera);

    // 최적화 팁
    std::cout << "\n=== 렌더링 최적화 ===" << std::endl;
    std::cout << "1. 화면 밖 타일 컬링" << std::endl;
    std::cout << "2. 빈 타일 스킵" << std::endl;
    std::cout << "3. 배칭 (여러 타일 한 번에)" << std::endl;
    std::cout << "4. 텍스처 아틀라스 사용" << std::endl;
    std::cout << "5. 레이어별 렌더 타겟" << std::endl;

    std::cout << "\n=== 레이어 활용 ===" << std::endl;
    std::cout << "- Background: 배경 (패럴랙스)" << std::endl;
    std::cout << "- Main: 충돌 있는 타일" << std::endl;
    std::cout << "- Foreground: 플레이어 앞에 그려지는 것" << std::endl;

    return 0;
}
