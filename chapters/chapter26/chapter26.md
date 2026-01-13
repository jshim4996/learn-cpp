# Chapter 26. 오디오

> 배경음악, 효과음 재생

---

## 학습 목표
- 배경음악(BGM) 재생
- 효과음(SFX) 재생
- 오디오 관리

---

## 26-1. 배경음악 재생

### SDL2_mixer
```cpp
#include <SDL2/SDL_mixer.h>

// 초기화
SDL_Init(SDL_INIT_AUDIO);
Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);

// 음악 로드
Mix_Music* bgm = Mix_LoadMUS("music/background.mp3");

// 재생 (-1 = 무한 반복)
Mix_PlayMusic(bgm, -1);

// 볼륨 (0~128)
Mix_VolumeMusic(64);

// 일시정지 / 재개
Mix_PauseMusic();
Mix_ResumeMusic();

// 정지
Mix_HaltMusic();

// 해제
Mix_FreeMusic(bgm);
Mix_CloseAudio();
```

### SFML
```cpp
#include <SFML/Audio.hpp>

// 음악 로드 및 재생
sf::Music music;
if (music.openFromFile("music/background.ogg")) {
    music.setLoop(true);
    music.setVolume(50);  // 0~100
    music.play();
}

// 일시정지 / 재개
music.pause();
music.play();

// 정지
music.stop();
```

---

## 26-2. 효과음 재생

### SDL2_mixer
```cpp
// 효과음 로드
Mix_Chunk* jumpSound = Mix_LoadWAV("sounds/jump.wav");
Mix_Chunk* hitSound = Mix_LoadWAV("sounds/hit.wav");

// 재생 (채널 -1 = 자동 선택, 반복 0 = 1회)
Mix_PlayChannel(-1, jumpSound, 0);

// 볼륨
Mix_VolumeChunk(jumpSound, 80);

// 해제
Mix_FreeChunk(jumpSound);
```

### SFML
```cpp
// 버퍼 로드 (메모리에 저장)
sf::SoundBuffer jumpBuffer;
jumpBuffer.loadFromFile("sounds/jump.wav");

// 사운드 객체
sf::Sound jumpSound;
jumpSound.setBuffer(jumpBuffer);

// 재생
jumpSound.play();

// 볼륨, 피치
jumpSound.setVolume(80);
jumpSound.setPitch(1.2f);  // 1.2배 빠르게
```

### AudioManager 클래스
```cpp
class AudioManager {
    std::unordered_map<std::string, Mix_Chunk*> sounds;
    std::unordered_map<std::string, Mix_Music*> musics;
    float sfxVolume = 1.0f;
    float bgmVolume = 1.0f;

public:
    void loadSound(const std::string& name, const std::string& path) {
        sounds[name] = Mix_LoadWAV(path.c_str());
    }

    void loadMusic(const std::string& name, const std::string& path) {
        musics[name] = Mix_LoadMUS(path.c_str());
    }

    void playSound(const std::string& name) {
        if (sounds.count(name)) {
            Mix_VolumeChunk(sounds[name], (int)(128 * sfxVolume));
            Mix_PlayChannel(-1, sounds[name], 0);
        }
    }

    void playMusic(const std::string& name, bool loop = true) {
        if (musics.count(name)) {
            Mix_VolumeMusic((int)(128 * bgmVolume));
            Mix_PlayMusic(musics[name], loop ? -1 : 0);
        }
    }

    void setSfxVolume(float volume) {
        sfxVolume = std::clamp(volume, 0.0f, 1.0f);
    }

    void setBgmVolume(float volume) {
        bgmVolume = std::clamp(volume, 0.0f, 1.0f);
        Mix_VolumeMusic((int)(128 * bgmVolume));
    }

    void cleanup() {
        for (auto& [name, chunk] : sounds) {
            Mix_FreeChunk(chunk);
        }
        for (auto& [name, music] : musics) {
            Mix_FreeMusic(music);
        }
    }
};
```

### 사용 예시
```cpp
// 초기화
AudioManager audio;
audio.loadSound("jump", "sounds/jump.wav");
audio.loadSound("hit", "sounds/hit.wav");
audio.loadMusic("stage1", "music/stage1.mp3");

// 게임 시작
audio.playMusic("stage1");

// 플레이어 점프
void Player::jump() {
    if (onGround) {
        velocityY = -jumpForce;
        audio.playSound("jump");
    }
}

// 피격
void Player::takeDamage(int damage) {
    hp -= damage;
    audio.playSound("hit");
}
```

---

## 실무 포인트
> BGM은 Music (스트리밍), SFX는 Chunk (메모리).
> 동시 재생 효과음이 많으면 채널 수 늘리기.
> 볼륨 설정은 옵션 화면에서 조절 가능하게.

---

## 예제 파일
- `examples/BGM.cpp` - 배경음악 재생
- `examples/SFX.cpp` - 효과음 재생

---

## 다음 단계
→ Chapter 27: UI
