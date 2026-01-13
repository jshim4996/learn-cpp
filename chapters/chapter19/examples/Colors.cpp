/**
 * Chapter 19 - 색상 설정
 *
 * SDL2 색상 시스템
 */
#include <iostream>
#include <cstdint>
#include <string>
#include <cmath>

// 색상 구조체
struct Color {
    uint8_t r, g, b, a;

    Color() : r(0), g(0), b(0), a(255) {}
    Color(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha = 255)
        : r(red), g(green), b(blue), a(alpha) {}

    // 16진수 색상 코드로 생성
    static Color fromHex(uint32_t hex) {
        return Color(
            (hex >> 16) & 0xFF,
            (hex >> 8) & 0xFF,
            hex & 0xFF
        );
    }

    // 16진수로 변환
    uint32_t toHex() const {
        return (r << 16) | (g << 8) | b;
    }

    // 문자열로 변환
    std::string toString() const {
        return "RGBA(" + std::to_string(r) + ", " + std::to_string(g) + ", "
               + std::to_string(b) + ", " + std::to_string(a) + ")";
    }

    // 색상 연산
    Color operator+(const Color& other) const {
        return Color(
            std::min(255, r + other.r),
            std::min(255, g + other.g),
            std::min(255, b + other.b),
            std::min(255, a + other.a)
        );
    }

    Color operator*(float scalar) const {
        return Color(
            std::min(255, (int)(r * scalar)),
            std::min(255, (int)(g * scalar)),
            std::min(255, (int)(b * scalar)),
            a
        );
    }

    // 알파 블렌딩
    Color blend(const Color& other, float t) const {
        return Color(
            r + (other.r - r) * t,
            g + (other.g - g) * t,
            b + (other.b - b) * t,
            a + (other.a - a) * t
        );
    }
};

// 사전 정의 색상
namespace Colors {
    const Color Black(0, 0, 0);
    const Color White(255, 255, 255);
    const Color Red(255, 0, 0);
    const Color Green(0, 255, 0);
    const Color Blue(0, 0, 255);
    const Color Yellow(255, 255, 0);
    const Color Cyan(0, 255, 255);
    const Color Magenta(255, 0, 255);
    const Color Orange(255, 165, 0);
    const Color Purple(128, 0, 128);
    const Color Pink(255, 192, 203);
    const Color Gray(128, 128, 128);
    const Color LightGray(192, 192, 192);
    const Color DarkGray(64, 64, 64);
    const Color Brown(139, 69, 19);

    // 게임용 색상
    const Color HealthRed(220, 20, 60);
    const Color ManaBlue(30, 144, 255);
    const Color GoldYellow(255, 215, 0);
    const Color PoisonGreen(50, 205, 50);
    const Color SkyBlue(135, 206, 235);
    const Color GrassGreen(34, 139, 34);

    // 투명
    const Color Transparent(0, 0, 0, 0);
}

// HSV에서 RGB로 변환
Color hsvToRgb(float h, float s, float v) {
    h = fmod(h, 360.0f);
    s = std::max(0.0f, std::min(1.0f, s));
    v = std::max(0.0f, std::min(1.0f, v));

    float c = v * s;
    float x = c * (1 - fabs(fmod(h / 60.0f, 2) - 1));
    float m = v - c;

    float r, g, b;

    if (h < 60) { r = c; g = x; b = 0; }
    else if (h < 120) { r = x; g = c; b = 0; }
    else if (h < 180) { r = 0; g = c; b = x; }
    else if (h < 240) { r = 0; g = x; b = c; }
    else if (h < 300) { r = x; g = 0; b = c; }
    else { r = c; g = 0; b = x; }

    return Color((r + m) * 255, (g + m) * 255, (b + m) * 255);
}

// 무지개 색상
Color rainbowColor(float t) {
    return hsvToRgb(t * 360.0f, 1.0f, 1.0f);
}

// 색상 팔레트
void printPalette() {
    std::cout << "\n=== 색상 팔레트 ===" << std::endl;
    std::cout << "Black:    " << Colors::Black.toString() << std::endl;
    std::cout << "White:    " << Colors::White.toString() << std::endl;
    std::cout << "Red:      " << Colors::Red.toString() << std::endl;
    std::cout << "Green:    " << Colors::Green.toString() << std::endl;
    std::cout << "Blue:     " << Colors::Blue.toString() << std::endl;
    std::cout << "Yellow:   " << Colors::Yellow.toString() << std::endl;
    std::cout << "Cyan:     " << Colors::Cyan.toString() << std::endl;
    std::cout << "Magenta:  " << Colors::Magenta.toString() << std::endl;
}

int main() {
    std::cout << "=== SDL2 색상 시스템 ===" << std::endl;

    // 기본 색상 생성
    Color myColor(100, 150, 200);
    std::cout << "My color: " << myColor.toString() << std::endl;

    // 16진수로 생성
    Color hexColor = Color::fromHex(0xFF5733);
    std::cout << "Hex #FF5733: " << hexColor.toString() << std::endl;
    std::cout << "Back to hex: 0x" << std::hex << hexColor.toHex() << std::dec << std::endl;

    printPalette();

    std::cout << "\n=== 게임용 색상 ===" << std::endl;
    std::cout << "HealthRed: " << Colors::HealthRed.toString() << std::endl;
    std::cout << "ManaBlue:  " << Colors::ManaBlue.toString() << std::endl;
    std::cout << "GoldYellow:" << Colors::GoldYellow.toString() << std::endl;

    std::cout << "\n=== 색상 연산 ===" << std::endl;

    // 색상 더하기
    Color mixed = Colors::Red + Colors::Blue;
    std::cout << "Red + Blue = " << mixed.toString() << std::endl;

    // 색상 밝기 조절
    Color darker = Colors::Red * 0.5f;
    std::cout << "Red * 0.5 = " << darker.toString() << std::endl;

    // 색상 블렌딩
    Color blended = Colors::Red.blend(Colors::Blue, 0.5f);
    std::cout << "Red blend Blue (0.5) = " << blended.toString() << std::endl;

    std::cout << "\n=== HSV 색상 ===" << std::endl;

    for (int h = 0; h < 360; h += 60) {
        Color c = hsvToRgb(h, 1.0f, 1.0f);
        std::cout << "H=" << h << ": " << c.toString() << std::endl;
    }

    std::cout << "\n=== 무지개 색상 ===" << std::endl;
    for (float t = 0; t < 1.0f; t += 0.2f) {
        Color c = rainbowColor(t);
        std::cout << "t=" << t << ": " << c.toString() << std::endl;
    }

    std::cout << "\n=== SDL2 색상 관련 함수 ===" << std::endl;
    std::cout << "SDL_SetRenderDrawColor(renderer, r, g, b, a): 그리기 색상 설정" << std::endl;
    std::cout << "SDL_SetTextureColorMod(texture, r, g, b): 텍스처 색상 변조" << std::endl;
    std::cout << "SDL_SetTextureAlphaMod(texture, a): 텍스처 알파 설정" << std::endl;

    std::cout << "\n=== 블렌딩 모드 ===" << std::endl;
    std::cout << "SDL_BLENDMODE_NONE: 블렌딩 없음" << std::endl;
    std::cout << "SDL_BLENDMODE_BLEND: 알파 블렌딩" << std::endl;
    std::cout << "SDL_BLENDMODE_ADD: 가산 블렌딩 (밝아짐)" << std::endl;
    std::cout << "SDL_BLENDMODE_MOD: 곱하기 블렌딩 (어두워짐)" << std::endl;

    return 0;
}
