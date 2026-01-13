/**
 * Chapter 32 - 2D RPG 게임 (홍화 스타일)
 *
 * 메인 진입점
 *
 * 컴파일: g++ -std=c++17 main.cpp Game.cpp Map.cpp NPC.cpp Combat.cpp Inventory.cpp -o HongHwa
 */
#include <iostream>
#include <memory>

// 게임 클래스 전방 선언
class RPGGame;

int main() {
    std::cout << "==============================" << std::endl;
    std::cout << "      홍화 (HongHwa)          " << std::endl;
    std::cout << "      2D RPG Game             " << std::endl;
    std::cout << "==============================" << std::endl;

    std::cout << "\n게임 초기화 중..." << std::endl;
    std::cout << "  - 맵 로딩..." << std::endl;
    std::cout << "  - NPC 로딩..." << std::endl;
    std::cout << "  - 전투 시스템 초기화..." << std::endl;
    std::cout << "  - 인벤토리 초기화..." << std::endl;

    std::cout << "\n게임 시작!" << std::endl;
    std::cout << "\n조작법:" << std::endl;
    std::cout << "  화살표 키: 이동" << std::endl;
    std::cout << "  Z: 상호작용/확인" << std::endl;
    std::cout << "  X: 취소/뒤로" << std::endl;
    std::cout << "  I: 인벤토리" << std::endl;
    std::cout << "  ESC: 메뉴" << std::endl;

    // 게임 시뮬레이션
    std::cout << "\n=== 게임 시뮬레이션 ===" << std::endl;

    std::cout << "\n[마을에 도착]" << std::endl;
    std::cout << "  \"작은 마을에 도착했다. 상점과 여관이 보인다.\"" << std::endl;

    std::cout << "\n[상점 주인과 대화]" << std::endl;
    std::cout << "  상점 주인: \"어서오게, 여행자여. 무엇이 필요한가?\"" << std::endl;
    std::cout << "  > 물건 구매" << std::endl;
    std::cout << "    물건 판매" << std::endl;
    std::cout << "    대화 종료" << std::endl;

    std::cout << "\n[전투 발생!]" << std::endl;
    std::cout << "  야생 늑대가 나타났다!" << std::endl;
    std::cout << "  > 공격  마법  아이템  도망" << std::endl;
    std::cout << "  플레이어의 공격! 15 데미지!" << std::endl;
    std::cout << "  늑대를 물리쳤다! +50 경험치, +30 골드" << std::endl;

    std::cout << "\n[레벨 업!]" << std::endl;
    std::cout << "  레벨 2 달성!" << std::endl;
    std::cout << "  HP +10, 공격력 +3" << std::endl;

    std::cout << "\n게임 종료" << std::endl;

    return 0;
}
