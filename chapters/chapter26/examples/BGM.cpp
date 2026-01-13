/**
 * Chapter 26 - 배경음악 재생
 *
 * BGM 관리 및 재생 시스템
 *
 * 컴파일: g++ -std=c++17 BGM.cpp -o BGM
 * 실제 사용 시: SDL2_mixer 또는 SFML Audio 링크 필요
 */
#include <iostream>
#include <string>
#include <unordered_map>
#include <memory>

// 음악 상태
enum class MusicState {
    Stopped,
    Playing,
    Paused,
    FadingIn,
    FadingOut
};

std::string stateToString(MusicState state) {
    switch (state) {
        case MusicState::Stopped: return "Stopped";
        case MusicState::Playing: return "Playing";
        case MusicState::Paused: return "Paused";
        case MusicState::FadingIn: return "FadingIn";
        case MusicState::FadingOut: return "FadingOut";
    }
    return "Unknown";
}

// 음악 트랙 정보
struct MusicTrack {
    std::string name;
    std::string filename;
    float duration = 0;  // 초 단위
    bool looping = true;

    MusicTrack() = default;
    MusicTrack(const std::string& n, const std::string& file, float dur)
        : name(n), filename(file), duration(dur) {}
};

// 배경음악 관리자
class BGMManager {
private:
    std::unordered_map<std::string, MusicTrack> tracks;
    std::string currentTrack;
    MusicState state = MusicState::Stopped;

    float volume = 1.0f;        // 0.0 ~ 1.0
    float targetVolume = 1.0f;
    float fadeTime = 0;
    float fadeTimer = 0;

    // 시뮬레이션용
    float playbackPosition = 0;

public:
    // 트랙 로드
    void loadTrack(const std::string& name, const std::string& filename, float duration) {
        tracks[name] = MusicTrack(name, filename, duration);
        std::cout << "Loaded BGM: " << name << " (" << filename << ", " << duration << "s)" << std::endl;
    }

    // 재생
    void play(const std::string& name, bool loop = true) {
        if (tracks.find(name) == tracks.end()) {
            std::cout << "BGM not found: " << name << std::endl;
            return;
        }

        if (currentTrack == name && state == MusicState::Playing) {
            std::cout << "Already playing: " << name << std::endl;
            return;
        }

        currentTrack = name;
        tracks[name].looping = loop;
        state = MusicState::Playing;
        playbackPosition = 0;

        std::cout << "Playing BGM: " << name << (loop ? " (looping)" : " (once)") << std::endl;
    }

    // 정지
    void stop() {
        if (state == MusicState::Stopped) return;

        state = MusicState::Stopped;
        playbackPosition = 0;
        std::cout << "BGM stopped" << std::endl;
    }

    // 일시정지
    void pause() {
        if (state == MusicState::Playing) {
            state = MusicState::Paused;
            std::cout << "BGM paused at " << playbackPosition << "s" << std::endl;
        }
    }

    // 재개
    void resume() {
        if (state == MusicState::Paused) {
            state = MusicState::Playing;
            std::cout << "BGM resumed from " << playbackPosition << "s" << std::endl;
        }
    }

    // 페이드 인
    void fadeIn(const std::string& name, float duration, bool loop = true) {
        if (tracks.find(name) == tracks.end()) return;

        currentTrack = name;
        tracks[name].looping = loop;
        state = MusicState::FadingIn;
        playbackPosition = 0;

        volume = 0;
        targetVolume = 1.0f;
        fadeTime = duration;
        fadeTimer = 0;

        std::cout << "Fading in BGM: " << name << " over " << duration << "s" << std::endl;
    }

    // 페이드 아웃
    void fadeOut(float duration) {
        if (state == MusicState::Stopped) return;

        state = MusicState::FadingOut;
        targetVolume = 0;
        fadeTime = duration;
        fadeTimer = 0;

        std::cout << "Fading out BGM over " << duration << "s" << std::endl;
    }

    // 크로스페이드 (현재 곡 페이드 아웃, 새 곡 페이드 인)
    void crossfade(const std::string& name, float duration, bool loop = true) {
        std::cout << "Crossfading to: " << name << std::endl;
        // 실제 구현에서는 두 트랙을 동시에 재생하며 볼륨 조절
        fadeOut(duration * 0.5f);
        // 타이머로 fadeIn 예약 (시뮬레이션에서는 간단히 처리)
    }

    // 볼륨 설정
    void setVolume(float vol) {
        volume = std::max(0.0f, std::min(1.0f, vol));
        std::cout << "BGM volume: " << (volume * 100) << "%" << std::endl;
    }

    float getVolume() const { return volume; }

    // 업데이트 (매 프레임)
    void update(float deltaTime) {
        if (state == MusicState::Stopped) return;

        // 페이드 처리
        if (state == MusicState::FadingIn || state == MusicState::FadingOut) {
            fadeTimer += deltaTime;
            float t = fadeTimer / fadeTime;

            if (t >= 1.0f) {
                volume = targetVolume;
                if (state == MusicState::FadingIn) {
                    state = MusicState::Playing;
                    std::cout << "Fade in complete" << std::endl;
                } else {
                    state = MusicState::Stopped;
                    std::cout << "Fade out complete" << std::endl;
                }
            } else {
                // 선형 보간
                float startVol = (state == MusicState::FadingIn) ? 0 : 1.0f;
                volume = startVol + (targetVolume - startVol) * t;
            }
        }

        // 재생 위치 업데이트
        if (state == MusicState::Playing || state == MusicState::FadingIn) {
            playbackPosition += deltaTime;

            // 트랙 정보 확인
            if (tracks.find(currentTrack) != tracks.end()) {
                const auto& track = tracks[currentTrack];

                if (playbackPosition >= track.duration) {
                    if (track.looping) {
                        playbackPosition = 0;
                        std::cout << "BGM looped: " << currentTrack << std::endl;
                    } else {
                        state = MusicState::Stopped;
                        std::cout << "BGM finished: " << currentTrack << std::endl;
                    }
                }
            }
        }
    }

    // 상태 정보
    MusicState getState() const { return state; }
    std::string getCurrentTrack() const { return currentTrack; }
    float getPlaybackPosition() const { return playbackPosition; }

    void printStatus() const {
        std::cout << "BGM Status: " << stateToString(state);
        if (!currentTrack.empty()) {
            std::cout << " | Track: " << currentTrack;
            std::cout << " | Position: " << playbackPosition << "s";
        }
        std::cout << " | Volume: " << (volume * 100) << "%" << std::endl;
    }
};

int main() {
    std::cout << "=== 배경음악 재생 ===" << std::endl;

    BGMManager bgm;

    // 트랙 로드
    std::cout << "\n--- 트랙 로드 ---" << std::endl;
    bgm.loadTrack("title", "music/title.ogg", 120.0f);
    bgm.loadTrack("stage1", "music/stage1.ogg", 180.0f);
    bgm.loadTrack("boss", "music/boss.ogg", 90.0f);
    bgm.loadTrack("gameover", "music/gameover.ogg", 10.0f);

    // 기본 재생
    std::cout << "\n--- 기본 재생 ---" << std::endl;
    bgm.play("title");
    bgm.printStatus();

    // 시뮬레이션
    float dt = 0.5f;
    for (int i = 0; i < 5; i++) {
        bgm.update(dt);
        bgm.printStatus();
    }

    // 일시정지/재개
    std::cout << "\n--- 일시정지/재개 ---" << std::endl;
    bgm.pause();
    bgm.printStatus();

    bgm.update(dt);
    bgm.printStatus();

    bgm.resume();
    bgm.printStatus();

    // 볼륨 조절
    std::cout << "\n--- 볼륨 조절 ---" << std::endl;
    bgm.setVolume(0.5f);
    bgm.setVolume(0.8f);

    // 페이드 인
    std::cout << "\n--- 페이드 인 ---" << std::endl;
    bgm.stop();
    bgm.fadeIn("stage1", 2.0f);

    for (int i = 0; i < 6; i++) {
        bgm.update(0.5f);
        bgm.printStatus();
    }

    // 페이드 아웃
    std::cout << "\n--- 페이드 아웃 ---" << std::endl;
    bgm.fadeOut(1.5f);

    for (int i = 0; i < 5; i++) {
        bgm.update(0.5f);
        bgm.printStatus();
    }

    // 한 번만 재생
    std::cout << "\n--- 한 번만 재생 ---" << std::endl;
    bgm.play("gameover", false);  // 루프 안 함

    for (int i = 0; i < 25; i++) {
        bgm.update(0.5f);
        if (i % 5 == 0) bgm.printStatus();
    }

    std::cout << "\n=== BGM 활용 팁 ===" << std::endl;
    std::cout << "- 씬 전환 시 크로스페이드" << std::endl;
    std::cout << "- 보스전 시작 시 페이드 인" << std::endl;
    std::cout << "- 일시정지 메뉴에서 볼륨 낮춤" << std::endl;
    std::cout << "- 게임오버 곡은 루프 안 함" << std::endl;

    std::cout << "\n=== 권장 포맷 ===" << std::endl;
    std::cout << "- OGG Vorbis (권장)" << std::endl;
    std::cout << "- MP3 (호환성)" << std::endl;
    std::cout << "- WAV (무손실, 파일 큼)" << std::endl;

    return 0;
}
