/**
 * Chapter 06 - 객체 생성
 *
 * 컴파일: g++ -o ObjectCreate ObjectCreate.cpp
 * 실행: ./ObjectCreate
 */
#include <iostream>
#include <string>
#include <vector>
#include <memory>

class Enemy {
public:
    std::string type;
    int hp;
    int damage;

    Enemy() : type("Unknown"), hp(10), damage(1) {
        std::cout << "기본 생성자 호출" << std::endl;
    }

    Enemy(const std::string& t, int h, int d) : type(t), hp(h), damage(d) {
        std::cout << type << " 생성됨" << std::endl;
    }

    ~Enemy() {
        std::cout << type << " 소멸됨" << std::endl;
    }

    void attack() {
        std::cout << type << " 공격! 데미지: " << damage << std::endl;
    }
};

int main() {
    std::cout << "=== 스택에 객체 생성 ===" << std::endl;
    {
        Enemy goblin("고블린", 30, 5);
        goblin.attack();
    }  // 스코프 끝나면 자동 소멸
    std::cout << "스코프 종료\n" << std::endl;

    std::cout << "=== 힙에 객체 생성 (new/delete) ===" << std::endl;
    {
        Enemy* orc = new Enemy("오크", 50, 10);
        orc->attack();  // 포인터는 -> 사용
        delete orc;     // 수동 해제 필수
    }
    std::cout << std::endl;

    std::cout << "=== 스마트 포인터 (권장) ===" << std::endl;
    {
        auto dragon = std::make_unique<Enemy>("드래곤", 200, 50);
        dragon->attack();
    }  // 자동 해제
    std::cout << "스코프 종료\n" << std::endl;

    std::cout << "=== 객체 배열 ===" << std::endl;
    {
        std::vector<Enemy> enemies;
        enemies.push_back(Enemy("슬라임", 10, 2));
        enemies.push_back(Enemy("스켈레톤", 40, 8));

        std::cout << "\n적 목록:" << std::endl;
        for (auto& enemy : enemies) {
            enemy.attack();
        }
    }
    std::cout << "\n벡터 스코프 종료" << std::endl;

    std::cout << "\n=== 다양한 초기화 방법 ===" << std::endl;

    Enemy e1;                            // 기본 생성자
    Enemy e2("좀비", 35, 7);             // 매개변수 생성자
    Enemy e3 = Enemy("유령", 20, 4);     // 복사 초기화
    Enemy e4{"미라", 45, 9};             // 중괄호 초기화 (C++11)

    return 0;
}
