/**
 * Chapter 29 - 적 클래스
 *
 * 다양한 적 AI 패턴 구현
 *
 * 컴파일: g++ -std=c++17 Enemy.cpp -o Enemy
 */
#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include <memory>

// 적 상태
enum class EnemyState {
    Idle,
    Patrol,
    Chase,
    Attack,
    Hurt,
    Dead
};

std::string stateToString(EnemyState state) {
    switch (state) {
        case EnemyState::Idle: return "Idle";
        case EnemyState::Patrol: return "Patrol";
        case EnemyState::Chase: return "Chase";
        case EnemyState::Attack: return "Attack";
        case EnemyState::Hurt: return "Hurt";
        case EnemyState::Dead: return "Dead";
    }
    return "Unknown";
}

// 플레이어 참조 (간단한 구조체)
struct PlayerRef {
    float x, y;
    float width = 32, height = 48;
    int hp = 100;

    float centerX() const { return x + width / 2; }
    float centerY() const { return y + height / 2; }
};

// 적 기본 클래스
class Enemy {
protected:
    float x, y;
    float width = 32, height = 32;
    float velocityX = 0, velocityY = 0;

    int hp, maxHP;
    int attackDamage;
    float moveSpeed;

    EnemyState state = EnemyState::Idle;
    bool facingRight = false;
    bool onGround = true;

    // 드롭 아이템
    int coinDrop = 10;
    float dropChance = 0.5f;

public:
    std::string name;

    Enemy(const std::string& n, float x, float y, int hp, int dmg, float speed)
        : name(n), x(x), y(y), hp(hp), maxHP(hp), attackDamage(dmg), moveSpeed(speed) {}

    virtual ~Enemy() = default;

    // AI 업데이트 (서브클래스에서 구현)
    virtual void updateAI(const PlayerRef& player, float deltaTime) = 0;

    // 공통 업데이트
    virtual void update(float deltaTime) {
        if (state == EnemyState::Dead) return;

        // 물리 업데이트
        x += velocityX * deltaTime;
        y += velocityY * deltaTime;

        // 중력 (필요시)
        if (!onGround) {
            velocityY += 500 * deltaTime;
        }
    }

    // 데미지 받기
    virtual void takeDamage(int damage) {
        if (state == EnemyState::Dead) return;

        hp -= damage;
        std::cout << name << " took " << damage << " damage! HP: " << hp << "/" << maxHP << std::endl;

        if (hp <= 0) {
            die();
        } else {
            state = EnemyState::Hurt;
        }
    }

    // 사망
    virtual void die() {
        state = EnemyState::Dead;
        velocityX = 0;
        std::cout << name << " died! Dropped " << coinDrop << " coins." << std::endl;
    }

    // 상태 출력
    void printStatus() const {
        std::cout << name << " [" << stateToString(state) << "]"
                  << " pos(" << x << ", " << y << ")"
                  << " HP: " << hp << "/" << maxHP << std::endl;
    }

    // Getters
    float getX() const { return x; }
    float getY() const { return y; }
    EnemyState getState() const { return state; }
    bool isDead() const { return state == EnemyState::Dead; }
    int getDamage() const { return attackDamage; }

protected:
    // 플레이어까지 거리
    float distanceToPlayer(const PlayerRef& player) const {
        float dx = player.centerX() - (x + width / 2);
        float dy = player.centerY() - (y + height / 2);
        return std::sqrt(dx * dx + dy * dy);
    }

    // 플레이어 방향으로 회전
    void facePlayer(const PlayerRef& player) {
        facingRight = player.x > x;
    }
};

// 순찰형 적 (Patrol Enemy)
class PatrolEnemy : public Enemy {
private:
    float patrolStart;
    float patrolEnd;
    bool movingRight = true;

    float detectionRange = 150.0f;

public:
    PatrolEnemy(float x, float y, float patrolDistance = 100.0f)
        : Enemy("Slime", x, y, 30, 10, 50.0f),
          patrolStart(x - patrolDistance / 2),
          patrolEnd(x + patrolDistance / 2) {}

    void updateAI(const PlayerRef& player, float deltaTime) override {
        if (state == EnemyState::Dead) return;

        float distance = distanceToPlayer(player);

        // 플레이어 발견
        if (distance < detectionRange) {
            state = EnemyState::Chase;
            facePlayer(player);
            velocityX = facingRight ? moveSpeed * 1.5f : -moveSpeed * 1.5f;
        }
        // 순찰
        else {
            state = EnemyState::Patrol;

            if (movingRight) {
                velocityX = moveSpeed;
                if (x >= patrolEnd) {
                    movingRight = false;
                    facingRight = false;
                }
            } else {
                velocityX = -moveSpeed;
                if (x <= patrolStart) {
                    movingRight = true;
                    facingRight = true;
                }
            }
        }
    }
};

// 고정형 적 (Stationary Enemy)
class TurretEnemy : public Enemy {
private:
    float detectionRange = 200.0f;
    float attackRange = 180.0f;
    float attackCooldown = 1.5f;
    float attackTimer = 0;

public:
    TurretEnemy(float x, float y)
        : Enemy("Turret", x, y, 50, 15, 0) {}

    void updateAI(const PlayerRef& player, float deltaTime) override {
        if (state == EnemyState::Dead) return;

        float distance = distanceToPlayer(player);

        // 쿨다운 감소
        if (attackTimer > 0) {
            attackTimer -= deltaTime;
        }

        // 공격 범위 내
        if (distance < attackRange && attackTimer <= 0) {
            state = EnemyState::Attack;
            facePlayer(player);
            attack(player);
            attackTimer = attackCooldown;
        }
        // 감지 범위 내
        else if (distance < detectionRange) {
            state = EnemyState::Idle;
            facePlayer(player);
        }
        else {
            state = EnemyState::Idle;
        }
    }

private:
    void attack(const PlayerRef& player) {
        std::cout << name << " fires at player!" << std::endl;
        // 실제로는 투사체 생성
    }
};

// 추적형 적 (Chasing Enemy)
class ChaserEnemy : public Enemy {
private:
    float detectionRange = 250.0f;
    float attackRange = 40.0f;
    float attackCooldown = 0.8f;
    float attackTimer = 0;
    float loseInterestDistance = 350.0f;

public:
    ChaserEnemy(float x, float y)
        : Enemy("Ghost", x, y, 40, 12, 80.0f) {}

    void updateAI(const PlayerRef& player, float deltaTime) override {
        if (state == EnemyState::Dead) return;

        float distance = distanceToPlayer(player);

        // 쿨다운
        if (attackTimer > 0) {
            attackTimer -= deltaTime;
        }

        // 공격 범위
        if (distance < attackRange && attackTimer <= 0) {
            state = EnemyState::Attack;
            velocityX = 0;
            attack();
            attackTimer = attackCooldown;
        }
        // 추적
        else if (distance < loseInterestDistance) {
            if (distance < detectionRange) {
                state = EnemyState::Chase;
                facePlayer(player);
                velocityX = facingRight ? moveSpeed : -moveSpeed;
            }
        }
        // 관심 잃음
        else {
            state = EnemyState::Idle;
            velocityX = 0;
        }
    }

private:
    void attack() {
        std::cout << name << " attacks!" << std::endl;
    }
};

// 점프형 적 (Jumping Enemy)
class JumpingEnemy : public Enemy {
private:
    float jumpForce = 300.0f;
    float jumpCooldown = 2.0f;
    float jumpTimer = 0;
    float detectionRange = 120.0f;

public:
    JumpingEnemy(float x, float y)
        : Enemy("Hopper", x, y, 25, 8, 60.0f) {
        onGround = true;
    }

    void updateAI(const PlayerRef& player, float deltaTime) override {
        if (state == EnemyState::Dead) return;

        float distance = distanceToPlayer(player);

        // 점프 쿨다운
        if (jumpTimer > 0) {
            jumpTimer -= deltaTime;
        }

        // 착지 확인 (간단히)
        if (y >= 300) {  // 바닥 높이
            y = 300;
            velocityY = 0;
            onGround = true;
        }

        // 플레이어 근처에서 점프 공격
        if (distance < detectionRange && onGround && jumpTimer <= 0) {
            jump(player);
            jumpTimer = jumpCooldown;
        }

        // 상태 업데이트
        if (!onGround) {
            state = EnemyState::Attack;
        } else if (velocityX != 0) {
            state = EnemyState::Patrol;
        } else {
            state = EnemyState::Idle;
        }
    }

    void update(float deltaTime) override {
        Enemy::update(deltaTime);
    }

private:
    void jump(const PlayerRef& player) {
        facePlayer(player);
        velocityY = -jumpForce;
        velocityX = facingRight ? moveSpeed * 2 : -moveSpeed * 2;
        onGround = false;
        std::cout << name << " jumps towards player!" << std::endl;
    }
};

// 보스 적
class BossEnemy : public Enemy {
private:
    int phase = 1;
    float phaseHealthThreshold[2] = {0.66f, 0.33f};
    float attackCooldown = 2.0f;
    float attackTimer = 0;

public:
    BossEnemy(float x, float y)
        : Enemy("Dark Lord", x, y, 500, 25, 40.0f) {
        coinDrop = 500;
    }

    void updateAI(const PlayerRef& player, float deltaTime) override {
        if (state == EnemyState::Dead) return;

        // 페이즈 체크
        float hpPercent = static_cast<float>(hp) / maxHP;
        if (phase == 1 && hpPercent <= phaseHealthThreshold[0]) {
            phase = 2;
            std::cout << "*** " << name << " enters Phase 2! ***" << std::endl;
            moveSpeed *= 1.3f;
        } else if (phase == 2 && hpPercent <= phaseHealthThreshold[1]) {
            phase = 3;
            std::cout << "*** " << name << " enters Phase 3! ***" << std::endl;
            moveSpeed *= 1.3f;
            attackDamage = static_cast<int>(attackDamage * 1.5f);
        }

        // 항상 추적
        state = EnemyState::Chase;
        facePlayer(player);
        velocityX = facingRight ? moveSpeed : -moveSpeed;

        // 공격 쿨다운
        if (attackTimer > 0) {
            attackTimer -= deltaTime;
        }

        // 거리에 따른 공격
        float distance = distanceToPlayer(player);
        if (distance < 80 && attackTimer <= 0) {
            performAttack();
            attackTimer = attackCooldown / phase;  // 페이즈 높을수록 빠른 공격
        }
    }

    void takeDamage(int damage) override {
        // 보스는 데미지 감소
        int reducedDamage = damage * 2 / 3;
        Enemy::takeDamage(reducedDamage);
    }

private:
    void performAttack() {
        std::cout << name << " performs Phase " << phase << " attack!" << std::endl;
    }
};

int main() {
    std::cout << "=== 적 클래스 ===" << std::endl;

    // 플레이어 참조
    PlayerRef player{100, 300};

    // 적 생성
    std::vector<std::unique_ptr<Enemy>> enemies;
    enemies.push_back(std::make_unique<PatrolEnemy>(200, 300));
    enemies.push_back(std::make_unique<TurretEnemy>(350, 300));
    enemies.push_back(std::make_unique<ChaserEnemy>(400, 300));
    enemies.push_back(std::make_unique<JumpingEnemy>(500, 300));

    float dt = 0.1f;

    // 순찰 적 테스트
    std::cout << "\n--- 순찰 적 ---" << std::endl;
    player.x = 500;  // 멀리
    for (int i = 0; i < 10; i++) {
        enemies[0]->updateAI(player, dt);
        enemies[0]->update(dt);
        if (i % 3 == 0) enemies[0]->printStatus();
    }

    player.x = 220;  // 가까이
    std::cout << "\n플레이어 접근:" << std::endl;
    for (int i = 0; i < 5; i++) {
        enemies[0]->updateAI(player, dt);
        enemies[0]->update(dt);
        enemies[0]->printStatus();
    }

    // 터렛 적 테스트
    std::cout << "\n--- 터렛 적 ---" << std::endl;
    player.x = 300;
    for (int i = 0; i < 5; i++) {
        enemies[1]->updateAI(player, dt * 5);
        enemies[1]->update(dt);
        enemies[1]->printStatus();
    }

    // 추적 적 테스트
    std::cout << "\n--- 추적 적 ---" << std::endl;
    player.x = 350;
    for (int i = 0; i < 5; i++) {
        enemies[2]->updateAI(player, dt);
        enemies[2]->update(dt);
        enemies[2]->printStatus();
    }

    // 보스 테스트
    std::cout << "\n--- 보스 ---" << std::endl;
    BossEnemy boss(600, 300);
    player.x = 550;

    boss.printStatus();
    boss.updateAI(player, dt);

    std::cout << "\n보스 데미지:" << std::endl;
    for (int i = 0; i < 5; i++) {
        boss.takeDamage(80);
        boss.printStatus();
    }

    std::cout << "\n=== 적 AI 패턴 ===" << std::endl;
    std::cout << "1. 순찰형: 구역 왕복, 발견 시 추적" << std::endl;
    std::cout << "2. 고정형: 원거리 공격" << std::endl;
    std::cout << "3. 추적형: 플레이어 따라다님" << std::endl;
    std::cout << "4. 점프형: 점프 공격" << std::endl;
    std::cout << "5. 보스: 페이즈별 패턴 변화" << std::endl;

    return 0;
}
