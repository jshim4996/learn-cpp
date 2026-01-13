/**
 * Chapter 19 - 렌더러 생성
 *
 * SDL2 렌더링 시스템 이해
 */
#include <iostream>
#include <string>
#include <vector>

// 렌더러 타입
enum class RendererType {
    Software,
    Hardware,  // GPU 가속
    OpenGL,
    Vulkan,
    DirectX
};

// 렌더러 설정
struct RendererConfig {
    RendererType type = RendererType::Hardware;
    bool vsync = true;
    bool targetTexture = false;  // 텍스처에 렌더링
    int logicalWidth = 0;        // 논리적 해상도
    int logicalHeight = 0;
};

// 간단한 렌더러 래퍼 클래스
class Renderer {
private:
    // SDL_Renderer* renderer = nullptr;
    // SDL_Window* window = nullptr;
    RendererConfig config;
    bool initialized = false;

    // 현재 색상
    int r = 0, g = 0, b = 0, a = 255;

public:
    bool init(const RendererConfig& cfg) {
        config = cfg;

        std::cout << "=== 렌더러 초기화 ===" << std::endl;

        std::string typeName;
        switch (config.type) {
            case RendererType::Software: typeName = "Software"; break;
            case RendererType::Hardware: typeName = "Hardware (GPU)"; break;
            case RendererType::OpenGL: typeName = "OpenGL"; break;
            case RendererType::Vulkan: typeName = "Vulkan"; break;
            case RendererType::DirectX: typeName = "DirectX"; break;
        }

        std::cout << "렌더러 타입: " << typeName << std::endl;
        std::cout << "VSync: " << (config.vsync ? "켜짐" : "꺼짐") << std::endl;

        /*
        // SDL2 렌더러 플래그
        Uint32 flags = 0;

        switch (config.type) {
            case RendererType::Software:
                flags = SDL_RENDERER_SOFTWARE;
                break;
            case RendererType::Hardware:
                flags = SDL_RENDERER_ACCELERATED;
                break;
        }

        if (config.vsync) {
            flags |= SDL_RENDERER_PRESENTVSYNC;
        }
        if (config.targetTexture) {
            flags |= SDL_RENDERER_TARGETTEXTURE;
        }

        renderer = SDL_CreateRenderer(window, -1, flags);
        if (renderer == nullptr) {
            std::cerr << "렌더러 생성 실패: " << SDL_GetError() << std::endl;
            return false;
        }

        // 논리적 해상도 설정 (해상도 독립적)
        if (config.logicalWidth > 0 && config.logicalHeight > 0) {
            SDL_RenderSetLogicalSize(renderer, config.logicalWidth, config.logicalHeight);
        }
        */

        initialized = true;
        return true;
    }

    void setColor(int red, int green, int blue, int alpha = 255) {
        r = red; g = green; b = blue; a = alpha;
        std::cout << "  색상 설정: RGBA(" << r << ", " << g << ", " << b << ", " << a << ")" << std::endl;
        // SDL_SetRenderDrawColor(renderer, r, g, b, a);
    }

    void clear() {
        std::cout << "  화면 클리어" << std::endl;
        // SDL_RenderClear(renderer);
    }

    void present() {
        std::cout << "  화면 표시 (Present)" << std::endl;
        // SDL_RenderPresent(renderer);
    }

    // 기본 도형 그리기
    void drawPoint(int x, int y) {
        std::cout << "  점 그리기: (" << x << ", " << y << ")" << std::endl;
        // SDL_RenderDrawPoint(renderer, x, y);
    }

    void drawLine(int x1, int y1, int x2, int y2) {
        std::cout << "  선 그리기: (" << x1 << "," << y1 << ") -> (" << x2 << "," << y2 << ")" << std::endl;
        // SDL_RenderDrawLine(renderer, x1, y1, x2, y2);
    }

    void drawRect(int x, int y, int w, int h) {
        std::cout << "  사각형 그리기: (" << x << "," << y << ") " << w << "x" << h << std::endl;
        /*
        SDL_Rect rect = {x, y, w, h};
        SDL_RenderDrawRect(renderer, &rect);
        */
    }

    void fillRect(int x, int y, int w, int h) {
        std::cout << "  사각형 채우기: (" << x << "," << y << ") " << w << "x" << h << std::endl;
        /*
        SDL_Rect rect = {x, y, w, h};
        SDL_RenderFillRect(renderer, &rect);
        */
    }

    // 뷰포트 설정
    void setViewport(int x, int y, int w, int h) {
        std::cout << "  뷰포트 설정: (" << x << "," << y << ") " << w << "x" << h << std::endl;
        /*
        SDL_Rect viewport = {x, y, w, h};
        SDL_RenderSetViewport(renderer, &viewport);
        */
    }

    void resetViewport() {
        std::cout << "  뷰포트 초기화" << std::endl;
        // SDL_RenderSetViewport(renderer, nullptr);
    }

    // 스케일 설정
    void setScale(float scaleX, float scaleY) {
        std::cout << "  스케일 설정: (" << scaleX << ", " << scaleY << ")" << std::endl;
        // SDL_RenderSetScale(renderer, scaleX, scaleY);
    }

    void destroy() {
        if (initialized) {
            std::cout << "렌더러 해제" << std::endl;
            // SDL_DestroyRenderer(renderer);
            initialized = false;
        }
    }
};

int main() {
    std::cout << "=== SDL2 렌더러 예제 ===" << std::endl;

    Renderer renderer;

    RendererConfig config;
    config.type = RendererType::Hardware;
    config.vsync = true;

    renderer.init(config);

    std::cout << "\n=== 렌더링 과정 ===" << std::endl;

    // 1. 색상 설정
    renderer.setColor(0, 0, 0, 255);  // 검정

    // 2. 화면 클리어
    renderer.clear();

    // 3. 객체 그리기
    renderer.setColor(255, 0, 0, 255);  // 빨강
    renderer.fillRect(100, 100, 50, 50);

    renderer.setColor(0, 255, 0, 255);  // 초록
    renderer.drawRect(200, 100, 50, 50);

    renderer.setColor(0, 0, 255, 255);  // 파랑
    renderer.drawLine(100, 200, 300, 200);

    // 4. 화면 표시
    renderer.present();

    std::cout << "\n=== 뷰포트 사용 ===" << std::endl;

    // 화면을 4분할
    renderer.setViewport(0, 0, 400, 300);
    renderer.setColor(255, 255, 0, 128);
    renderer.fillRect(0, 0, 400, 300);

    renderer.resetViewport();

    std::cout << "\n=== SDL2 렌더러 플래그 ===" << std::endl;
    std::cout << "SDL_RENDERER_SOFTWARE: CPU 렌더링" << std::endl;
    std::cout << "SDL_RENDERER_ACCELERATED: GPU 가속" << std::endl;
    std::cout << "SDL_RENDERER_PRESENTVSYNC: VSync 활성화" << std::endl;
    std::cout << "SDL_RENDERER_TARGETTEXTURE: 텍스처에 렌더링 가능" << std::endl;

    renderer.destroy();

    return 0;
}
