# Chapter 24. 타일맵

> 타일맵 개념, 로드, 렌더링, 충돌

---

## 학습 목표
- 타일맵 개념 이해
- 타일맵 데이터 로드 및 렌더링
- 타일맵 기반 충돌 처리

---

## 24-1. 타일맵 개념

### 타일맵이란?
작은 타일 이미지를 조합하여 큰 맵을 만드는 기법

```
타일셋 (Tileset):
┌───┬───┬───┬───┐
│ 0 │ 1 │ 2 │ 3 │  풀, 흙, 돌, 물
├───┼───┼───┼───┤
│ 4 │ 5 │ 6 │ 7 │  벽, 문, 계단...
└───┴───┴───┴───┘

맵 데이터:
[0, 0, 0, 1, 1, 0]
[0, 4, 4, 4, 4, 0]
[0, 0, 0, 0, 0, 0]
```

### 장점
- 메모리 효율 (타일 재사용)
- 맵 에디터로 쉽게 편집
- 충돌 처리 간단

---

## 24-2. 타일맵 로드/렌더링

### 기본 구조
```cpp
class Tilemap {
    SDL_Texture* tileset;
    int tileWidth, tileHeight;
    int mapWidth, mapHeight;      // 타일 개수
    int tilesetColumns;           // 타일셋 열 수
    std::vector<std::vector<int>> tiles;

public:
    void load(const std::string& mapFile, SDL_Texture* tileset,
              int tileW, int tileH, int columns) {
        this->tileset = tileset;
        tileWidth = tileW;
        tileHeight = tileH;
        tilesetColumns = columns;

        // 맵 파일 로드 (간단한 CSV)
        std::ifstream file(mapFile);
        std::string line;

        while (std::getline(file, line)) {
            std::vector<int> row;
            std::stringstream ss(line);
            int tileId;
            while (ss >> tileId) {
                row.push_back(tileId);
                if (ss.peek() == ',') ss.ignore();
            }
            tiles.push_back(row);
        }

        mapHeight = tiles.size();
        mapWidth = tiles[0].size();
    }
};
```

### 렌더링
```cpp
void Tilemap::render(SDL_Renderer* renderer, int cameraX, int cameraY) {
    // 화면에 보이는 타일만 렌더링 (최적화)
    int startCol = cameraX / tileWidth;
    int endCol = (cameraX + SCREEN_WIDTH) / tileWidth + 1;
    int startRow = cameraY / tileHeight;
    int endRow = (cameraY + SCREEN_HEIGHT) / tileHeight + 1;

    startCol = std::max(0, startCol);
    endCol = std::min(mapWidth, endCol);
    startRow = std::max(0, startRow);
    endRow = std::min(mapHeight, endRow);

    for (int row = startRow; row < endRow; row++) {
        for (int col = startCol; col < endCol; col++) {
            int tileId = tiles[row][col];
            if (tileId < 0) continue;  // 빈 타일

            // 타일셋에서 소스 영역
            SDL_Rect src = {
                (tileId % tilesetColumns) * tileWidth,
                (tileId / tilesetColumns) * tileHeight,
                tileWidth, tileHeight
            };

            // 화면 위치
            SDL_Rect dst = {
                col * tileWidth - cameraX,
                row * tileHeight - cameraY,
                tileWidth, tileHeight
            };

            SDL_RenderCopy(renderer, tileset, &src, &dst);
        }
    }
}
```

---

## 24-3. 타일맵 충돌

### 충돌 레이어
```cpp
class Tilemap {
    std::vector<std::vector<int>> collisionLayer;

public:
    bool isSolid(int col, int row) {
        if (col < 0 || col >= mapWidth || row < 0 || row >= mapHeight) {
            return true;  // 맵 밖은 벽
        }
        return collisionLayer[row][col] != 0;
    }

    bool isSolidAt(float x, float y) {
        int col = (int)(x / tileWidth);
        int row = (int)(y / tileHeight);
        return isSolid(col, row);
    }
};
```

### 엔티티 충돌 체크
```cpp
void Player::update(float dt) {
    float newX = x + velocityX * dt;
    float newY = y + velocityY * dt;

    // X축 이동 체크
    if (!tilemap->isSolidAt(newX, y) &&
        !tilemap->isSolidAt(newX + width, y) &&
        !tilemap->isSolidAt(newX, y + height) &&
        !tilemap->isSolidAt(newX + width, y + height)) {
        x = newX;
    } else {
        velocityX = 0;
    }

    // Y축 이동 체크
    if (!tilemap->isSolidAt(x, newY) &&
        !tilemap->isSolidAt(x + width, newY) &&
        !tilemap->isSolidAt(x, newY + height) &&
        !tilemap->isSolidAt(x + width, newY + height)) {
        y = newY;
    } else {
        velocityY = 0;
    }
}
```

### 정밀 충돌 해결
```cpp
void resolveMapCollision(Entity& entity, Tilemap& map) {
    AABB box = entity.getBoundingBox();

    // 각 코너 체크
    bool topLeft = map.isSolidAt(box.left(), box.top());
    bool topRight = map.isSolidAt(box.right(), box.top());
    bool bottomLeft = map.isSolidAt(box.left(), box.bottom());
    bool bottomRight = map.isSolidAt(box.right(), box.bottom());

    // 상하 충돌
    if ((topLeft || topRight) && entity.velocityY < 0) {
        entity.y = (int(box.top() / TILE_SIZE) + 1) * TILE_SIZE;
        entity.velocityY = 0;
    }
    if ((bottomLeft || bottomRight) && entity.velocityY > 0) {
        entity.y = (int(box.bottom() / TILE_SIZE)) * TILE_SIZE - entity.height;
        entity.velocityY = 0;
        entity.onGround = true;
    }

    // 좌우 충돌 (비슷하게)
}
```

---

## 실무 포인트
> Tiled 맵 에디터로 타일맵 제작 → TMX 파일 로드.
> 레이어 분리: 배경, 충돌, 오브젝트.
> 화면에 보이는 타일만 렌더링하면 성능 향상.

---

## 예제 파일
- `examples/TilemapBasic.cpp` - 타일맵 기초
- `examples/TilemapRender.cpp` - 타일맵 렌더링
- `examples/TilemapCollision.cpp` - 타일맵 충돌

---

## 다음 단계
→ Chapter 25: 카메라
