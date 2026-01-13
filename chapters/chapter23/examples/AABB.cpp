/**
 * Chapter 23 - AABB 충돌
 *
 * Axis-Aligned Bounding Box 충돌 감지
 */
#include <iostream>
#include <cmath>
#include <vector>
#include <string>
#include <algorithm>

// AABB 구조체
struct AABB {
    float x, y;           // 좌상단 좌표
    float width, height;

    AABB(float x = 0, float y = 0, float w = 0, float h = 0)
        : x(x), y(y), width(w), height(h) {}

    // 중심 좌표
    float centerX() const { return x + width / 2; }
    float centerY() const { return y + height / 2; }

    // 경계
    float left() const { return x; }
    float right() const { return x + width; }
    float top() const { return y; }
    float bottom() const { return y + height; }

    // 점이 박스 안에 있는지
    bool containsPoint(float px, float py) const {
        return px >= left() && px <= right() &&
               py >= top() && py <= bottom();
    }

    // 다른 AABB와 충돌 검사
    bool intersects(const AABB& other) const {
        return !(right() < other.left() ||
                 left() > other.right() ||
                 bottom() < other.top() ||
                 top() > other.bottom());
    }

    // 겹치는 영역 계산
    AABB getOverlap(const AABB& other) const {
        if (!intersects(other)) {
            return AABB();
        }

        float overlapLeft = std::max(left(), other.left());
        float overlapTop = std::max(top(), other.top());
        float overlapRight = std::min(right(), other.right());
        float overlapBottom = std::min(bottom(), other.bottom());

        return AABB(overlapLeft, overlapTop,
                    overlapRight - overlapLeft,
                    overlapBottom - overlapTop);
    }

    // 충돌 해결을 위한 최소 이동량 (MTV: Minimum Translation Vector)
    void getMTV(const AABB& other, float& mtx, float& mty) const {
        if (!intersects(other)) {
            mtx = mty = 0;
            return;
        }

        // 각 방향으로의 겹침량
        float overlapLeft = right() - other.left();
        float overlapRight = other.right() - left();
        float overlapTop = bottom() - other.top();
        float overlapBottom = other.bottom() - top();

        // 최소 겹침 방향 찾기
        float minX = (overlapLeft < overlapRight) ? -overlapLeft : overlapRight;
        float minY = (overlapTop < overlapBottom) ? -overlapTop : overlapBottom;

        // 더 작은 방향으로 밀기
        if (std::abs(minX) < std::abs(minY)) {
            mtx = minX;
            mty = 0;
        } else {
            mtx = 0;
            mty = minY;
        }
    }

    void print(const std::string& name = "") const {
        std::cout << name << " AABB: (" << x << ", " << y << ") "
                  << width << "x" << height << std::endl;
    }
};

// 게임 오브젝트
class GameObject {
public:
    std::string name;
    float x, y;
    float width, height;
    float vx = 0, vy = 0;
    bool solid = true;

    GameObject(const std::string& n, float x, float y, float w, float h)
        : name(n), x(x), y(y), width(w), height(h) {}

    AABB getBounds() const {
        return AABB(x, y, width, height);
    }

    void move(float dx, float dy) {
        x += dx;
        y += dy;
    }
};

// 충돌 정보
struct CollisionInfo {
    GameObject* other = nullptr;
    AABB overlap;
    float mtx = 0, mty = 0;  // 최소 이동량
    bool collided = false;
};

// 충돌 감지
CollisionInfo checkCollision(GameObject& a, GameObject& b) {
    CollisionInfo info;
    AABB boundsA = a.getBounds();
    AABB boundsB = b.getBounds();

    if (boundsA.intersects(boundsB)) {
        info.collided = true;
        info.other = &b;
        info.overlap = boundsA.getOverlap(boundsB);
        boundsA.getMTV(boundsB, info.mtx, info.mty);
    }

    return info;
}

// 충돌 해결 (밀어내기)
void resolveCollision(GameObject& a, const CollisionInfo& info) {
    if (info.collided && info.other->solid) {
        a.move(info.mtx, info.mty);
        std::cout << a.name << " pushed by " << info.mtx << ", " << info.mty << std::endl;
    }
}

int main() {
    std::cout << "=== AABB 충돌 감지 ===" << std::endl;

    // 기본 AABB 테스트
    std::cout << "\n--- 기본 AABB ---" << std::endl;

    AABB box1(100, 100, 50, 50);
    AABB box2(130, 130, 50, 50);
    AABB box3(200, 200, 50, 50);

    box1.print("Box1");
    box2.print("Box2");
    box3.print("Box3");

    std::cout << "\nBox1 intersects Box2: " << box1.intersects(box2) << std::endl;
    std::cout << "Box1 intersects Box3: " << box1.intersects(box3) << std::endl;

    // 겹침 영역
    if (box1.intersects(box2)) {
        AABB overlap = box1.getOverlap(box2);
        overlap.print("Overlap");
    }

    // 점 포함
    std::cout << "\nBox1 contains (110, 110): " << box1.containsPoint(110, 110) << std::endl;
    std::cout << "Box1 contains (200, 200): " << box1.containsPoint(200, 200) << std::endl;

    // 게임 오브젝트 충돌
    std::cout << "\n--- 게임 오브젝트 충돌 ---" << std::endl;

    GameObject player("Player", 100, 100, 32, 48);
    GameObject wall("Wall", 120, 100, 50, 100);
    GameObject coin("Coin", 200, 100, 16, 16);
    coin.solid = false;  // 코인은 통과 가능

    // 충돌 검사
    CollisionInfo wallCollision = checkCollision(player, wall);
    CollisionInfo coinCollision = checkCollision(player, coin);

    if (wallCollision.collided) {
        std::cout << "Player collided with Wall!" << std::endl;
        std::cout << "  Overlap: " << wallCollision.overlap.width << "x"
                  << wallCollision.overlap.height << std::endl;
        std::cout << "  MTV: (" << wallCollision.mtx << ", " << wallCollision.mty << ")" << std::endl;

        // 충돌 해결
        resolveCollision(player, wallCollision);
        std::cout << "  New player position: (" << player.x << ", " << player.y << ")" << std::endl;
    }

    if (coinCollision.collided) {
        std::cout << "Player touched Coin (no push, not solid)" << std::endl;
    }

    // 여러 오브젝트 충돌
    std::cout << "\n--- 다중 오브젝트 충돌 ---" << std::endl;

    std::vector<GameObject> objects;
    objects.emplace_back("Block1", 50, 200, 100, 20);
    objects.emplace_back("Block2", 150, 180, 100, 20);
    objects.emplace_back("Block3", 250, 160, 100, 20);

    GameObject fallingPlayer("FallingPlayer", 100, 150, 32, 48);

    // 모든 블록과 충돌 검사
    for (auto& obj : objects) {
        CollisionInfo info = checkCollision(fallingPlayer, obj);
        if (info.collided) {
            std::cout << "Collision with " << obj.name << std::endl;
            resolveCollision(fallingPlayer, info);
        }
    }

    std::cout << "\n=== AABB 활용 ===" << std::endl;
    std::cout << "- 플랫포머: 바닥, 벽 충돌" << std::endl;
    std::cout << "- 슈팅: 총알-적 충돌" << std::endl;
    std::cout << "- RPG: 캐릭터-아이템 충돌" << std::endl;
    std::cout << "- 넓은 단계 충돌 감지 (broad phase)" << std::endl;

    std::cout << "\n=== AABB 장단점 ===" << std::endl;
    std::cout << "장점: 계산 빠름, 구현 간단" << std::endl;
    std::cout << "단점: 회전 불가, 정확도 낮음 (회전된 객체)" << std::endl;

    return 0;
}
