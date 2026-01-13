# Chapter 11. C++ 표준 라이브러리

> 표준 라이브러리로 생산성 향상

---

## 학습 목표
- 표준 라이브러리 구성 이해
- 문자열 라이브러리 사용
- 파일 시스템 사용
- 유틸리티 함수 활용

---

## 11-1. 표준 라이브러리 구성과 사용법

### 주요 헤더
```cpp
#include <iostream>   // 입출력
#include <string>     // 문자열
#include <vector>     // 동적 배열
#include <map>        // 키-값 저장소
#include <algorithm>  // 알고리즘
#include <memory>     // 스마트 포인터
#include <fstream>    // 파일 입출력
#include <cmath>      // 수학 함수
```

### namespace std
```cpp
using namespace std;  // 전체 사용 (비권장)
using std::cout;      // 개별 사용 (권장)
using std::vector;
```

---

## 11-2. 문자열 라이브러리

### std::string 기본
```cpp
#include <string>

std::string name = "Player";
std::string greeting = "Hello, " + name + "!";

// 길이
size_t len = name.length();  // 6

// 비교
if (name == "Player") { /* ... */ }

// 부분 문자열
std::string sub = name.substr(0, 3);  // "Pla"

// 찾기
size_t pos = greeting.find("Player");  // 7
```

### 문자열 변환
```cpp
// 숫자 → 문자열
int score = 100;
std::string scoreStr = std::to_string(score);

// 문자열 → 숫자
std::string numStr = "42";
int num = std::stoi(numStr);
double dbl = std::stod("3.14");
```

### 게임에서의 활용
```cpp
// UI 텍스트 조합
std::string hpText = "HP: " + std::to_string(player.hp) + "/" + std::to_string(player.maxHp);
```

---

## 11-3. 파일 시스템

### 파일 읽기/쓰기
```cpp
#include <fstream>

// 쓰기
std::ofstream outFile("save.txt");
outFile << "Score: " << score << std::endl;
outFile.close();

// 읽기
std::ifstream inFile("save.txt");
std::string line;
while (std::getline(inFile, line)) {
    std::cout << line << std::endl;
}
inFile.close();
```

### C++17 filesystem
```cpp
#include <filesystem>
namespace fs = std::filesystem;

// 파일 존재 확인
if (fs::exists("save.txt")) { /* ... */ }

// 디렉토리 생성
fs::create_directory("saves");

// 파일 목록
for (const auto& entry : fs::directory_iterator("assets")) {
    std::cout << entry.path() << std::endl;
}
```

---

## 11-4. 기타 유용한 함수

### 수학 함수
```cpp
#include <cmath>

std::sqrt(16);    // 4.0
std::pow(2, 3);   // 8.0
std::abs(-5);     // 5
std::sin(3.14);   // 삼각함수
std::floor(3.7);  // 3.0
std::ceil(3.2);   // 4.0
```

### 난수 생성
```cpp
#include <random>

std::random_device rd;
std::mt19937 gen(rd());
std::uniform_int_distribution<> dist(1, 100);

int randomNum = dist(gen);  // 1~100 랜덤
```

### 시간 측정
```cpp
#include <chrono>

auto start = std::chrono::high_resolution_clock::now();
// 측정할 코드
auto end = std::chrono::high_resolution_clock::now();

auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
std::cout << duration.count() << "ms" << std::endl;
```

---

## 실무 포인트
> 게임에서 난수는 아이템 드롭, 데미지 계산 등에 필수.
> 세이브/로드는 fstream 또는 JSON 라이브러리 사용.

---

## 예제 파일
- `examples/StringLib.cpp` - 문자열 라이브러리
- `examples/FileSystem.cpp` - 파일 시스템
- `examples/UtilityFunctions.cpp` - 유틸리티 함수

---

## 다음 단계
→ Chapter 12: STL의 컨테이너와 알고리즘
