# Chapter 17. 환경 설정

> SDL2/SFML 설치 및 프로젝트 설정

---

## 학습 목표
- SDL2 또는 SFML 설치
- CMake 프로젝트 설정
- 라이브러리 링크

---

## 17-1. SDL2 또는 SFML 설치

### SDL2 설치

**macOS (Homebrew)**
```bash
brew install sdl2 sdl2_image sdl2_ttf sdl2_mixer
```

**Ubuntu/Debian**
```bash
sudo apt install libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev
```

**Windows (vcpkg)**
```bash
vcpkg install sdl2 sdl2-image sdl2-ttf sdl2-mixer
```

### SFML 설치

**macOS**
```bash
brew install sfml
```

**Ubuntu/Debian**
```bash
sudo apt install libsfml-dev
```

**Windows (vcpkg)**
```bash
vcpkg install sfml
```

---

## 17-2. 프로젝트 설정 (링크, 라이브러리)

### CMake 설정 (SDL2)
```cmake
cmake_minimum_required(VERSION 3.16)
project(MyGame)

set(CMAKE_CXX_STANDARD 17)

# SDL2 찾기
find_package(SDL2 REQUIRED)

# 실행 파일 생성
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/Game.cpp
)

# 헤더 포함
target_include_directories(${PROJECT_NAME} PRIVATE
    ${SDL2_INCLUDE_DIRS}
    src
)

# 라이브러리 링크
target_link_libraries(${PROJECT_NAME}
    ${SDL2_LIBRARIES}
)
```

### CMake 설정 (SFML)
```cmake
cmake_minimum_required(VERSION 3.16)
project(MyGame)

set(CMAKE_CXX_STANDARD 17)

# SFML 찾기
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# 실행 파일 생성
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/Game.cpp
)

# 라이브러리 링크
target_link_libraries(${PROJECT_NAME}
    sfml-graphics
    sfml-window
    sfml-system
)
```

### 프로젝트 구조
```
MyGame/
├── CMakeLists.txt
├── src/
│   ├── main.cpp
│   └── Game.cpp
├── include/
│   └── Game.h
├── assets/
│   ├── images/
│   └── sounds/
└── build/           ← 빌드 결과물
```

### 빌드 방법
```bash
mkdir build
cd build
cmake ..
cmake --build .
./MyGame
```

### 설치 확인 테스트 (SDL2)
```cpp
#include <SDL2/SDL.h>
#include <iostream>

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL 초기화 실패: " << SDL_GetError() << std::endl;
        return -1;
    }

    std::cout << "SDL2 설치 성공!" << std::endl;

    SDL_Quit();
    return 0;
}
```

### 설치 확인 테스트 (SFML)
```cpp
#include <SFML/Graphics.hpp>
#include <iostream>

int main() {
    sf::RenderWindow window(sf::VideoMode(200, 200), "Test");
    std::cout << "SFML 설치 성공!" << std::endl;
    window.close();
    return 0;
}
```

---

## 실무 포인트
> CMake는 크로스 플랫폼 빌드의 표준.
> vcpkg나 Homebrew로 라이브러리 관리하면 편리.

---

## 예제 파일
- `examples/CMakeLists.txt` - CMake 설정 예시
- `examples/SetupTest.cpp` - 설치 확인용

---

## 다음 단계
→ Chapter 18: 기본
