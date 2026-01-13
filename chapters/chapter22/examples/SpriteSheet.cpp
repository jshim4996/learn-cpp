/**
 * Chapter 22 - 스프라이트 시트
 *
 * 스프라이트 시트에서 개별 프레임 추출
 */
#include <iostream>
#include <vector>
#include <string>

// 스프라이트 프레임 정보
struct Frame {
    int x, y, width, height;
    float duration;  // 초 단위

    Frame(int x, int y, int w, int h, float dur = 0.1f)
        : x(x), y(y), width(w), height(h), duration(dur) {}
};

// 스프라이트 시트 클래스
class SpriteSheet {
private:
    std::string textureName;
    int textureWidth = 0;
    int textureHeight = 0;

    int frameWidth = 0;
    int frameHeight = 0;
    int columns = 0;
    int rows = 0;
    int totalFrames = 0;

public:
    SpriteSheet() = default;

    // 균일한 그리드 스프라이트 시트
    void loadGrid(const std::string& texture, int texW, int texH, int frameW, int frameH) {
        textureName = texture;
        textureWidth = texW;
        textureHeight = texH;
        frameWidth = frameW;
        frameHeight = frameH;

        columns = texW / frameW;
        rows = texH / frameH;
        totalFrames = columns * rows;

        std::cout << "SpriteSheet loaded: " << texture << std::endl;
        std::cout << "  Texture: " << texW << "x" << texH << std::endl;
        std::cout << "  Frame: " << frameW << "x" << frameH << std::endl;
        std::cout << "  Grid: " << columns << "x" << rows << " (" << totalFrames << " frames)" << std::endl;
    }

    // 인덱스로 프레임 영역 계산
    Frame getFrame(int index) const {
        if (index < 0 || index >= totalFrames) {
            return Frame(0, 0, frameWidth, frameHeight);
        }

        int col = index % columns;
        int row = index / columns;

        return Frame(
            col * frameWidth,
            row * frameHeight,
            frameWidth,
            frameHeight
        );
    }

    // 행/열로 프레임 영역 계산
    Frame getFrameAt(int col, int row) const {
        return Frame(
            col * frameWidth,
            row * frameHeight,
            frameWidth,
            frameHeight
        );
    }

    // 프레임 범위 추출
    std::vector<Frame> getFrameRange(int startIndex, int count) const {
        std::vector<Frame> frames;
        for (int i = 0; i < count; i++) {
            frames.push_back(getFrame(startIndex + i));
        }
        return frames;
    }

    // 행 전체 추출
    std::vector<Frame> getRow(int row) const {
        std::vector<Frame> frames;
        for (int col = 0; col < columns; col++) {
            frames.push_back(getFrameAt(col, row));
        }
        return frames;
    }

    int getFrameWidth() const { return frameWidth; }
    int getFrameHeight() const { return frameHeight; }
    int getColumns() const { return columns; }
    int getRows() const { return rows; }
    int getTotalFrames() const { return totalFrames; }
};

// 캐릭터 애니메이션 설정 (일반적인 구조)
class CharacterSpriteSheet {
public:
    SpriteSheet sheet;

    // 애니메이션 행 인덱스 (일반적인 배치)
    int idleRow = 0;
    int walkRow = 1;
    int runRow = 2;
    int jumpRow = 3;
    int attackRow = 4;
    int hurtRow = 5;
    int dieRow = 6;

    // 각 애니메이션의 프레임 수
    int idleFrames = 4;
    int walkFrames = 6;
    int runFrames = 8;
    int jumpFrames = 4;
    int attackFrames = 6;
    int hurtFrames = 2;
    int dieFrames = 4;

    void load(const std::string& texture, int texW, int texH, int frameW, int frameH) {
        sheet.loadGrid(texture, texW, texH, frameW, frameH);
    }

    std::vector<Frame> getIdleAnimation() const {
        std::vector<Frame> frames;
        for (int i = 0; i < idleFrames; i++) {
            frames.push_back(sheet.getFrameAt(i, idleRow));
        }
        return frames;
    }

    std::vector<Frame> getWalkAnimation() const {
        std::vector<Frame> frames;
        for (int i = 0; i < walkFrames; i++) {
            frames.push_back(sheet.getFrameAt(i, walkRow));
        }
        return frames;
    }

    std::vector<Frame> getRunAnimation() const {
        std::vector<Frame> frames;
        for (int i = 0; i < runFrames; i++) {
            frames.push_back(sheet.getFrameAt(i, runRow));
        }
        return frames;
    }

    std::vector<Frame> getAttackAnimation() const {
        std::vector<Frame> frames;
        for (int i = 0; i < attackFrames; i++) {
            frames.push_back(sheet.getFrameAt(i, attackRow));
        }
        return frames;
    }
};

void printFrames(const std::string& name, const std::vector<Frame>& frames) {
    std::cout << name << " (" << frames.size() << " frames):" << std::endl;
    for (size_t i = 0; i < frames.size(); i++) {
        const auto& f = frames[i];
        std::cout << "  [" << i << "] x=" << f.x << " y=" << f.y
                  << " w=" << f.width << " h=" << f.height << std::endl;
    }
}

int main() {
    std::cout << "=== 스프라이트 시트 ===" << std::endl;

    // 기본 스프라이트 시트
    SpriteSheet sheet;
    sheet.loadGrid("character.png", 512, 256, 64, 64);

    std::cout << "\n--- 개별 프레임 ---" << std::endl;
    Frame f0 = sheet.getFrame(0);
    Frame f5 = sheet.getFrame(5);
    std::cout << "Frame 0: (" << f0.x << ", " << f0.y << ")" << std::endl;
    std::cout << "Frame 5: (" << f5.x << ", " << f5.y << ")" << std::endl;

    std::cout << "\n--- 프레임 범위 ---" << std::endl;
    auto walkFrames = sheet.getFrameRange(8, 6);  // 8번부터 6개
    printFrames("Walk Animation", walkFrames);

    std::cout << "\n--- 행 추출 ---" << std::endl;
    auto row0 = sheet.getRow(0);
    printFrames("Row 0 (Idle)", row0);

    // 캐릭터 스프라이트 시트
    std::cout << "\n=== 캐릭터 스프라이트 시트 ===" << std::endl;

    CharacterSpriteSheet character;
    character.load("hero.png", 512, 448, 64, 64);
    character.idleFrames = 4;
    character.walkFrames = 6;
    character.attackFrames = 4;

    auto idleAnim = character.getIdleAnimation();
    auto walkAnim = character.getWalkAnimation();
    auto attackAnim = character.getAttackAnimation();

    printFrames("Idle", idleAnim);
    printFrames("Walk", walkAnim);
    printFrames("Attack", attackAnim);

    std::cout << "\n=== 스프라이트 시트 팁 ===" << std::endl;
    std::cout << "- 2의 거듭제곱 크기 권장 (512x512, 1024x1024)" << std::endl;
    std::cout << "- 같은 크기의 프레임으로 통일" << std::endl;
    std::cout << "- 행별로 애니메이션 분류" << std::endl;
    std::cout << "- 텍스처 아틀라스로 드로우콜 감소" << std::endl;

    return 0;
}
