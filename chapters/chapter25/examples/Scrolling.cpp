/**
 * Chapter 25 - 화면 스크롤
 *
 * 패럴랙스 스크롤링과 다양한 스크롤 기법
 *
 * 컴파일: g++ -std=c++17 Scrolling.cpp -o Scrolling
 */
#include <iostream>
#include <vector>
#include <cmath>
#include <string>

// 2D 벡터
struct Vector2 {
    float x, y;

    Vector2(float x = 0, float y = 0) : x(x), y(y) {}

    Vector2 operator+(const Vector2& other) const { return Vector2(x + other.x, y + other.y); }
    Vector2 operator-(const Vector2& other) const { return Vector2(x - other.x, y - other.y); }
    Vector2 operator*(float s) const { return Vector2(x * s, y * s); }
};

// 스크롤 타입
enum class ScrollType {
    None,
    Horizontal,
    Vertical,
    Both,
    Infinite  // 무한 반복
};

// 배경 레이어 (패럴랙스용)
class BackgroundLayer {
public:
    std::string textureName;
    float width, height;
    float parallaxX = 1.0f;  // X축 패럴랙스 배율
    float parallaxY = 1.0f;  // Y축 패럴랙스 배율
    float offsetX = 0;       // 스크롤 오프셋
    float offsetY = 0;
    bool repeatX = false;    // X축 반복
    bool repeatY = false;    // Y축 반복
    bool autoScroll = false; // 자동 스크롤
    float autoScrollSpeed = 0;

    BackgroundLayer(const std::string& tex, float w, float h)
        : textureName(tex), width(w), height(h) {}

    // 카메라 위치에 따른 실제 오프셋 계산
    Vector2 getScrollOffset(const Vector2& cameraPos) const {
        float scrollX = cameraPos.x * parallaxX + offsetX;
        float scrollY = cameraPos.y * parallaxY + offsetY;

        // 반복 처리
        if (repeatX && width > 0) {
            scrollX = std::fmod(scrollX, width);
            if (scrollX < 0) scrollX += width;
        }
        if (repeatY && height > 0) {
            scrollY = std::fmod(scrollY, height);
            if (scrollY < 0) scrollY += height;
        }

        return Vector2(scrollX, scrollY);
    }

    // 자동 스크롤 업데이트
    void update(float deltaTime) {
        if (autoScroll) {
            offsetX += autoScrollSpeed * deltaTime;
            if (repeatX && width > 0) {
                offsetX = std::fmod(offsetX, width);
            }
        }
    }
};

// 패럴랙스 스크롤 시스템
class ParallaxSystem {
private:
    std::vector<BackgroundLayer> layers;
    int screenWidth;
    int screenHeight;

public:
    ParallaxSystem(int width, int height)
        : screenWidth(width), screenHeight(height) {}

    void addLayer(const BackgroundLayer& layer) {
        layers.push_back(layer);
    }

    void update(float deltaTime) {
        for (auto& layer : layers) {
            layer.update(deltaTime);
        }
    }

    void render(const Vector2& cameraPos) {
        std::cout << "\n=== 패럴랙스 렌더링 ===" << std::endl;
        std::cout << "Camera: (" << cameraPos.x << ", " << cameraPos.y << ")" << std::endl;

        for (size_t i = 0; i < layers.size(); i++) {
            const auto& layer = layers[i];
            Vector2 offset = layer.getScrollOffset(cameraPos);

            std::cout << "\nLayer " << i << " [" << layer.textureName << "]:" << std::endl;
            std::cout << "  Parallax: (" << layer.parallaxX << ", " << layer.parallaxY << ")" << std::endl;
            std::cout << "  Scroll offset: (" << offset.x << ", " << offset.y << ")" << std::endl;

            // 반복 텍스처 렌더링 (시뮬레이션)
            if (layer.repeatX) {
                int tilesNeeded = static_cast<int>(std::ceil(screenWidth / layer.width)) + 2;
                std::cout << "  Rendering " << tilesNeeded << " horizontal tiles" << std::endl;

                float startX = -std::fmod(offset.x, layer.width);
                for (int t = 0; t < tilesNeeded; t++) {
                    float drawX = startX + t * layer.width;
                    std::cout << "    Tile " << t << " at x=" << drawX << std::endl;
                }
            }
        }
    }
};

// 무한 스크롤러 (러너 게임용)
class InfiniteScroller {
private:
    struct Segment {
        float x;
        float width;
        int type;  // 세그먼트 종류
    };

    std::vector<Segment> segments;
    float scrollSpeed = 200.0f;
    float totalWidth = 0;
    float viewWidth;
    float recycleThreshold;

public:
    InfiniteScroller(float viewW) : viewWidth(viewW), recycleThreshold(-100) {}

    void addSegment(float width, int type) {
        segments.push_back({totalWidth, width, type});
        totalWidth += width;
    }

    void update(float deltaTime) {
        // 모든 세그먼트 스크롤
        for (auto& seg : segments) {
            seg.x -= scrollSpeed * deltaTime;
        }

        // 화면 밖으로 나간 세그먼트 재활용
        for (auto& seg : segments) {
            if (seg.x + seg.width < recycleThreshold) {
                // 가장 오른쪽으로 이동
                float maxX = 0;
                for (const auto& s : segments) {
                    maxX = std::max(maxX, s.x + s.width);
                }
                seg.x = maxX;
                std::cout << "Segment recycled to x=" << seg.x << std::endl;
            }
        }
    }

    void render() {
        std::cout << "\n--- Infinite Scroll Segments ---" << std::endl;
        for (size_t i = 0; i < segments.size(); i++) {
            const auto& seg = segments[i];
            bool visible = (seg.x + seg.width > 0) && (seg.x < viewWidth);
            std::cout << "Segment " << i << ": x=" << seg.x
                      << " width=" << seg.width
                      << " type=" << seg.type
                      << (visible ? " [VISIBLE]" : "") << std::endl;
        }
    }

    void setSpeed(float speed) { scrollSpeed = speed; }
};

int main() {
    std::cout << "=== 화면 스크롤 ===" << std::endl;

    // 1. 패럴랙스 스크롤링
    std::cout << "\n### 1. 패럴랙스 스크롤링 ###" << std::endl;

    ParallaxSystem parallax(800, 600);

    // 레이어 설정 (뒤에서 앞으로)
    BackgroundLayer sky("sky.png", 800, 600);
    sky.parallaxX = 0.0f;  // 고정
    sky.parallaxY = 0.0f;

    BackgroundLayer mountains("mountains.png", 1200, 400);
    mountains.parallaxX = 0.2f;  // 느리게 이동
    mountains.parallaxY = 0.1f;
    mountains.repeatX = true;

    BackgroundLayer trees("trees.png", 800, 300);
    trees.parallaxX = 0.5f;  // 중간 속도
    trees.parallaxY = 0.3f;
    trees.repeatX = true;

    BackgroundLayer ground("ground.png", 400, 200);
    ground.parallaxX = 1.0f;  // 카메라와 동일
    ground.parallaxY = 1.0f;
    ground.repeatX = true;

    parallax.addLayer(sky);
    parallax.addLayer(mountains);
    parallax.addLayer(trees);
    parallax.addLayer(ground);

    // 카메라 이동 시뮬레이션
    Vector2 cameraPos(0, 0);
    parallax.render(cameraPos);

    cameraPos = Vector2(500, 100);
    parallax.render(cameraPos);

    // 2. 자동 스크롤
    std::cout << "\n\n### 2. 자동 스크롤 ###" << std::endl;

    BackgroundLayer clouds("clouds.png", 600, 200);
    clouds.parallaxX = 0.3f;
    clouds.repeatX = true;
    clouds.autoScroll = true;
    clouds.autoScrollSpeed = 20.0f;

    std::cout << "Cloud layer auto-scrolling:" << std::endl;
    float dt = 0.1f;
    for (int i = 0; i < 5; i++) {
        clouds.update(dt);
        Vector2 offset = clouds.getScrollOffset(Vector2(0, 0));
        std::cout << "  t=" << (i * dt) << ": offset=" << offset.x << std::endl;
    }

    // 3. 무한 스크롤 (러너 게임)
    std::cout << "\n\n### 3. 무한 스크롤 (러너 게임) ###" << std::endl;

    InfiniteScroller scroller(800);

    // 초기 세그먼트
    scroller.addSegment(300, 0);  // 평지
    scroller.addSegment(200, 1);  // 장애물
    scroller.addSegment(400, 0);  // 평지
    scroller.addSegment(250, 2);  // 점프대

    scroller.render();

    // 스크롤 시뮬레이션
    std::cout << "\nScrolling..." << std::endl;
    for (int frame = 0; frame < 5; frame++) {
        scroller.update(0.5f);  // 0.5초 = 빠른 시뮬레이션
        scroller.render();
    }

    // 스크롤 기법 정리
    std::cout << "\n=== 스크롤 기법 정리 ===" << std::endl;
    std::cout << "\n1. 패럴랙스 스크롤링:" << std::endl;
    std::cout << "   - 레이어별 다른 속도" << std::endl;
    std::cout << "   - 깊이감 표현" << std::endl;
    std::cout << "   - 배경에 주로 사용" << std::endl;

    std::cout << "\n2. 타일 기반 스크롤:" << std::endl;
    std::cout << "   - 타일맵과 함께 사용" << std::endl;
    std::cout << "   - 메모리 효율적" << std::endl;

    std::cout << "\n3. 무한 스크롤:" << std::endl;
    std::cout << "   - 러너 게임에 적합" << std::endl;
    std::cout << "   - 세그먼트 재활용" << std::endl;

    std::cout << "\n4. 락온 스크롤:" << std::endl;
    std::cout << "   - 특정 축만 고정" << std::endl;
    std::cout << "   - 플랫포머에 유용" << std::endl;

    return 0;
}
