/**
 * Chapter 26 - 효과음 재생
 *
 * SFX(Sound Effects) 관리 및 재생 시스템
 *
 * 컴파일: g++ -std=c++17 SFX.cpp -o SFX
 * 실제 사용 시: SDL2_mixer 또는 SFML Audio 링크 필요
 */
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <queue>
#include <cmath>
#include <memory>

// 효과음 데이터
struct SoundEffect {
    std::string name;
    std::string filename;
    float duration;     // 초 단위
    float baseVolume = 1.0f;

    SoundEffect() = default;
    SoundEffect(const std::string& n, const std::string& file, float dur)
        : name(n), filename(file), duration(dur) {}
};

// 재생 중인 사운드 인스턴스
struct SoundInstance {
    std::string soundName;
    int channel;
    float volume;
    float pan;          // -1.0 (왼쪽) ~ 1.0 (오른쪽)
    float pitch = 1.0f;
    float timer = 0;
    float duration;
    bool playing = true;
};

// 3D 위치 (2D 게임에서의 공간 오디오용)
struct AudioPosition {
    float x, y;
};

// 효과음 관리자
class SFXManager {
private:
    std::unordered_map<std::string, SoundEffect> sounds;
    std::vector<SoundInstance> activeInstances;

    float masterVolume = 1.0f;
    int maxChannels = 16;  // 동시 재생 가능 채널 수

    // 리스너 (플레이어) 위치
    AudioPosition listenerPos = {0, 0};
    float maxDistance = 500.0f;  // 사운드 들리는 최대 거리

public:
    // 사운드 로드
    void loadSound(const std::string& name, const std::string& filename, float duration) {
        sounds[name] = SoundEffect(name, filename, duration);
        std::cout << "Loaded SFX: " << name << " (" << filename << ")" << std::endl;
    }

    // 기본 재생
    int play(const std::string& name, float volume = 1.0f) {
        if (sounds.find(name) == sounds.end()) {
            std::cout << "SFX not found: " << name << std::endl;
            return -1;
        }

        if (activeInstances.size() >= static_cast<size_t>(maxChannels)) {
            // 가장 오래된 사운드 제거
            removeOldestInstance();
        }

        int channel = activeInstances.size();
        SoundInstance instance;
        instance.soundName = name;
        instance.channel = channel;
        instance.volume = volume * masterVolume;
        instance.pan = 0;  // 중앙
        instance.duration = sounds[name].duration;

        activeInstances.push_back(instance);

        std::cout << "Playing SFX: " << name << " on channel " << channel
                  << " (vol: " << (instance.volume * 100) << "%)" << std::endl;

        return channel;
    }

    // 패닝(좌우 밸런스)과 함께 재생
    int playPanned(const std::string& name, float pan, float volume = 1.0f) {
        int channel = play(name, volume);
        if (channel >= 0) {
            setPan(channel, pan);
        }
        return channel;
    }

    // 위치 기반 재생 (2D 공간 오디오)
    int playAtPosition(const std::string& name, float x, float y, float volume = 1.0f) {
        // 거리 계산
        float dx = x - listenerPos.x;
        float dy = y - listenerPos.y;
        float distance = std::sqrt(dx * dx + dy * dy);

        // 거리에 따른 볼륨 감쇠
        float distanceVolume = 1.0f - std::min(1.0f, distance / maxDistance);
        float finalVolume = volume * distanceVolume;

        if (finalVolume < 0.01f) {
            // 너무 멀어서 안 들림
            return -1;
        }

        // 좌우 패닝 계산
        float pan = std::max(-1.0f, std::min(1.0f, dx / maxDistance));

        std::cout << "Positional SFX: " << name << " at (" << x << ", " << y << ")"
                  << " distance=" << distance << " pan=" << pan << std::endl;

        return playPanned(name, pan, finalVolume);
    }

    // 피치 변경과 함께 재생 (랜덤 변형에 유용)
    int playWithPitch(const std::string& name, float pitch, float volume = 1.0f) {
        int channel = play(name, volume);
        if (channel >= 0) {
            setPitch(channel, pitch);
        }
        return channel;
    }

    // 채널 제어
    void setPan(int channel, float pan) {
        if (channel >= 0 && channel < static_cast<int>(activeInstances.size())) {
            activeInstances[channel].pan = std::max(-1.0f, std::min(1.0f, pan));
            std::cout << "Channel " << channel << " pan: " << activeInstances[channel].pan << std::endl;
        }
    }

    void setPitch(int channel, float pitch) {
        if (channel >= 0 && channel < static_cast<int>(activeInstances.size())) {
            activeInstances[channel].pitch = std::max(0.5f, std::min(2.0f, pitch));
            std::cout << "Channel " << channel << " pitch: " << activeInstances[channel].pitch << std::endl;
        }
    }

    void stopChannel(int channel) {
        if (channel >= 0 && channel < static_cast<int>(activeInstances.size())) {
            activeInstances[channel].playing = false;
            std::cout << "Channel " << channel << " stopped" << std::endl;
        }
    }

    // 전체 제어
    void setMasterVolume(float vol) {
        masterVolume = std::max(0.0f, std::min(1.0f, vol));
        std::cout << "SFX master volume: " << (masterVolume * 100) << "%" << std::endl;
    }

    void stopAll() {
        for (auto& instance : activeInstances) {
            instance.playing = false;
        }
        std::cout << "All SFX stopped" << std::endl;
    }

    // 리스너 위치 설정
    void setListenerPosition(float x, float y) {
        listenerPos = {x, y};
    }

    // 업데이트 (매 프레임)
    void update(float deltaTime) {
        for (auto& instance : activeInstances) {
            if (!instance.playing) continue;

            instance.timer += deltaTime * instance.pitch;

            if (instance.timer >= instance.duration) {
                instance.playing = false;
            }
        }

        // 완료된 인스턴스 정리
        activeInstances.erase(
            std::remove_if(activeInstances.begin(), activeInstances.end(),
                [](const SoundInstance& i) { return !i.playing; }),
            activeInstances.end()
        );
    }

    // 상태 출력
    void printStatus() const {
        std::cout << "Active SFX: " << activeInstances.size() << "/" << maxChannels << std::endl;
        for (const auto& instance : activeInstances) {
            std::cout << "  Ch" << instance.channel << ": " << instance.soundName
                      << " (" << instance.timer << "/" << instance.duration << "s)"
                      << " vol=" << (instance.volume * 100) << "%"
                      << " pan=" << instance.pan << std::endl;
        }
    }

private:
    void removeOldestInstance() {
        if (!activeInstances.empty()) {
            std::cout << "Channel limit reached, removing oldest sound" << std::endl;
            activeInstances.erase(activeInstances.begin());
        }
    }
};

int main() {
    std::cout << "=== 효과음 재생 ===" << std::endl;

    SFXManager sfx;

    // 효과음 로드
    std::cout << "\n--- 효과음 로드 ---" << std::endl;
    sfx.loadSound("jump", "sfx/jump.wav", 0.3f);
    sfx.loadSound("shoot", "sfx/shoot.wav", 0.2f);
    sfx.loadSound("explosion", "sfx/explosion.wav", 1.0f);
    sfx.loadSound("coin", "sfx/coin.wav", 0.4f);
    sfx.loadSound("hit", "sfx/hit.wav", 0.25f);
    sfx.loadSound("footstep", "sfx/footstep.wav", 0.15f);

    // 기본 재생
    std::cout << "\n--- 기본 재생 ---" << std::endl;
    sfx.play("jump");
    sfx.play("coin", 0.7f);

    // 업데이트 시뮬레이션
    sfx.printStatus();
    sfx.update(0.1f);
    sfx.printStatus();

    // 패닝 재생
    std::cout << "\n--- 패닝 재생 ---" << std::endl;
    sfx.playPanned("shoot", -0.8f);  // 왼쪽에서
    sfx.playPanned("explosion", 0.5f);  // 오른쪽에서

    sfx.printStatus();

    // 위치 기반 재생
    std::cout << "\n--- 위치 기반 재생 ---" << std::endl;
    sfx.setListenerPosition(400, 300);  // 플레이어 위치

    sfx.playAtPosition("explosion", 500, 300);  // 가까운 오른쪽
    sfx.playAtPosition("hit", 100, 300);        // 가까운 왼쪽
    sfx.playAtPosition("coin", 900, 500);       // 멀리

    // 피치 변형 (발소리 변화)
    std::cout << "\n--- 피치 변형 ---" << std::endl;
    sfx.playWithPitch("footstep", 0.9f);
    sfx.playWithPitch("footstep", 1.0f);
    sfx.playWithPitch("footstep", 1.1f);

    // 마스터 볼륨
    std::cout << "\n--- 마스터 볼륨 ---" << std::endl;
    sfx.setMasterVolume(0.5f);
    sfx.play("jump");

    // 시간 경과 시뮬레이션
    std::cout << "\n--- 시간 경과 ---" << std::endl;
    for (int i = 0; i < 10; i++) {
        sfx.update(0.1f);
        if (i % 3 == 0) {
            std::cout << "t=" << (i * 0.1f) << "s: ";
            sfx.printStatus();
        }
    }

    // 전체 정지
    std::cout << "\n--- 전체 정지 ---" << std::endl;
    sfx.play("explosion");
    sfx.play("shoot");
    sfx.printStatus();
    sfx.stopAll();
    sfx.printStatus();

    std::cout << "\n=== SFX 활용 팁 ===" << std::endl;
    std::cout << "- 같은 효과음 연속 재생 시 피치 변형" << std::endl;
    std::cout << "- 거리에 따른 볼륨 감쇠" << std::endl;
    std::cout << "- 채널 수 제한으로 성능 관리" << std::endl;
    std::cout << "- UI 사운드는 항상 중앙(pan=0)" << std::endl;

    std::cout << "\n=== 권장 포맷 ===" << std::endl;
    std::cout << "- WAV (권장, 로딩 빠름)" << std::endl;
    std::cout << "- OGG (파일 작음)" << std::endl;
    std::cout << "- 샘플레이트: 44100Hz 또는 22050Hz" << std::endl;

    return 0;
}
