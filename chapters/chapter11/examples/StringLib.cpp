/**
 * Chapter 11 - 문자열 라이브러리
 *
 * 컴파일: g++ -std=c++17 -o StringLib StringLib.cpp
 * 실행: ./StringLib
 */
#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <regex>

int main() {
    std::cout << "=== std::string 기본 ===" << std::endl;

    // 문자열 생성
    std::string name = "Player";
    std::string title("Hero of Light");
    std::string dashes(20, '-');

    std::cout << "Name: " << name << std::endl;
    std::cout << "Title: " << title << std::endl;
    std::cout << dashes << std::endl;

    // 문자열 연결
    std::string fullName = name + " - " + title;
    std::cout << "Full: " << fullName << std::endl;

    // 문자열 길이
    std::cout << "Length: " << fullName.length() << std::endl;
    std::cout << "Size: " << fullName.size() << std::endl;
    std::cout << "Empty: " << (fullName.empty() ? "yes" : "no") << std::endl;

    std::cout << "\n=== 문자열 검색 ===" << std::endl;

    std::string text = "The player attacked the enemy. The enemy died.";

    // find - 첫 번째 위치 찾기
    size_t pos = text.find("enemy");
    if (pos != std::string::npos) {
        std::cout << "'enemy' found at position: " << pos << std::endl;
    }

    // rfind - 마지막 위치 찾기
    size_t lastPos = text.rfind("enemy");
    std::cout << "Last 'enemy' at position: " << lastPos << std::endl;

    // find_first_of - 여러 문자 중 하나 찾기
    size_t vowelPos = text.find_first_of("aeiou");
    std::cout << "First vowel at: " << vowelPos << std::endl;

    // 포함 여부 (C++23 이전)
    bool contains = text.find("player") != std::string::npos;
    std::cout << "Contains 'player': " << (contains ? "yes" : "no") << std::endl;

    std::cout << "\n=== 문자열 수정 ===" << std::endl;

    std::string msg = "Hello World";

    // 부분 문자열 추출
    std::string sub = msg.substr(0, 5);  // "Hello"
    std::cout << "Substring: " << sub << std::endl;

    // 문자열 교체
    std::string replaced = msg;
    size_t replacePos = replaced.find("World");
    if (replacePos != std::string::npos) {
        replaced.replace(replacePos, 5, "Player");
    }
    std::cout << "Replaced: " << replaced << std::endl;

    // 삽입
    std::string inserted = msg;
    inserted.insert(6, "Beautiful ");
    std::cout << "Inserted: " << inserted << std::endl;

    // 삭제
    std::string erased = msg;
    erased.erase(5, 6);  // " World" 삭제
    std::cout << "Erased: " << erased << std::endl;

    std::cout << "\n=== 문자열 비교 ===" << std::endl;

    std::string a = "apple";
    std::string b = "banana";

    std::cout << "a == b: " << (a == b) << std::endl;
    std::cout << "a < b: " << (a < b) << std::endl;
    std::cout << "compare: " << a.compare(b) << std::endl;

    // 대소문자 무시 비교 (수동)
    std::string s1 = "Hello";
    std::string s2 = "HELLO";

    auto toLower = [](std::string s) {
        std::transform(s.begin(), s.end(), s.begin(), ::tolower);
        return s;
    };

    std::cout << "Case insensitive equal: " << (toLower(s1) == toLower(s2)) << std::endl;

    std::cout << "\n=== 문자열 변환 ===" << std::endl;

    // 숫자 -> 문자열
    int score = 1000;
    float hp = 75.5f;
    std::string scoreStr = std::to_string(score);
    std::string hpStr = std::to_string(hp);
    std::cout << "Score string: " << scoreStr << std::endl;
    std::cout << "HP string: " << hpStr << std::endl;

    // 문자열 -> 숫자
    std::string numStr = "42";
    std::string floatStr = "3.14159";
    int num = std::stoi(numStr);
    float fnum = std::stof(floatStr);
    std::cout << "Parsed int: " << num << std::endl;
    std::cout << "Parsed float: " << fnum << std::endl;

    std::cout << "\n=== stringstream ===" << std::endl;

    // 문자열 조합
    std::ostringstream oss;
    oss << "Player: " << name << " | HP: " << hp << " | Score: " << score;
    std::string combined = oss.str();
    std::cout << combined << std::endl;

    // 문자열 분리
    std::string data = "100 200 300 400";
    std::istringstream iss(data);
    int v1, v2, v3, v4;
    iss >> v1 >> v2 >> v3 >> v4;
    std::cout << "Parsed: " << v1 << ", " << v2 << ", " << v3 << ", " << v4 << std::endl;

    // 라인 파싱
    std::string csvLine = "item,10,50.5";
    std::istringstream lineStream(csvLine);
    std::string itemName;
    int quantity;
    float price;

    std::getline(lineStream, itemName, ',');
    lineStream >> quantity;
    lineStream.ignore();  // 쉼표 건너뛰기
    lineStream >> price;

    std::cout << "Item: " << itemName << ", Qty: " << quantity << ", Price: " << price << std::endl;

    std::cout << "\n=== 게임에서 활용 ===" << std::endl;

    // 메시지 포맷팅
    std::string playerName = "Hero";
    int damage = 150;
    std::string enemyName = "Goblin";

    std::ostringstream battleMsg;
    battleMsg << playerName << " dealt " << damage << " damage to " << enemyName << "!";
    std::cout << battleMsg.str() << std::endl;

    // 세이브 파일명 생성
    int slotNumber = 3;
    std::string saveFile = "save_slot" + std::to_string(slotNumber) + ".dat";
    std::cout << "Save file: " << saveFile << std::endl;

    return 0;
}
