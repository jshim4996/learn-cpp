/**
 * Chapter 11 - 파일 시스템 (C++17)
 *
 * 컴파일: g++ -std=c++17 -o FileSystem FileSystem.cpp
 * 실행: ./FileSystem
 */
#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

int main() {
    std::cout << "=== 파일 입출력 기본 ===" << std::endl;

    // 파일 쓰기
    {
        std::ofstream outFile("test_save.txt");
        if (outFile.is_open()) {
            outFile << "Player: Hero" << std::endl;
            outFile << "HP: 100" << std::endl;
            outFile << "Score: 5000" << std::endl;
            outFile.close();
            std::cout << "File written successfully" << std::endl;
        }
    }

    // 파일 읽기
    {
        std::ifstream inFile("test_save.txt");
        if (inFile.is_open()) {
            std::string line;
            std::cout << "\nFile contents:" << std::endl;
            while (std::getline(inFile, line)) {
                std::cout << "  " << line << std::endl;
            }
            inFile.close();
        }
    }

    std::cout << "\n=== 이진 파일 ===" << std::endl;

    // 구조체 이진 저장
    struct GameSave {
        char name[32];
        int level;
        float hp;
        int score;
    };

    // 이진 파일 쓰기
    {
        GameSave save = {"HeroPlayer", 15, 85.5f, 12500};

        std::ofstream binOut("game.sav", std::ios::binary);
        if (binOut.is_open()) {
            binOut.write(reinterpret_cast<char*>(&save), sizeof(save));
            binOut.close();
            std::cout << "Binary save written" << std::endl;
        }
    }

    // 이진 파일 읽기
    {
        GameSave loaded;
        std::ifstream binIn("game.sav", std::ios::binary);
        if (binIn.is_open()) {
            binIn.read(reinterpret_cast<char*>(&loaded), sizeof(loaded));
            binIn.close();

            std::cout << "Loaded: " << loaded.name
                      << ", Lv." << loaded.level
                      << ", HP: " << loaded.hp
                      << ", Score: " << loaded.score << std::endl;
        }
    }

    std::cout << "\n=== C++17 filesystem ===" << std::endl;

    // 현재 경로
    fs::path currentPath = fs::current_path();
    std::cout << "Current path: " << currentPath << std::endl;

    // 경로 조작
    fs::path savePath = currentPath / "saves" / "slot1.sav";
    std::cout << "Save path: " << savePath << std::endl;
    std::cout << "Filename: " << savePath.filename() << std::endl;
    std::cout << "Extension: " << savePath.extension() << std::endl;
    std::cout << "Parent: " << savePath.parent_path() << std::endl;

    // 파일 존재 확인
    fs::path testFile = "test_save.txt";
    if (fs::exists(testFile)) {
        std::cout << "\n'" << testFile << "' exists" << std::endl;
        std::cout << "File size: " << fs::file_size(testFile) << " bytes" << std::endl;
        std::cout << "Is regular file: " << fs::is_regular_file(testFile) << std::endl;
    }

    // 디렉토리 생성
    fs::path newDir = "game_data";
    if (!fs::exists(newDir)) {
        fs::create_directory(newDir);
        std::cout << "\nCreated directory: " << newDir << std::endl;
    }

    // 다중 레벨 디렉토리 생성
    fs::path nestedDir = "game_data/saves/backup";
    if (!fs::exists(nestedDir)) {
        fs::create_directories(nestedDir);
        std::cout << "Created nested directories: " << nestedDir << std::endl;
    }

    std::cout << "\n=== 디렉토리 탐색 ===" << std::endl;

    // 현재 디렉토리의 파일 목록
    std::cout << "Files in current directory:" << std::endl;
    for (const auto& entry : fs::directory_iterator(currentPath)) {
        if (entry.is_regular_file()) {
            std::cout << "  [FILE] " << entry.path().filename();
            std::cout << " (" << entry.file_size() << " bytes)" << std::endl;
        } else if (entry.is_directory()) {
            std::cout << "  [DIR]  " << entry.path().filename() << "/" << std::endl;
        }
    }

    // 재귀적 탐색 (서브디렉토리 포함)
    if (fs::exists("game_data")) {
        std::cout << "\nRecursive listing of game_data:" << std::endl;
        for (const auto& entry : fs::recursive_directory_iterator("game_data")) {
            std::cout << "  " << entry.path() << std::endl;
        }
    }

    std::cout << "\n=== 게임에서 활용 ===" << std::endl;

    // 세이브 슬롯 관리
    fs::path saveDir = "game_data/saves";

    std::cout << "Finding save files..." << std::endl;
    if (fs::exists(saveDir)) {
        for (const auto& entry : fs::directory_iterator(saveDir)) {
            if (entry.path().extension() == ".sav") {
                std::cout << "  Save found: " << entry.path().filename() << std::endl;
            }
        }
    }

    // 에셋 경로 확인
    auto findAsset = [](const std::string& assetName) -> fs::path {
        std::vector<fs::path> searchPaths = {
            "assets",
            "../assets",
            "data/assets"
        };

        for (const auto& basePath : searchPaths) {
            fs::path fullPath = basePath / assetName;
            if (fs::exists(fullPath)) {
                return fullPath;
            }
        }
        return "";  // 못 찾음
    };

    // 정리: 테스트 파일 삭제
    std::cout << "\nCleaning up test files..." << std::endl;

    if (fs::exists("test_save.txt")) {
        fs::remove("test_save.txt");
        std::cout << "  Removed test_save.txt" << std::endl;
    }
    if (fs::exists("game.sav")) {
        fs::remove("game.sav");
        std::cout << "  Removed game.sav" << std::endl;
    }
    if (fs::exists("game_data")) {
        fs::remove_all("game_data");
        std::cout << "  Removed game_data/" << std::endl;
    }

    std::cout << "\nCleanup complete!" << std::endl;

    return 0;
}
