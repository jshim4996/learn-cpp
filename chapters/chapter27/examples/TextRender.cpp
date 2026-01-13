/**
 * Chapter 27 - 텍스트 출력
 *
 * 폰트 로딩 및 텍스트 렌더링
 *
 * 컴파일: g++ -std=c++17 TextRender.cpp -o TextRender
 * 실제 사용 시: SDL2_ttf 또는 SFML Graphics 링크 필요
 */
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

// 색상
struct Color {
    uint8_t r, g, b, a;

    Color(uint8_t r = 255, uint8_t g = 255, uint8_t b = 255, uint8_t a = 255)
        : r(r), g(g), b(b), a(a) {}

    static Color white() { return Color(255, 255, 255); }
    static Color black() { return Color(0, 0, 0); }
    static Color red() { return Color(255, 0, 0); }
    static Color green() { return Color(0, 255, 0); }
    static Color blue() { return Color(0, 0, 255); }
    static Color yellow() { return Color(255, 255, 0); }
};

// 텍스트 정렬
enum class TextAlign {
    Left,
    Center,
    Right
};

// 폰트 스타일
enum class FontStyle {
    Normal,
    Bold,
    Italic,
    BoldItalic
};

// 폰트 정보
struct Font {
    std::string name;
    std::string filename;
    int size;
    FontStyle style = FontStyle::Normal;

    // 글리프 정보 (실제로는 텍스처 아틀라스)
    int lineHeight = 0;
    int baseline = 0;

    Font() = default;
    Font(const std::string& n, const std::string& file, int s)
        : name(n), filename(file), size(s) {
        lineHeight = static_cast<int>(s * 1.2f);
        baseline = static_cast<int>(s * 0.8f);
    }
};

// 텍스트 렌더러
class TextRenderer {
private:
    std::unordered_map<std::string, Font> fonts;
    std::string currentFont;

public:
    // 폰트 로드
    void loadFont(const std::string& name, const std::string& filename, int size) {
        fonts[name] = Font(name, filename, size);
        if (currentFont.empty()) {
            currentFont = name;
        }
        std::cout << "Loaded font: " << name << " (" << filename << ", " << size << "pt)" << std::endl;
    }

    // 현재 폰트 설정
    void setFont(const std::string& name) {
        if (fonts.find(name) != fonts.end()) {
            currentFont = name;
        }
    }

    // 텍스트 너비 계산
    int measureWidth(const std::string& text) const {
        if (fonts.find(currentFont) == fonts.end()) return 0;
        const auto& font = fonts.at(currentFont);
        // 대략적인 계산 (실제로는 각 글리프 너비 합산)
        return static_cast<int>(text.length() * font.size * 0.6f);
    }

    // 텍스트 높이
    int getLineHeight() const {
        if (fonts.find(currentFont) == fonts.end()) return 0;
        return fonts.at(currentFont).lineHeight;
    }

    // 기본 텍스트 렌더링
    void drawText(const std::string& text, int x, int y, const Color& color = Color::white()) {
        std::cout << "DrawText: \"" << text << "\" at (" << x << ", " << y << ")"
                  << " color=(" << (int)color.r << "," << (int)color.g << "," << (int)color.b << ")"
                  << " font=" << currentFont << std::endl;
    }

    // 정렬된 텍스트 렌더링
    void drawTextAligned(const std::string& text, int x, int y, int width,
                         TextAlign align, const Color& color = Color::white()) {
        int textWidth = measureWidth(text);
        int drawX = x;

        switch (align) {
            case TextAlign::Left:
                drawX = x;
                break;
            case TextAlign::Center:
                drawX = x + (width - textWidth) / 2;
                break;
            case TextAlign::Right:
                drawX = x + width - textWidth;
                break;
        }

        std::cout << "DrawTextAligned: \"" << text << "\" at (" << drawX << ", " << y << ")";
        std::cout << " align=";
        switch (align) {
            case TextAlign::Left: std::cout << "Left"; break;
            case TextAlign::Center: std::cout << "Center"; break;
            case TextAlign::Right: std::cout << "Right"; break;
        }
        std::cout << std::endl;
    }

    // 멀티라인 텍스트
    void drawTextMultiline(const std::string& text, int x, int y, int maxWidth,
                           const Color& color = Color::white()) {
        std::cout << "DrawTextMultiline at (" << x << ", " << y << ") maxWidth=" << maxWidth << std::endl;

        std::vector<std::string> lines;
        std::string currentLine;
        std::string word;

        // 단어 단위로 줄바꿈
        for (char c : text) {
            if (c == ' ' || c == '\n') {
                if (!word.empty()) {
                    std::string testLine = currentLine.empty() ? word : currentLine + " " + word;
                    if (measureWidth(testLine) <= maxWidth) {
                        currentLine = testLine;
                    } else {
                        if (!currentLine.empty()) {
                            lines.push_back(currentLine);
                        }
                        currentLine = word;
                    }
                    word.clear();
                }
                if (c == '\n') {
                    lines.push_back(currentLine);
                    currentLine.clear();
                }
            } else {
                word += c;
            }
        }

        // 마지막 단어와 줄 처리
        if (!word.empty()) {
            std::string testLine = currentLine.empty() ? word : currentLine + " " + word;
            if (measureWidth(testLine) <= maxWidth) {
                currentLine = testLine;
            } else {
                lines.push_back(currentLine);
                currentLine = word;
            }
        }
        if (!currentLine.empty()) {
            lines.push_back(currentLine);
        }

        // 각 줄 렌더링
        int lineHeight = getLineHeight();
        for (size_t i = 0; i < lines.size(); i++) {
            std::cout << "  Line " << i << ": \"" << lines[i] << "\" at y=" << (y + i * lineHeight) << std::endl;
        }
    }

    // 그림자 텍스트
    void drawTextWithShadow(const std::string& text, int x, int y,
                            const Color& color, const Color& shadowColor,
                            int shadowOffsetX = 2, int shadowOffsetY = 2) {
        std::cout << "DrawTextWithShadow: \"" << text << "\"" << std::endl;
        std::cout << "  Shadow at (" << (x + shadowOffsetX) << ", " << (y + shadowOffsetY) << ")" << std::endl;
        std::cout << "  Text at (" << x << ", " << y << ")" << std::endl;
    }

    // 외곽선 텍스트
    void drawTextWithOutline(const std::string& text, int x, int y,
                             const Color& color, const Color& outlineColor, int thickness = 1) {
        std::cout << "DrawTextWithOutline: \"" << text << "\"" << std::endl;
        std::cout << "  Outline thickness=" << thickness << std::endl;

        // 8방향 외곽선 (실제 구현)
        for (int ox = -thickness; ox <= thickness; ox++) {
            for (int oy = -thickness; oy <= thickness; oy++) {
                if (ox != 0 || oy != 0) {
                    // drawText(text, x + ox, y + oy, outlineColor);
                }
            }
        }
        // drawText(text, x, y, color);
    }
};

// 타이핑 효과
class TypewriterText {
private:
    std::string fullText;
    std::string displayText;
    float charDelay = 0.05f;  // 글자당 딜레이
    float timer = 0;
    int currentChar = 0;
    bool complete = false;

public:
    void start(const std::string& text, float delay = 0.05f) {
        fullText = text;
        displayText.clear();
        charDelay = delay;
        timer = 0;
        currentChar = 0;
        complete = false;
        std::cout << "TypewriterText started: \"" << text << "\"" << std::endl;
    }

    void update(float deltaTime) {
        if (complete) return;

        timer += deltaTime;
        while (timer >= charDelay && currentChar < static_cast<int>(fullText.length())) {
            displayText += fullText[currentChar];
            currentChar++;
            timer -= charDelay;
            std::cout << "TypewriterText: \"" << displayText << "\"" << std::endl;
        }

        if (currentChar >= static_cast<int>(fullText.length())) {
            complete = true;
            std::cout << "TypewriterText complete!" << std::endl;
        }
    }

    void skip() {
        displayText = fullText;
        currentChar = fullText.length();
        complete = true;
    }

    const std::string& getText() const { return displayText; }
    bool isComplete() const { return complete; }
};

int main() {
    std::cout << "=== 텍스트 출력 ===" << std::endl;

    TextRenderer textRenderer;

    // 폰트 로드
    std::cout << "\n--- 폰트 로드 ---" << std::endl;
    textRenderer.loadFont("default", "fonts/arial.ttf", 24);
    textRenderer.loadFont("title", "fonts/impact.ttf", 48);
    textRenderer.loadFont("small", "fonts/arial.ttf", 16);

    // 기본 텍스트
    std::cout << "\n--- 기본 텍스트 ---" << std::endl;
    textRenderer.setFont("default");
    textRenderer.drawText("Hello, World!", 100, 100);
    textRenderer.drawText("Score: 12345", 100, 130, Color::yellow());

    // 정렬
    std::cout << "\n--- 텍스트 정렬 ---" << std::endl;
    textRenderer.drawTextAligned("Left Aligned", 0, 200, 400, TextAlign::Left);
    textRenderer.drawTextAligned("Center Aligned", 0, 230, 400, TextAlign::Center);
    textRenderer.drawTextAligned("Right Aligned", 0, 260, 400, TextAlign::Right);

    // 멀티라인
    std::cout << "\n--- 멀티라인 텍스트 ---" << std::endl;
    std::string longText = "This is a long text that should be wrapped across multiple lines automatically.";
    textRenderer.drawTextMultiline(longText, 50, 300, 200);

    // 효과
    std::cout << "\n--- 텍스트 효과 ---" << std::endl;
    textRenderer.drawTextWithShadow("Shadow Text", 100, 400, Color::white(), Color::black(), 2, 2);
    textRenderer.drawTextWithOutline("Outline Text", 100, 450, Color::white(), Color::red(), 2);

    // 타이핑 효과
    std::cout << "\n--- 타이핑 효과 ---" << std::endl;
    TypewriterText typewriter;
    typewriter.start("Welcome to the game!", 0.1f);

    float dt = 0.15f;
    for (int i = 0; i < 15 && !typewriter.isComplete(); i++) {
        typewriter.update(dt);
    }

    std::cout << "\n=== 텍스트 렌더링 팁 ===" << std::endl;
    std::cout << "- 자주 사용하는 텍스트는 텍스처로 캐싱" << std::endl;
    std::cout << "- 비트맵 폰트: 성능 좋음, 확대 시 픽셀화" << std::endl;
    std::cout << "- TTF 폰트: 유연함, 렌더링 비용 높음" << std::endl;
    std::cout << "- SDF 폰트: 확대/축소에 강함" << std::endl;

    std::cout << "\n=== UI 텍스트 사용 예 ===" << std::endl;
    std::cout << "- 점수, HP: 자주 변경, 캐싱 또는 비트맵" << std::endl;
    std::cout << "- 대화창: 타이핑 효과" << std::endl;
    std::cout << "- 메뉴: 정렬, 외곽선" << std::endl;
    std::cout << "- 타이틀: 큰 폰트, 그림자" << std::endl;

    return 0;
}
