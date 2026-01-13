/**
 * Chapter 20 - 스프라이트 출력
 *
 * 텍스처를 화면에 그리기
 */
#include <iostream>
#include <string>

// SDL2 사각형 구조체 시뮬레이션
struct Rect {
    int x, y, w, h;
};

// 스프라이트 클래스
class Sprite {
public:
    // 텍스처 정보
    // SDL_Texture* texture = nullptr;
    std::string textureName;
    int textureWidth = 0;
    int textureHeight = 0;

    // 소스 사각형 (텍스처의 어느 부분을 그릴지)
    Rect srcRect = {0, 0, 0, 0};
    bool useFullTexture = true;

    // 대상 사각형 (화면의 어디에 그릴지)
    Rect dstRect = {0, 0, 0, 0};

    // 변환
    float x = 0, y = 0;
    float scaleX = 1.0f, scaleY = 1.0f;
    float rotation = 0;  // 도(degrees)

    // 플립
    bool flipH = false;
    bool flipV = false;

    // 색상 변조
    int colorR = 255, colorG = 255, colorB = 255;
    int alpha = 255;

    // 원점 (회전 중심)
    int pivotX = 0, pivotY = 0;

    Sprite() = default;

    Sprite(const std::string& texName, int w, int h)
        : textureName(texName), textureWidth(w), textureHeight(h) {
        srcRect = {0, 0, w, h};
        dstRect = {0, 0, w, h};
        pivotX = w / 2;
        pivotY = h / 2;
    }

    // 위치 설정
    void setPosition(float newX, float newY) {
        x = newX;
        y = newY;
        dstRect.x = static_cast<int>(x);
        dstRect.y = static_cast<int>(y);
    }

    // 크기 설정
    void setSize(int w, int h) {
        dstRect.w = w;
        dstRect.h = h;
        pivotX = w / 2;
        pivotY = h / 2;
    }

    // 스케일 설정
    void setScale(float sx, float sy) {
        scaleX = sx;
        scaleY = sy;
        dstRect.w = static_cast<int>(textureWidth * scaleX);
        dstRect.h = static_cast<int>(textureHeight * scaleY);
    }

    // 회전 설정
    void setRotation(float degrees) {
        rotation = degrees;
    }

    // 소스 사각형 설정 (스프라이트 시트용)
    void setSourceRect(int sx, int sy, int sw, int sh) {
        srcRect = {sx, sy, sw, sh};
        useFullTexture = false;
    }

    // 색상 변조
    void setColor(int r, int g, int b) {
        colorR = r;
        colorG = g;
        colorB = b;
    }

    // 투명도
    void setAlpha(int a) {
        alpha = a;
    }

    // 그리기 (시뮬레이션)
    void draw() const {
        std::cout << "Draw sprite '" << textureName << "':" << std::endl;
        std::cout << "  Position: (" << x << ", " << y << ")" << std::endl;
        std::cout << "  Size: " << dstRect.w << "x" << dstRect.h << std::endl;
        std::cout << "  Scale: (" << scaleX << ", " << scaleY << ")" << std::endl;
        std::cout << "  Rotation: " << rotation << " degrees" << std::endl;
        std::cout << "  Flip: H=" << flipH << ", V=" << flipV << std::endl;
        std::cout << "  Color: RGB(" << colorR << "," << colorG << "," << colorB << ") A=" << alpha << std::endl;

        /*
        // 실제 SDL2 코드
        // 색상/알파 변조
        SDL_SetTextureColorMod(texture, colorR, colorG, colorB);
        SDL_SetTextureAlphaMod(texture, alpha);

        // 플립 플래그
        SDL_RendererFlip flip = SDL_FLIP_NONE;
        if (flipH && flipV) flip = (SDL_RendererFlip)(SDL_FLIP_HORIZONTAL | SDL_FLIP_VERTICAL);
        else if (flipH) flip = SDL_FLIP_HORIZONTAL;
        else if (flipV) flip = SDL_FLIP_VERTICAL;

        // 원점
        SDL_Point center = {pivotX, pivotY};

        // 그리기
        if (useFullTexture) {
            SDL_RenderCopyEx(renderer, texture, nullptr, &dstRect, rotation, &center, flip);
        } else {
            SDL_RenderCopyEx(renderer, texture, &srcRect, &dstRect, rotation, &center, flip);
        }
        */
    }
};

int main() {
    std::cout << "=== SDL2 스프라이트 출력 ===" << std::endl;

    // 기본 스프라이트
    std::cout << "\n--- 기본 스프라이트 ---" << std::endl;
    Sprite player("player.png", 64, 64);
    player.setPosition(100, 200);
    player.draw();

    // 스케일 적용
    std::cout << "\n--- 스케일 2배 ---" << std::endl;
    Sprite enemy("enemy.png", 32, 32);
    enemy.setPosition(300, 200);
    enemy.setScale(2.0f, 2.0f);
    enemy.draw();

    // 회전
    std::cout << "\n--- 45도 회전 ---" << std::endl;
    Sprite arrow("arrow.png", 32, 8);
    arrow.setPosition(400, 200);
    arrow.setRotation(45);
    arrow.draw();

    // 플립
    std::cout << "\n--- 수평 플립 ---" << std::endl;
    Sprite flipped("player.png", 64, 64);
    flipped.setPosition(500, 200);
    flipped.flipH = true;
    flipped.draw();

    // 색상 변조
    std::cout << "\n--- 색상 변조 (빨간색) ---" << std::endl;
    Sprite tinted("player.png", 64, 64);
    tinted.setPosition(100, 300);
    tinted.setColor(255, 100, 100);
    tinted.draw();

    // 반투명
    std::cout << "\n--- 반투명 (50%) ---" << std::endl;
    Sprite transparent("ghost.png", 64, 64);
    transparent.setPosition(200, 300);
    transparent.setAlpha(128);
    transparent.draw();

    // 스프라이트 시트에서 일부분
    std::cout << "\n--- 스프라이트 시트 (32x32 중 첫 번째 프레임) ---" << std::endl;
    Sprite frame("spritesheet.png", 128, 128);
    frame.setSourceRect(0, 0, 32, 32);  // 첫 번째 32x32 영역
    frame.setPosition(300, 300);
    frame.draw();

    std::cout << "\n=== SDL2 렌더링 함수 ===" << std::endl;
    std::cout << "SDL_RenderCopy: 기본 텍스처 그리기" << std::endl;
    std::cout << "SDL_RenderCopyEx: 회전, 플립 포함 그리기" << std::endl;
    std::cout << "SDL_SetTextureColorMod: 색상 변조" << std::endl;
    std::cout << "SDL_SetTextureAlphaMod: 알파 변조" << std::endl;
    std::cout << "SDL_SetTextureBlendMode: 블렌딩 모드" << std::endl;

    std::cout << "\n=== 플립 옵션 ===" << std::endl;
    std::cout << "SDL_FLIP_NONE: 플립 없음" << std::endl;
    std::cout << "SDL_FLIP_HORIZONTAL: 수평 반전" << std::endl;
    std::cout << "SDL_FLIP_VERTICAL: 수직 반전" << std::endl;

    return 0;
}
