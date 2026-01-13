/**
 * Chapter 27 - 체력바/점수
 *
 * 게임 UI: 체력바, 점수, 상태 표시
 *
 * 컴파일: g++ -std=c++17 HealthBar.cpp -o HealthBar
 */
#include <iostream>
#include <string>
#include <cmath>
#include <algorithm>
#include <vector>

// 색상
struct Color {
    uint8_t r, g, b, a;

    Color(uint8_t r = 255, uint8_t g = 255, uint8_t b = 255, uint8_t a = 255)
        : r(r), g(g), b(b), a(a) {}

    static Color red() { return Color(255, 0, 0); }
    static Color green() { return Color(0, 255, 0); }
    static Color yellow() { return Color(255, 255, 0); }
    static Color white() { return Color(255, 255, 255); }
    static Color gray() { return Color(128, 128, 128); }
    static Color black() { return Color(0, 0, 0); }

    static Color lerp(const Color& a, const Color& b, float t) {
        return Color(
            a.r + (b.r - a.r) * t,
            a.g + (b.g - a.g) * t,
            a.b + (b.b - a.b) * t,
            a.a + (b.a - a.a) * t
        );
    }
};

// 기본 체력바
class HealthBar {
protected:
    float x, y;
    float width, height;
    float maxHealth;
    float currentHealth;
    float displayHealth;  // 부드러운 변화용

    Color backgroundColor = Color::gray();
    Color foregroundColor = Color::green();
    Color borderColor = Color::white();

public:
    HealthBar(float x, float y, float w, float h, float maxHP)
        : x(x), y(y), width(w), height(h), maxHealth(maxHP),
          currentHealth(maxHP), displayHealth(maxHP) {}

    virtual void setHealth(float hp) {
        currentHealth = std::max(0.0f, std::min(maxHP(), hp));
    }

    void damage(float amount) {
        setHealth(currentHealth - amount);
    }

    void heal(float amount) {
        setHealth(currentHealth + amount);
    }

    float maxHP() const { return maxHealth; }
    float getHealth() const { return currentHealth; }
    float getHealthPercent() const { return currentHealth / maxHealth; }

    virtual void update(float deltaTime) {
        // 부드러운 체력바 변화
        float diff = currentHealth - displayHealth;
        displayHealth += diff * 5.0f * deltaTime;

        // 체력에 따른 색상 변화
        float percent = displayHealth / maxHealth;
        if (percent > 0.5f) {
            foregroundColor = Color::green();
        } else if (percent > 0.25f) {
            foregroundColor = Color::yellow();
        } else {
            foregroundColor = Color::red();
        }
    }

    virtual void render() const {
        float percent = displayHealth / maxHealth;
        float fillWidth = width * percent;

        std::cout << "HealthBar at (" << x << ", " << y << "):" << std::endl;
        std::cout << "  Background: " << width << "x" << height << std::endl;
        std::cout << "  Fill: " << fillWidth << "x" << height;
        std::cout << " (" << (percent * 100) << "%)" << std::endl;
        std::cout << "  HP: " << currentHealth << "/" << maxHealth << std::endl;

        // ASCII 시각화
        int barLength = 20;
        int filled = static_cast<int>(barLength * percent);
        std::cout << "  [";
        for (int i = 0; i < barLength; i++) {
            if (i < filled) std::cout << "#";
            else std::cout << "-";
        }
        std::cout << "]" << std::endl;
    }
};

// 세그먼트 체력바 (하트 등)
class SegmentedHealthBar : public HealthBar {
private:
    int segments;  // 총 세그먼트 수
    float healthPerSegment;

public:
    SegmentedHealthBar(float x, float y, float w, float h, int segs, float maxHP)
        : HealthBar(x, y, w, h, maxHP), segments(segs) {
        healthPerSegment = maxHP / segments;
    }

    void render() const override {
        int fullSegments = static_cast<int>(currentHealth / healthPerSegment);
        float partialFill = std::fmod(currentHealth, healthPerSegment) / healthPerSegment;

        std::cout << "SegmentedHealthBar:" << std::endl;
        std::cout << "  Segments: " << fullSegments << "/" << segments;
        if (fullSegments < segments && partialFill > 0) {
            std::cout << " + " << (partialFill * 100) << "% partial";
        }
        std::cout << std::endl;

        // ASCII 시각화 (하트 스타일)
        std::cout << "  ";
        for (int i = 0; i < segments; i++) {
            if (i < fullSegments) {
                std::cout << "<3 ";  // 가득 찬 하트
            } else if (i == fullSegments && partialFill > 0) {
                std::cout << "<. ";  // 반 하트
            } else {
                std::cout << ".. ";  // 빈 하트
            }
        }
        std::cout << std::endl;
    }
};

// 보스 체력바 (여러 페이즈)
class BossHealthBar : public HealthBar {
private:
    int phases;
    int currentPhase;
    std::vector<Color> phaseColors;

public:
    BossHealthBar(float x, float y, float w, float h, float maxHP, int numPhases)
        : HealthBar(x, y, w, h, maxHP * numPhases), phases(numPhases), currentPhase(numPhases) {
        phaseColors = {Color::red(), Color(255, 165, 0), Color::yellow()};
    }

    void update(float deltaTime) override {
        HealthBar::update(deltaTime);

        // 현재 페이즈 계산
        float healthPerPhase = maxHealth / phases;
        currentPhase = static_cast<int>(std::ceil(currentHealth / healthPerPhase));
        currentPhase = std::max(0, std::min(phases, currentPhase));
    }

    void render() const override {
        float healthPerPhase = maxHealth / phases;
        float phaseHealth = std::fmod(currentHealth, healthPerPhase);
        if (currentHealth > 0 && phaseHealth == 0) {
            phaseHealth = healthPerPhase;
        }
        float phasePercent = phaseHealth / healthPerPhase;

        std::cout << "BossHealthBar:" << std::endl;
        std::cout << "  Phase: " << currentPhase << "/" << phases << std::endl;
        std::cout << "  Total HP: " << currentHealth << "/" << maxHealth << std::endl;
        std::cout << "  Phase HP: " << (phasePercent * 100) << "%" << std::endl;

        // ASCII 시각화
        int barLength = 30;
        int filled = static_cast<int>(barLength * phasePercent);
        std::cout << "  Phase " << currentPhase << ": [";
        for (int i = 0; i < barLength; i++) {
            if (i < filled) std::cout << "=";
            else std::cout << " ";
        }
        std::cout << "]" << std::endl;
    }

    int getPhase() const { return currentPhase; }
};

// 점수 표시
class ScoreDisplay {
private:
    int score = 0;
    int displayScore = 0;
    int highScore = 0;
    int combo = 0;
    float comboTimer = 0;
    float comboTimeout = 2.0f;

public:
    void addScore(int points) {
        combo++;
        int comboBonus = static_cast<int>(points * (1 + combo * 0.1f));
        score += comboBonus;
        comboTimer = comboTimeout;

        std::cout << "Score +" << comboBonus << " (combo x" << combo << ")" << std::endl;
    }

    void update(float deltaTime) {
        // 부드러운 점수 증가
        if (displayScore < score) {
            int diff = score - displayScore;
            displayScore += std::max(1, diff / 10);
        }

        // 콤보 타이머
        if (combo > 0) {
            comboTimer -= deltaTime;
            if (comboTimer <= 0) {
                std::cout << "Combo reset!" << std::endl;
                combo = 0;
            }
        }

        // 하이스코어 갱신
        if (score > highScore) {
            highScore = score;
        }
    }

    void render() const {
        std::cout << "Score: " << displayScore;
        if (displayScore != score) {
            std::cout << " -> " << score;
        }
        std::cout << std::endl;

        if (combo > 1) {
            std::cout << "Combo: x" << combo << " (" << comboTimer << "s)" << std::endl;
        }

        std::cout << "High Score: " << highScore << std::endl;
    }

    int getScore() const { return score; }
    int getCombo() const { return combo; }
};

// 쿨다운/스킬 아이콘
class CooldownIcon {
private:
    std::string skillName;
    float maxCooldown;
    float currentCooldown = 0;
    bool ready = true;

public:
    CooldownIcon(const std::string& name, float cooldown)
        : skillName(name), maxCooldown(cooldown) {}

    void use() {
        if (ready) {
            currentCooldown = maxCooldown;
            ready = false;
            std::cout << skillName << " used! Cooldown: " << maxCooldown << "s" << std::endl;
        } else {
            std::cout << skillName << " not ready! " << currentCooldown << "s remaining" << std::endl;
        }
    }

    void update(float deltaTime) {
        if (!ready) {
            currentCooldown -= deltaTime;
            if (currentCooldown <= 0) {
                currentCooldown = 0;
                ready = true;
                std::cout << skillName << " ready!" << std::endl;
            }
        }
    }

    void render() const {
        float percent = ready ? 1.0f : (1.0f - currentCooldown / maxCooldown);
        std::cout << "[" << skillName << "] ";
        if (ready) {
            std::cout << "READY";
        } else {
            std::cout << static_cast<int>(percent * 100) << "% (" << currentCooldown << "s)";
        }
        std::cout << std::endl;
    }

    bool isReady() const { return ready; }
};

int main() {
    std::cout << "=== 체력바/점수 ===" << std::endl;

    // 기본 체력바
    std::cout << "\n--- 기본 체력바 ---" << std::endl;
    HealthBar playerHP(10, 10, 200, 20, 100);
    playerHP.render();

    playerHP.damage(30);
    playerHP.update(0.5f);
    playerHP.render();

    playerHP.damage(50);
    playerHP.update(0.5f);
    playerHP.render();

    // 세그먼트 체력바
    std::cout << "\n--- 세그먼트 체력바 (하트) ---" << std::endl;
    SegmentedHealthBar hearts(10, 10, 150, 30, 5, 100);
    hearts.render();

    hearts.damage(35);
    hearts.render();

    hearts.damage(20);
    hearts.render();

    // 보스 체력바
    std::cout << "\n--- 보스 체력바 ---" << std::endl;
    BossHealthBar bossHP(100, 50, 400, 30, 1000, 3);
    bossHP.render();

    bossHP.damage(500);
    bossHP.update(0.1f);
    bossHP.render();

    bossHP.damage(800);
    bossHP.update(0.1f);
    bossHP.render();

    // 점수 표시
    std::cout << "\n--- 점수 표시 ---" << std::endl;
    ScoreDisplay score;

    score.addScore(100);
    score.update(0.1f);
    score.render();

    score.addScore(100);
    score.addScore(100);
    score.update(0.1f);
    score.render();

    // 콤보 타임아웃
    score.update(2.5f);
    score.render();

    // 쿨다운 아이콘
    std::cout << "\n--- 쿨다운 아이콘 ---" << std::endl;
    CooldownIcon fireball("Fireball", 3.0f);
    CooldownIcon heal("Heal", 10.0f);

    fireball.render();
    fireball.use();
    fireball.render();

    fireball.use();  // 쿨다운 중

    fireball.update(1.5f);
    fireball.render();

    fireball.update(2.0f);
    fireball.render();

    std::cout << "\n=== UI 디자인 팁 ===" << std::endl;
    std::cout << "- 체력 감소 시 빨간색 경고" << std::endl;
    std::cout << "- 부드러운 애니메이션 (lerp)" << std::endl;
    std::cout << "- 데미지 숫자 팝업" << std::endl;
    std::cout << "- 쿨다운은 원형 표시가 직관적" << std::endl;

    return 0;
}
