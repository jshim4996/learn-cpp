/**
 * Chapter 20 - 텍스처 로드
 *
 * SDL2_image를 사용한 이미지 로딩
 */
#include <iostream>
#include <string>
#include <unordered_map>
#include <memory>

// SDL2 헤더 (실제 사용 시)
// #include <SDL2/SDL.h>
// #include <SDL2/SDL_image.h>

// 텍스처 정보
struct TextureInfo {
    // SDL_Texture* texture = nullptr;
    int width = 0;
    int height = 0;
    std::string path;
    bool loaded = false;
};

// 텍스처 매니저 (간소화)
class TextureManager {
private:
    // std::unordered_map<std::string, SDL_Texture*> textures;
    // SDL_Renderer* renderer = nullptr;
    std::unordered_map<std::string, TextureInfo> textureInfos;

public:
    // 초기화
    bool init() {
        std::cout << "TextureManager 초기화" << std::endl;

        /*
        // SDL_image 초기화
        int imgFlags = IMG_INIT_PNG | IMG_INIT_JPG;
        if (!(IMG_Init(imgFlags) & imgFlags)) {
            std::cerr << "SDL_image 초기화 실패: " << IMG_GetError() << std::endl;
            return false;
        }
        */

        return true;
    }

    // 텍스처 로드
    bool loadTexture(const std::string& id, const std::string& path) {
        std::cout << "텍스처 로드: " << id << " <- " << path << std::endl;

        /*
        // 이미 로드되어 있으면 스킵
        if (textures.find(id) != textures.end()) {
            std::cout << "  이미 로드됨" << std::endl;
            return true;
        }

        // 이미지 로드
        SDL_Surface* surface = IMG_Load(path.c_str());
        if (surface == nullptr) {
            std::cerr << "이미지 로드 실패: " << IMG_GetError() << std::endl;
            return false;
        }

        // 텍스처 생성
        SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);

        if (texture == nullptr) {
            std::cerr << "텍스처 생성 실패: " << SDL_GetError() << std::endl;
            return false;
        }

        // 텍스처 크기 정보 저장
        int w, h;
        SDL_QueryTexture(texture, nullptr, nullptr, &w, &h);

        textures[id] = texture;
        */

        // 시뮬레이션
        TextureInfo info;
        info.path = path;
        info.width = 64;  // 가상 크기
        info.height = 64;
        info.loaded = true;
        textureInfos[id] = info;

        std::cout << "  로드 성공: " << info.width << "x" << info.height << std::endl;
        return true;
    }

    // BMP 파일 로드 (SDL2 기본 기능)
    bool loadBMP(const std::string& id, const std::string& path) {
        std::cout << "BMP 텍스처 로드: " << id << " <- " << path << std::endl;

        /*
        SDL_Surface* surface = SDL_LoadBMP(path.c_str());
        if (surface == nullptr) {
            std::cerr << "BMP 로드 실패: " << SDL_GetError() << std::endl;
            return false;
        }

        // 투명 색상 키 설정 (선택사항)
        SDL_SetColorKey(surface, SDL_TRUE, SDL_MapRGB(surface->format, 255, 0, 255));

        SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);

        textures[id] = texture;
        */

        return true;
    }

    // 텍스처 가져오기
    TextureInfo* getTexture(const std::string& id) {
        auto it = textureInfos.find(id);
        if (it != textureInfos.end()) {
            return &it->second;
        }
        return nullptr;
    }

    // 텍스처 존재 확인
    bool hasTexture(const std::string& id) const {
        return textureInfos.find(id) != textureInfos.end();
    }

    // 단일 텍스처 해제
    void unloadTexture(const std::string& id) {
        auto it = textureInfos.find(id);
        if (it != textureInfos.end()) {
            std::cout << "텍스처 해제: " << id << std::endl;
            // SDL_DestroyTexture(textures[id]);
            textureInfos.erase(it);
        }
    }

    // 모든 텍스처 해제
    void cleanup() {
        std::cout << "모든 텍스처 해제" << std::endl;
        /*
        for (auto& pair : textures) {
            SDL_DestroyTexture(pair.second);
        }
        textures.clear();
        IMG_Quit();
        */
        textureInfos.clear();
    }

    // 로드된 텍스처 수
    size_t getTextureCount() const {
        return textureInfos.size();
    }
};

int main() {
    std::cout << "=== SDL2 텍스처 로딩 ===" << std::endl;

    TextureManager textureManager;
    textureManager.init();

    std::cout << "\n=== 텍스처 로드 ===" << std::endl;

    // 다양한 이미지 형식 로드
    textureManager.loadTexture("player", "assets/player.png");
    textureManager.loadTexture("enemy", "assets/enemy.png");
    textureManager.loadTexture("background", "assets/bg.jpg");
    textureManager.loadTexture("tileset", "assets/tileset.png");

    std::cout << "\n총 로드된 텍스처: " << textureManager.getTextureCount() << std::endl;

    std::cout << "\n=== 텍스처 사용 ===" << std::endl;

    TextureInfo* playerTex = textureManager.getTexture("player");
    if (playerTex) {
        std::cout << "Player 텍스처: " << playerTex->width << "x" << playerTex->height << std::endl;
    }

    // 존재하지 않는 텍스처
    if (!textureManager.hasTexture("unknown")) {
        std::cout << "unknown 텍스처 없음" << std::endl;
    }

    std::cout << "\n=== 메모리 관리 ===" << std::endl;

    // 사용하지 않는 텍스처 해제
    textureManager.unloadTexture("background");
    std::cout << "남은 텍스처: " << textureManager.getTextureCount() << std::endl;

    // 전체 정리
    textureManager.cleanup();

    std::cout << "\n=== SDL2 이미지 함수 ===" << std::endl;
    std::cout << "IMG_Load(path): PNG, JPG 등 로드" << std::endl;
    std::cout << "SDL_LoadBMP(path): BMP 파일 로드 (기본 SDL2)" << std::endl;
    std::cout << "SDL_CreateTextureFromSurface: Surface -> Texture" << std::endl;
    std::cout << "SDL_QueryTexture: 텍스처 정보 조회" << std::endl;
    std::cout << "SDL_DestroyTexture: 텍스처 해제" << std::endl;

    std::cout << "\n=== 지원 이미지 형식 (SDL2_image) ===" << std::endl;
    std::cout << "PNG (투명도 지원)" << std::endl;
    std::cout << "JPG (사진, 배경용)" << std::endl;
    std::cout << "BMP (기본 지원)" << std::endl;
    std::cout << "GIF, TIF, WEBP 등" << std::endl;

    return 0;
}
