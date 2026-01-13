# Chapter 17 - CMake 설정 예시
# SDL2/SFML 프로젝트 빌드 설정

cmake_minimum_required(VERSION 3.16)
project(GameProject VERSION 1.0.0 LANGUAGES CXX)

# C++ 표준 설정
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ===== SDL2 설정 =====
# SDL2 찾기
find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)
find_package(SDL2_ttf REQUIRED)
find_package(SDL2_mixer REQUIRED)

# SDL2 실행 파일
add_executable(sdl_game
    src/main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Enemy.cpp
)

# SDL2 링크
target_link_libraries(sdl_game
    SDL2::SDL2
    SDL2_image::SDL2_image
    SDL2_ttf::SDL2_ttf
    SDL2_mixer::SDL2_mixer
)

# Include 디렉토리
target_include_directories(sdl_game PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

# ===== SFML 설정 (대안) =====
# SFML 찾기
# find_package(SFML 2.5 COMPONENTS graphics window system audio REQUIRED)

# SFML 실행 파일
# add_executable(sfml_game
#     src/main.cpp
#     src/Game.cpp
# )

# SFML 링크
# target_link_libraries(sfml_game
#     sfml-graphics
#     sfml-window
#     sfml-system
#     sfml-audio
# )

# ===== 리소스 복사 =====
# 에셋 파일을 빌드 디렉토리로 복사
file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})

# ===== 디버그/릴리즈 설정 =====
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(sdl_game PRIVATE DEBUG_MODE)
    message(STATUS "Building in Debug mode")
else()
    message(STATUS "Building in Release mode")
endif()

# ===== 플랫폼별 설정 =====
if(WIN32)
    # Windows
    set(CMAKE_WIN32_EXECUTABLE ON)
elseif(APPLE)
    # macOS
    set(CMAKE_MACOSX_BUNDLE ON)
elseif(UNIX)
    # Linux
endif()

# ===== 설치 설정 =====
install(TARGETS sdl_game DESTINATION bin)
install(DIRECTORY assets DESTINATION share/game)

# ===== 사용법 =====
# mkdir build
# cd build
# cmake ..
# cmake --build .
