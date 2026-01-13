/**
 * Chapter 19 - 도형 그리기
 *
 * SDL2로 기본 도형 그리기
 */
#include <iostream>
#include <cmath>
#include <vector>

const float PI = 3.14159265f;

// 간단한 도형 그리기 유틸리티 (개념 설명용)
namespace Shapes {

    // 점 그리기
    void drawPoint(int x, int y) {
        std::cout << "Point(" << x << ", " << y << ")" << std::endl;
        // SDL_RenderDrawPoint(renderer, x, y);
    }

    // 선 그리기
    void drawLine(int x1, int y1, int x2, int y2) {
        std::cout << "Line(" << x1 << "," << y1 << " -> " << x2 << "," << y2 << ")" << std::endl;
        // SDL_RenderDrawLine(renderer, x1, y1, x2, y2);
    }

    // 사각형 테두리
    void drawRect(int x, int y, int w, int h) {
        std::cout << "Rect outline at (" << x << "," << y << ") " << w << "x" << h << std::endl;
        /*
        SDL_Rect rect = {x, y, w, h};
        SDL_RenderDrawRect(renderer, &rect);
        */
    }

    // 사각형 채우기
    void fillRect(int x, int y, int w, int h) {
        std::cout << "Rect filled at (" << x << "," << y << ") " << w << "x" << h << std::endl;
        /*
        SDL_Rect rect = {x, y, w, h};
        SDL_RenderFillRect(renderer, &rect);
        */
    }

    // 원 그리기 (SDL2 기본 제공 안 함 - 직접 구현)
    void drawCircle(int centerX, int centerY, int radius) {
        std::cout << "Circle at (" << centerX << "," << centerY << ") r=" << radius << std::endl;

        // 중점 원 알고리즘 (Midpoint Circle Algorithm)
        /*
        int x = radius;
        int y = 0;
        int radiusError = 1 - x;

        while (x >= y) {
            SDL_RenderDrawPoint(renderer, centerX + x, centerY + y);
            SDL_RenderDrawPoint(renderer, centerX + y, centerY + x);
            SDL_RenderDrawPoint(renderer, centerX - y, centerY + x);
            SDL_RenderDrawPoint(renderer, centerX - x, centerY + y);
            SDL_RenderDrawPoint(renderer, centerX - x, centerY - y);
            SDL_RenderDrawPoint(renderer, centerX - y, centerY - x);
            SDL_RenderDrawPoint(renderer, centerX + y, centerY - x);
            SDL_RenderDrawPoint(renderer, centerX + x, centerY - y);

            y++;
            if (radiusError < 0) {
                radiusError += 2 * y + 1;
            } else {
                x--;
                radiusError += 2 * (y - x + 1);
            }
        }
        */
    }

    // 원 채우기
    void fillCircle(int centerX, int centerY, int radius) {
        std::cout << "Circle filled at (" << centerX << "," << centerY << ") r=" << radius << std::endl;

        /*
        for (int y = -radius; y <= radius; y++) {
            int width = (int)std::sqrt(radius * radius - y * y);
            SDL_RenderDrawLine(renderer,
                centerX - width, centerY + y,
                centerX + width, centerY + y);
        }
        */
    }

    // 다각형 그리기
    void drawPolygon(const std::vector<std::pair<int,int>>& points) {
        std::cout << "Polygon with " << points.size() << " points" << std::endl;

        if (points.size() < 2) return;

        /*
        for (size_t i = 0; i < points.size(); i++) {
            size_t next = (i + 1) % points.size();
            SDL_RenderDrawLine(renderer,
                points[i].first, points[i].second,
                points[next].first, points[next].second);
        }
        */
    }

    // 삼각형
    void drawTriangle(int x1, int y1, int x2, int y2, int x3, int y3) {
        std::cout << "Triangle: (" << x1 << "," << y1 << ") ("
                  << x2 << "," << y2 << ") (" << x3 << "," << y3 << ")" << std::endl;

        /*
        SDL_RenderDrawLine(renderer, x1, y1, x2, y2);
        SDL_RenderDrawLine(renderer, x2, y2, x3, y3);
        SDL_RenderDrawLine(renderer, x3, y3, x1, y1);
        */
    }

    // 타원
    void drawEllipse(int centerX, int centerY, int rx, int ry) {
        std::cout << "Ellipse at (" << centerX << "," << centerY << ") rx=" << rx << " ry=" << ry << std::endl;

        /*
        for (int angle = 0; angle < 360; angle++) {
            float rad = angle * PI / 180.0f;
            int x = centerX + (int)(rx * cos(rad));
            int y = centerY + (int)(ry * sin(rad));
            SDL_RenderDrawPoint(renderer, x, y);
        }
        */
    }

    // 호 (Arc)
    void drawArc(int centerX, int centerY, int radius, int startAngle, int endAngle) {
        std::cout << "Arc at (" << centerX << "," << centerY << ") r=" << radius
                  << " from " << startAngle << " to " << endAngle << " degrees" << std::endl;

        /*
        for (int angle = startAngle; angle <= endAngle; angle++) {
            float rad = angle * PI / 180.0f;
            int x = centerX + (int)(radius * cos(rad));
            int y = centerY + (int)(radius * sin(rad));
            SDL_RenderDrawPoint(renderer, x, y);
        }
        */
    }

    // 그리드 그리기
    void drawGrid(int startX, int startY, int cellSize, int cols, int rows) {
        std::cout << "Grid " << cols << "x" << rows << " cells (size " << cellSize << ")" << std::endl;

        /*
        // 세로선
        for (int i = 0; i <= cols; i++) {
            int x = startX + i * cellSize;
            SDL_RenderDrawLine(renderer, x, startY, x, startY + rows * cellSize);
        }

        // 가로선
        for (int i = 0; i <= rows; i++) {
            int y = startY + i * cellSize;
            SDL_RenderDrawLine(renderer, startX, y, startX + cols * cellSize, y);
        }
        */
    }
}

int main() {
    std::cout << "=== SDL2 도형 그리기 예제 ===" << std::endl;

    std::cout << "\n--- 기본 도형 ---" << std::endl;
    Shapes::drawPoint(100, 100);
    Shapes::drawLine(0, 0, 100, 100);
    Shapes::drawRect(50, 50, 100, 80);
    Shapes::fillRect(200, 50, 100, 80);

    std::cout << "\n--- 원과 타원 ---" << std::endl;
    Shapes::drawCircle(200, 200, 50);
    Shapes::fillCircle(350, 200, 30);
    Shapes::drawEllipse(500, 200, 60, 30);

    std::cout << "\n--- 다각형 ---" << std::endl;
    Shapes::drawTriangle(100, 300, 150, 250, 200, 300);

    std::vector<std::pair<int,int>> hexagon = {
        {300, 280}, {330, 260}, {360, 280},
        {360, 320}, {330, 340}, {300, 320}
    };
    Shapes::drawPolygon(hexagon);

    std::cout << "\n--- 호와 그리드 ---" << std::endl;
    Shapes::drawArc(500, 350, 40, 0, 180);
    Shapes::drawGrid(50, 400, 32, 10, 5);

    std::cout << "\n=== SDL2 도형 그리기 함수 ===" << std::endl;
    std::cout << "SDL_RenderDrawPoint: 점" << std::endl;
    std::cout << "SDL_RenderDrawPoints: 여러 점" << std::endl;
    std::cout << "SDL_RenderDrawLine: 선" << std::endl;
    std::cout << "SDL_RenderDrawLines: 연결된 선" << std::endl;
    std::cout << "SDL_RenderDrawRect: 사각형 테두리" << std::endl;
    std::cout << "SDL_RenderFillRect: 사각형 채우기" << std::endl;
    std::cout << "SDL_RenderDrawRects: 여러 사각형 테두리" << std::endl;
    std::cout << "SDL_RenderFillRects: 여러 사각형 채우기" << std::endl;

    std::cout << "\n=== 게임에서 도형 활용 ===" << std::endl;
    std::cout << "- 디버그 충돌 박스 표시" << std::endl;
    std::cout << "- 미니맵 그리기" << std::endl;
    std::cout << "- UI 요소 (버튼, 슬라이더)" << std::endl;
    std::cout << "- 파티클 효과" << std::endl;
    std::cout << "- 조준선, 궤적 표시" << std::endl;

    return 0;
}
