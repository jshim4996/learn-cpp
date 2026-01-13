/**
 * Chapter 22 - 프레임 애니메이션
 *
 * 스프라이트 애니메이션 시스템
 */
#include <iostream>
#include <vector>
#include <string>

// 프레임 정보
struct AnimFrame {
    int x, y, width, height;
    float duration;  // 이 프레임의 지속 시간

    AnimFrame(int x, int y, int w, int h, float dur = 0.1f)
        : x(x), y(y), width(w), height(h), duration(dur) {}
};

// 애니메이션 클래스
class Animation {
private:
    std::string name;
    std::vector<AnimFrame> frames;
    float totalDuration = 0;

    int currentFrame = 0;
    float timer = 0;
    bool playing = false;
    bool looping = true;
    float speed = 1.0f;

public:
    Animation(const std::string& n = "") : name(n) {}

    // 프레임 추가
    void addFrame(const AnimFrame& frame) {
        frames.push_back(frame);
        totalDuration += frame.duration;
    }

    // 균일 프레임 추가 (스프라이트 시트에서)
    void addFramesFromGrid(int startX, int startY, int frameWidth, int frameHeight,
                           int count, float frameDuration) {
        for (int i = 0; i < count; i++) {
            frames.emplace_back(startX + i * frameWidth, startY,
                                frameWidth, frameHeight, frameDuration);
            totalDuration += frameDuration;
        }
    }

    // 재생 제어
    void play() {
        playing = true;
    }

    void pause() {
        playing = false;
    }

    void stop() {
        playing = false;
        currentFrame = 0;
        timer = 0;
    }

    void reset() {
        currentFrame = 0;
        timer = 0;
    }

    // 업데이트
    void update(float deltaTime) {
        if (!playing || frames.empty()) return;

        timer += deltaTime * speed;

        // 현재 프레임 지속 시간 초과?
        while (timer >= frames[currentFrame].duration) {
            timer -= frames[currentFrame].duration;
            currentFrame++;

            // 마지막 프레임 도달
            if (currentFrame >= static_cast<int>(frames.size())) {
                if (looping) {
                    currentFrame = 0;
                } else {
                    currentFrame = frames.size() - 1;
                    playing = false;
                    break;
                }
            }
        }
    }

    // 현재 프레임 가져오기
    const AnimFrame& getCurrentFrame() const {
        return frames[currentFrame];
    }

    int getCurrentFrameIndex() const { return currentFrame; }
    bool isPlaying() const { return playing; }
    bool isFinished() const { return !looping && currentFrame >= static_cast<int>(frames.size()) - 1 && !playing; }

    void setLooping(bool loop) { looping = loop; }
    void setSpeed(float s) { speed = s; }

    const std::string& getName() const { return name; }
    size_t getFrameCount() const { return frames.size(); }
    float getTotalDuration() const { return totalDuration; }
};

// 애니메이션 플레이어 (여러 애니메이션 관리)
class AnimationPlayer {
private:
    std::vector<Animation> animations;
    int currentAnimIndex = -1;
    std::string textureName;

public:
    AnimationPlayer(const std::string& texture) : textureName(texture) {}

    void addAnimation(const Animation& anim) {
        animations.push_back(anim);
    }

    void play(const std::string& animName, bool resetIfSame = false) {
        for (size_t i = 0; i < animations.size(); i++) {
            if (animations[i].getName() == animName) {
                if (currentAnimIndex != static_cast<int>(i) || resetIfSame) {
                    if (currentAnimIndex >= 0) {
                        animations[currentAnimIndex].stop();
                    }
                    currentAnimIndex = i;
                    animations[currentAnimIndex].reset();
                    animations[currentAnimIndex].play();
                    std::cout << "Playing animation: " << animName << std::endl;
                }
                return;
            }
        }
        std::cout << "Animation not found: " << animName << std::endl;
    }

    void update(float deltaTime) {
        if (currentAnimIndex >= 0) {
            animations[currentAnimIndex].update(deltaTime);
        }
    }

    Animation* getCurrentAnimation() {
        if (currentAnimIndex >= 0) {
            return &animations[currentAnimIndex];
        }
        return nullptr;
    }

    const AnimFrame* getCurrentFrame() const {
        if (currentAnimIndex >= 0) {
            return &animations[currentAnimIndex].getCurrentFrame();
        }
        return nullptr;
    }
};

int main() {
    std::cout << "=== 프레임 애니메이션 ===" << std::endl;

    // 단일 애니메이션 테스트
    std::cout << "\n--- 단일 애니메이션 ---" << std::endl;

    Animation walkAnim("walk");
    walkAnim.addFramesFromGrid(0, 64, 64, 64, 6, 0.1f);  // 6프레임, 각 0.1초
    walkAnim.setLooping(true);
    walkAnim.play();

    std::cout << "Walk animation: " << walkAnim.getFrameCount() << " frames, "
              << walkAnim.getTotalDuration() << "s total" << std::endl;

    // 프레임 진행 시뮬레이션
    float dt = 0.05f;  // 50ms per update
    for (int i = 0; i < 20; i++) {
        walkAnim.update(dt);
        const auto& frame = walkAnim.getCurrentFrame();
        std::cout << "t=" << (i * dt) << "s: Frame " << walkAnim.getCurrentFrameIndex()
                  << " (x=" << frame.x << ")" << std::endl;
    }

    // 애니메이션 플레이어 테스트
    std::cout << "\n--- 애니메이션 플레이어 ---" << std::endl;

    AnimationPlayer player("character.png");

    // 애니메이션 추가
    Animation idle("idle");
    idle.addFramesFromGrid(0, 0, 64, 64, 4, 0.2f);
    idle.setLooping(true);
    player.addAnimation(idle);

    Animation walk("walk");
    walk.addFramesFromGrid(0, 64, 64, 64, 6, 0.1f);
    walk.setLooping(true);
    player.addAnimation(walk);

    Animation attack("attack");
    attack.addFramesFromGrid(0, 128, 64, 64, 4, 0.08f);
    attack.setLooping(false);  // 공격은 한 번만
    player.addAnimation(attack);

    Animation jump("jump");
    jump.addFramesFromGrid(0, 192, 64, 64, 4, 0.15f);
    jump.setLooping(false);
    player.addAnimation(jump);

    // 상태 전환 시뮬레이션
    std::cout << "\n상태 전환 시뮬레이션:" << std::endl;

    player.play("idle");
    for (int i = 0; i < 5; i++) {
        player.update(0.1f);
    }

    player.play("walk");
    for (int i = 0; i < 10; i++) {
        player.update(0.05f);
    }

    player.play("attack");
    for (int i = 0; i < 10; i++) {
        player.update(0.05f);
        auto* anim = player.getCurrentAnimation();
        if (anim && anim->isFinished()) {
            std::cout << "Attack finished!" << std::endl;
            player.play("idle");
            break;
        }
    }

    // 속도 변경
    std::cout << "\n--- 애니메이션 속도 ---" << std::endl;
    Animation speedTest("speed_test");
    speedTest.addFramesFromGrid(0, 0, 32, 32, 4, 0.1f);
    speedTest.setLooping(true);
    speedTest.play();

    std::cout << "Normal speed (1.0x):" << std::endl;
    speedTest.setSpeed(1.0f);
    for (int i = 0; i < 8; i++) {
        speedTest.update(0.05f);
        std::cout << "  Frame: " << speedTest.getCurrentFrameIndex() << std::endl;
    }

    std::cout << "Double speed (2.0x):" << std::endl;
    speedTest.reset();
    speedTest.setSpeed(2.0f);
    for (int i = 0; i < 8; i++) {
        speedTest.update(0.05f);
        std::cout << "  Frame: " << speedTest.getCurrentFrameIndex() << std::endl;
    }

    std::cout << "\n=== 애니메이션 팁 ===" << std::endl;
    std::cout << "- Idle: 루프, 느린 속도" << std::endl;
    std::cout << "- Walk/Run: 루프, 이동 속도와 동기화" << std::endl;
    std::cout << "- Attack: 비루프, 완료 후 idle로 전환" << std::endl;
    std::cout << "- Jump: 비루프 또는 공중에서 특정 프레임 유지" << std::endl;
    std::cout << "- Death: 비루프, 마지막 프레임 유지" << std::endl;

    return 0;
}
