/**
 * Chapter 25 - 카메라 기초
 *
 * 2D 카메라의 기본 개념
 *
 * 컴파일: g++ -std=c++17 CameraBasic.cpp -o CameraBasic
 */
#include <iostream>
#include <cmath>
#include <vector>
#include <string>

// 2D 벡터
struct Vector2 {
    float x, y;

    Vector2(float x = 0, float y = 0) : x(x), y(y) {}

    Vector2 operator+(const Vector2& other) const { return Vector2(x + other.x, y + other.y); }
    Vector2 operator-(const Vector2& other) const { return Vector2(x - other.x, y - other.y); }
    Vector2 operator*(float s) const { return Vector2(x * s, y * s); }
};

// 사각형 영역
struct Rect {
    float x, y, width, height;

    float left() const { return x; }
    float right() const { return x + width; }
    float top() const { return y; }
    float bottom() const { return y + height; }
    float centerX() const { return x + width / 2; }
    float centerY() const { return y + height / 2; }

    bool contains(float px, float py) const {
        return px >= x && px < x + width && py >= y && py < y + height;
    }

    bool intersects(const Rect& other) const {
        return !(right() <= other.left() || left() >= other.right() ||
                 bottom() <= other.top() || top() >= other.bottom());
    }
};

// 2D 카메라
class Camera2D {
private:
    Vector2 position;      // 카메라 위치 (월드 좌표)
    float zoom = 1.0f;     // 줌 배율
    float rotation = 0.0f; // 회전 (라디안)

    int viewWidth;         // 화면 너비
    int viewHeight;        // 화면 높이

public:
    Camera2D(int width, int height)
        : viewWidth(width), viewHeight(height) {}

    // 위치 설정/가져오기
    void setPosition(float x, float y) {
        position.x = x;
        position.y = y;
    }

    void setPosition(const Vector2& pos) {
        position = pos;
    }

    Vector2 getPosition() const { return position; }

    // 중앙을 특정 위치로
    void centerOn(float x, float y) {
        position.x = x - viewWidth / (2 * zoom);
        position.y = y - viewHeight / (2 * zoom);
    }

    // 줌
    void setZoom(float z) {
        if (z > 0.1f && z < 10.0f) {
            zoom = z;
        }
    }

    float getZoom() const { return zoom; }

    // 회전
    void setRotation(float r) { rotation = r; }
    float getRotation() const { return rotation; }

    // 이동
    void move(float dx, float dy) {
        position.x += dx;
        position.y += dy;
    }

    // 월드 좌표 -> 화면 좌표
    Vector2 worldToScreen(float worldX, float worldY) const {
        float screenX = (worldX - position.x) * zoom;
        float screenY = (worldY - position.y) * zoom;
        return Vector2(screenX, screenY);
    }

    Vector2 worldToScreen(const Vector2& worldPos) const {
        return worldToScreen(worldPos.x, worldPos.y);
    }

    // 화면 좌표 -> 월드 좌표
    Vector2 screenToWorld(float screenX, float screenY) const {
        float worldX = screenX / zoom + position.x;
        float worldY = screenY / zoom + position.y;
        return Vector2(worldX, worldY);
    }

    // 화면에 보이는 영역 (월드 좌표)
    Rect getViewBounds() const {
        return {
            position.x,
            position.y,
            viewWidth / zoom,
            viewHeight / zoom
        };
    }

    // 점이 화면에 보이는지
    bool isVisible(float worldX, float worldY) const {
        Rect view = getViewBounds();
        return view.contains(worldX, worldY);
    }

    // 사각형이 화면에 보이는지
    bool isVisible(const Rect& worldRect) const {
        Rect view = getViewBounds();
        return view.intersects(worldRect);
    }

    int getViewWidth() const { return viewWidth; }
    int getViewHeight() const { return viewHeight; }
};

// 게임 오브젝트 (테스트용)
struct GameObject {
    std::string name;
    Vector2 position;
    float width, height;

    Rect getBounds() const {
        return {position.x, position.y, width, height};
    }
};

int main() {
    std::cout << "=== 2D 카메라 기초 ===" << std::endl;

    // 카메라 생성
    Camera2D camera(800, 600);

    std::cout << "\n--- 기본 카메라 ---" << std::endl;
    std::cout << "View size: " << camera.getViewWidth() << "x" << camera.getViewHeight() << std::endl;
    std::cout << "Position: (" << camera.getPosition().x << ", " << camera.getPosition().y << ")" << std::endl;

    // 좌표 변환
    std::cout << "\n--- 좌표 변환 ---" << std::endl;

    Vector2 worldPos(150, 200);
    Vector2 screenPos = camera.worldToScreen(worldPos);
    std::cout << "World (" << worldPos.x << ", " << worldPos.y << ") -> Screen ("
              << screenPos.x << ", " << screenPos.y << ")" << std::endl;

    Vector2 backToWorld = camera.screenToWorld(screenPos.x, screenPos.y);
    std::cout << "Screen (" << screenPos.x << ", " << screenPos.y << ") -> World ("
              << backToWorld.x << ", " << backToWorld.y << ")" << std::endl;

    // 카메라 이동
    std::cout << "\n--- 카메라 이동 ---" << std::endl;

    camera.setPosition(100, 50);
    std::cout << "Camera moved to (100, 50)" << std::endl;

    screenPos = camera.worldToScreen(worldPos);
    std::cout << "World (" << worldPos.x << ", " << worldPos.y << ") -> Screen ("
              << screenPos.x << ", " << screenPos.y << ")" << std::endl;

    // 특정 위치 중앙에 배치
    std::cout << "\n--- 중앙 배치 ---" << std::endl;

    Vector2 playerPos(500, 400);
    camera.centerOn(playerPos.x, playerPos.y);
    std::cout << "Camera centered on player (" << playerPos.x << ", " << playerPos.y << ")" << std::endl;
    std::cout << "Camera position: (" << camera.getPosition().x << ", " << camera.getPosition().y << ")" << std::endl;

    screenPos = camera.worldToScreen(playerPos);
    std::cout << "Player screen position: (" << screenPos.x << ", " << screenPos.y << ")" << std::endl;

    // 줌
    std::cout << "\n--- 줌 ---" << std::endl;

    camera.setPosition(0, 0);
    std::cout << "Zoom 1.0x:" << std::endl;
    Rect view = camera.getViewBounds();
    std::cout << "  View bounds: (" << view.x << ", " << view.y << ") "
              << view.width << "x" << view.height << std::endl;

    camera.setZoom(2.0f);
    std::cout << "Zoom 2.0x:" << std::endl;
    view = camera.getViewBounds();
    std::cout << "  View bounds: (" << view.x << ", " << view.y << ") "
              << view.width << "x" << view.height << std::endl;

    camera.setZoom(0.5f);
    std::cout << "Zoom 0.5x:" << std::endl;
    view = camera.getViewBounds();
    std::cout << "  View bounds: (" << view.x << ", " << view.y << ") "
              << view.width << "x" << view.height << std::endl;

    // 가시성 검사
    std::cout << "\n--- 가시성 검사 ---" << std::endl;

    camera.setZoom(1.0f);
    camera.setPosition(0, 0);

    std::vector<GameObject> objects = {
        {"Player", {400, 300}, 32, 32},
        {"Enemy1", {100, 100}, 32, 32},
        {"Enemy2", {1000, 500}, 32, 32},  // 화면 밖
        {"Item", {-50, 200}, 16, 16}      // 화면 밖
    };

    for (const auto& obj : objects) {
        bool visible = camera.isVisible(obj.getBounds());
        std::cout << obj.name << " at (" << obj.position.x << ", " << obj.position.y << "): "
                  << (visible ? "Visible" : "Not visible") << std::endl;
    }

    std::cout << "\n=== 카메라 활용 ===" << std::endl;
    std::cout << "- 플레이어 추적" << std::endl;
    std::cout << "- 화면 밖 오브젝트 컬링" << std::endl;
    std::cout << "- 줌 인/아웃 효과" << std::endl;
    std::cout << "- 화면 흔들림 효과" << std::endl;

    return 0;
}
