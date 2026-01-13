/**
 * Chapter 27 - 메뉴 화면
 *
 * 게임 메뉴 시스템 구현
 *
 * 컴파일: g++ -std=c++17 MenuScreen.cpp -o MenuScreen
 */
#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <memory>

// 메뉴 아이템
class MenuItem {
public:
    std::string text;
    std::function<void()> action;
    bool enabled = true;
    bool selected = false;

    MenuItem(const std::string& t, std::function<void()> act = nullptr)
        : text(t), action(act) {}

    virtual void select() {
        if (enabled && action) {
            action();
        }
    }

    virtual void render(int x, int y) const {
        std::string prefix = selected ? "> " : "  ";
        std::string suffix = enabled ? "" : " (disabled)";
        std::cout << prefix << text << suffix << std::endl;
    }
};

// 슬라이더 아이템
class SliderItem : public MenuItem {
private:
    float* value;
    float minVal, maxVal;
    float step;

public:
    SliderItem(const std::string& t, float* val, float min, float max, float s)
        : MenuItem(t), value(val), minVal(min), maxVal(max), step(s) {}

    void increase() {
        if (value) {
            *value = std::min(maxVal, *value + step);
            std::cout << text << ": " << *value << std::endl;
        }
    }

    void decrease() {
        if (value) {
            *value = std::max(minVal, *value - step);
            std::cout << text << ": " << *value << std::endl;
        }
    }

    void render(int x, int y) const override {
        std::string prefix = selected ? "> " : "  ";
        int percent = static_cast<int>((*value - minVal) / (maxVal - minVal) * 100);
        std::cout << prefix << text << ": [";

        int barLen = 10;
        int filled = barLen * percent / 100;
        for (int i = 0; i < barLen; i++) {
            if (i < filled) std::cout << "=";
            else std::cout << "-";
        }
        std::cout << "] " << percent << "%" << std::endl;
    }
};

// 토글 아이템
class ToggleItem : public MenuItem {
private:
    bool* value;

public:
    ToggleItem(const std::string& t, bool* val)
        : MenuItem(t), value(val) {}

    void select() override {
        if (value) {
            *value = !*value;
            std::cout << text << ": " << (*value ? "ON" : "OFF") << std::endl;
        }
    }

    void render(int x, int y) const override {
        std::string prefix = selected ? "> " : "  ";
        std::cout << prefix << text << ": " << (*value ? "[ON]" : "[OFF]") << std::endl;
    }
};

// 선택 아이템 (다중 옵션)
class SelectItem : public MenuItem {
private:
    std::vector<std::string> options;
    int* selectedIndex;

public:
    SelectItem(const std::string& t, const std::vector<std::string>& opts, int* idx)
        : MenuItem(t), options(opts), selectedIndex(idx) {}

    void next() {
        if (selectedIndex && !options.empty()) {
            *selectedIndex = (*selectedIndex + 1) % options.size();
            std::cout << text << ": " << options[*selectedIndex] << std::endl;
        }
    }

    void prev() {
        if (selectedIndex && !options.empty()) {
            *selectedIndex = (*selectedIndex - 1 + options.size()) % options.size();
            std::cout << text << ": " << options[*selectedIndex] << std::endl;
        }
    }

    void render(int x, int y) const override {
        std::string prefix = selected ? "> " : "  ";
        std::cout << prefix << text << ": < " << options[*selectedIndex] << " >" << std::endl;
    }
};

// 메뉴 클래스
class Menu {
protected:
    std::string title;
    std::vector<std::unique_ptr<MenuItem>> items;
    int selectedIndex = 0;
    bool active = false;

public:
    Menu(const std::string& t) : title(t) {}

    void addItem(std::unique_ptr<MenuItem> item) {
        items.push_back(std::move(item));
    }

    void addItem(const std::string& text, std::function<void()> action) {
        items.push_back(std::make_unique<MenuItem>(text, action));
    }

    void moveUp() {
        if (items.empty()) return;

        items[selectedIndex]->selected = false;
        do {
            selectedIndex = (selectedIndex - 1 + items.size()) % items.size();
        } while (!items[selectedIndex]->enabled && selectedIndex != 0);
        items[selectedIndex]->selected = true;

        std::cout << "Selected: " << items[selectedIndex]->text << std::endl;
    }

    void moveDown() {
        if (items.empty()) return;

        items[selectedIndex]->selected = false;
        do {
            selectedIndex = (selectedIndex + 1) % items.size();
        } while (!items[selectedIndex]->enabled && selectedIndex != 0);
        items[selectedIndex]->selected = true;

        std::cout << "Selected: " << items[selectedIndex]->text << std::endl;
    }

    void select() {
        if (selectedIndex >= 0 && selectedIndex < static_cast<int>(items.size())) {
            items[selectedIndex]->select();
        }
    }

    void open() {
        active = true;
        if (!items.empty()) {
            items[selectedIndex]->selected = true;
        }
        std::cout << "\n=== " << title << " ===" << std::endl;
    }

    void close() {
        active = false;
        std::cout << "Menu closed" << std::endl;
    }

    bool isActive() const { return active; }

    virtual void render() const {
        std::cout << "\n========== " << title << " ==========" << std::endl;
        for (size_t i = 0; i < items.size(); i++) {
            items[i]->render(0, i * 30);
        }
        std::cout << "===================================" << std::endl;
    }
};

// 일시정지 메뉴
class PauseMenu : public Menu {
public:
    PauseMenu() : Menu("PAUSED") {}

    void render() const override {
        std::cout << "\n╔════════════════════╗" << std::endl;
        std::cout << "║      PAUSED        ║" << std::endl;
        std::cout << "╠════════════════════╣" << std::endl;
        for (const auto& item : items) {
            std::cout << "║ ";
            item->render(0, 0);
        }
        std::cout << "╚════════════════════╝" << std::endl;
    }
};

// 설정값
struct GameSettings {
    float masterVolume = 0.8f;
    float musicVolume = 0.7f;
    float sfxVolume = 1.0f;
    bool fullscreen = false;
    bool vsync = true;
    int difficulty = 1;  // 0=Easy, 1=Normal, 2=Hard
};

int main() {
    std::cout << "=== 메뉴 화면 ===" << std::endl;

    GameSettings settings;
    bool gameRunning = true;
    bool inGame = false;

    // 메인 메뉴
    std::cout << "\n--- 메인 메뉴 ---" << std::endl;
    Menu mainMenu("MAIN MENU");

    mainMenu.addItem("New Game", [&]() {
        std::cout << "Starting new game..." << std::endl;
        inGame = true;
    });

    mainMenu.addItem("Continue", [&]() {
        std::cout << "Loading saved game..." << std::endl;
    });

    mainMenu.addItem("Options", [&]() {
        std::cout << "Opening options..." << std::endl;
    });

    mainMenu.addItem("Quit", [&]() {
        std::cout << "Goodbye!" << std::endl;
        gameRunning = false;
    });

    mainMenu.open();
    mainMenu.render();

    // 메뉴 네비게이션 시뮬레이션
    std::cout << "\n[Down]" << std::endl;
    mainMenu.moveDown();
    mainMenu.render();

    std::cout << "\n[Down]" << std::endl;
    mainMenu.moveDown();
    mainMenu.render();

    std::cout << "\n[Select]" << std::endl;
    mainMenu.select();

    // 설정 메뉴
    std::cout << "\n--- 설정 메뉴 ---" << std::endl;
    Menu optionsMenu("OPTIONS");

    auto volumeSlider = std::make_unique<SliderItem>(
        "Master Volume", &settings.masterVolume, 0.0f, 1.0f, 0.1f);
    auto musicSlider = std::make_unique<SliderItem>(
        "Music", &settings.musicVolume, 0.0f, 1.0f, 0.1f);
    auto sfxSlider = std::make_unique<SliderItem>(
        "SFX", &settings.sfxVolume, 0.0f, 1.0f, 0.1f);

    auto fullscreenToggle = std::make_unique<ToggleItem>(
        "Fullscreen", &settings.fullscreen);
    auto vsyncToggle = std::make_unique<ToggleItem>(
        "VSync", &settings.vsync);

    std::vector<std::string> difficulties = {"Easy", "Normal", "Hard"};
    auto difficultySelect = std::make_unique<SelectItem>(
        "Difficulty", difficulties, &settings.difficulty);

    optionsMenu.addItem(std::move(volumeSlider));
    optionsMenu.addItem(std::move(musicSlider));
    optionsMenu.addItem(std::move(sfxSlider));
    optionsMenu.addItem(std::move(fullscreenToggle));
    optionsMenu.addItem(std::move(vsyncToggle));
    optionsMenu.addItem(std::move(difficultySelect));
    optionsMenu.addItem("Back", [&]() {
        std::cout << "Going back..." << std::endl;
    });

    optionsMenu.open();
    optionsMenu.render();

    // 슬라이더 조작
    std::cout << "\n[Adjust Volume]" << std::endl;
    // dynamic_cast가 필요한 경우 처리

    // 일시정지 메뉴
    std::cout << "\n--- 일시정지 메뉴 ---" << std::endl;
    PauseMenu pauseMenu;

    pauseMenu.addItem("Resume", [&]() {
        std::cout << "Resuming game..." << std::endl;
    });
    pauseMenu.addItem("Options", [&]() {
        std::cout << "Opening options..." << std::endl;
    });
    pauseMenu.addItem("Quit to Title", [&]() {
        std::cout << "Returning to title..." << std::endl;
        inGame = false;
    });

    pauseMenu.open();
    pauseMenu.render();

    std::cout << "\n=== 메뉴 구현 팁 ===" << std::endl;
    std::cout << "- 키보드/게임패드 모두 지원" << std::endl;
    std::cout << "- 선택 효과음 추가" << std::endl;
    std::cout << "- 부드러운 전환 애니메이션" << std::endl;
    std::cout << "- ESC로 뒤로가기" << std::endl;

    std::cout << "\n=== 메뉴 타입 ===" << std::endl;
    std::cout << "- 메인 메뉴: 게임 시작, 옵션, 종료" << std::endl;
    std::cout << "- 일시정지: 재개, 옵션, 타이틀로" << std::endl;
    std::cout << "- 설정: 볼륨, 화면, 조작 설정" << std::endl;
    std::cout << "- 인게임: 인벤토리, 스탯, 맵" << std::endl;

    return 0;
}
