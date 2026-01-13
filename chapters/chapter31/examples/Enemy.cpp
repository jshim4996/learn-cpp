/**
 * Chapter 31 - 횡스크롤 액션 게임
 *
 * 적 구현 (다양한 적 타입)
 *
 * 컴파일: g++ -std=c++17 Enemy.cpp -o EnemyTest
 */
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <cmath>

// 적 상태
enum class EnemyState {
    Idle, Patrol, Chase, Attack, Hurt, Dead
};

// 적 기본 클래스
class ActionEnemy {
protected:
    float x, y;
    float vx = 0, vy = 0;
    float width, height;

    EnemyState state = EnemyState::Idle;
    bool facingRight = false;

    int hp, maxHP;
    int attackDamage;
    float moveSpeed;

    bool onGround = true;
    float stateTimer = 0;

    // 드롭
    int scoreValue = 100;
    float itemDropChance = 0.3f;

public:
    std::string name;

    ActionEnemy(const std::string& n, float x, float y, float w, float h,
                int hp, int dmg, float speed)
        : name(n), x(x), y(y), width(w), height(h),
          hp(hp), maxHP(hp), attackDamage(dmg), moveSpeed(speed) {}

    virtual ~ActionEnemy() = default;

    virtual void update(float dt, float playerX, float playerY) = 0;

    void takeDamage(int damage) {
        if (state == EnemyState::Dead) return;

        hp -= damage;
        std::cout << name << " took " << damage << " damage! HP: " << hp << std::endl;

        if (hp <= 0) {
            die();
        } else {
            state = EnemyState::Hurt;
            stateTimer = 0.3f;
        }
    }

    virtual void die() {
        state = EnemyState::Dead;
        std::cout << name << " defeated! +" << scoreValue << " score" << std::endl;
    }

    void print() const {
        std::cout << name << " (" << x << ", " << y << ") HP:" << hp
                  << " State:";
        switch (state) {
            case EnemyState::Idle: std::cout << "Idle"; break;
            case EnemyState::Patrol: std::cout << "Patrol"; break;
            case EnemyState::Chase: std::cout << "Chase"; break;
            case EnemyState::Attack: std::cout << "Attack"; break;
            case EnemyState::Hurt: std::cout << "Hurt"; break;
            case EnemyState::Dead: std::cout << "Dead"; break;
        }
        std::cout << std::endl;
    }

    // Getters
    float getX() const { return x; }
    float getY() const { return y; }
    bool isDead() const { return state == EnemyState::Dead; }
    int getDamage() const { return attackDamage; }
    int getScore() const { return scoreValue; }

protected:
    float distanceTo(float px, float py) const {
        float dx = px - x;
        float dy = py - y;
        return std::sqrt(dx * dx + dy * dy);
    }

    void faceTarget(float targetX) {
        facingRight = targetX > x;
    }
};

// 일반 졸개
class GruntEnemy : public ActionEnemy {
private:
    float patrolStart, patrolEnd;
    bool patrolRight = true;
    float detectRange = 150;
    float attackRange = 40;
    float attackCooldown = 0;

public:
    GruntEnemy(float x, float y, float patrolDist = 100)
        : ActionEnemy("Grunt", x, y, 28, 32, 30, 10, 80),
          patrolStart(x - patrolDist/2), patrolEnd(x + patrolDist/2) {
        scoreValue = 100;
    }

    void update(float dt, float playerX, float playerY) override {
        if (state == EnemyState::Dead) return;

        // 쿨다운
        if (attackCooldown > 0) attackCooldown -= dt;
        if (stateTimer > 0) {
            stateTimer -= dt;
            if (stateTimer <= 0 && state == EnemyState::Hurt) {
                state = EnemyState::Idle;
            }
            return;
        }

        float dist = distanceTo(playerX, playerY);

        // AI
        if (dist < attackRange && attackCooldown <= 0) {
            state = EnemyState::Attack;
            attackCooldown = 1.0f;
            std::cout << name << " attacks!" << std::endl;
        } else if (dist < detectRange) {
            state = EnemyState::Chase;
            faceTarget(playerX);
            vx = facingRight ? moveSpeed : -moveSpeed;
        } else {
            state = EnemyState::Patrol;
            if (patrolRight) {
                vx = moveSpeed * 0.5f;
                if (x >= patrolEnd) patrolRight = false;
            } else {
                vx = -moveSpeed * 0.5f;
                if (x <= patrolStart) patrolRight = true;
            }
            facingRight = vx > 0;
        }

        // 이동
        x += vx * dt;
    }
};

// 점프 적
class JumperEnemy : public ActionEnemy {
private:
    float jumpForce = 400;
    float jumpCooldown = 0;
    float detectRange = 180;

public:
    JumperEnemy(float x, float y)
        : ActionEnemy("Jumper", x, y, 24, 28, 25, 12, 100) {
        scoreValue = 150;
    }

    void update(float dt, float playerX, float playerY) override {
        if (state == EnemyState::Dead) return;

        if (jumpCooldown > 0) jumpCooldown -= dt;
        if (stateTimer > 0) {
            stateTimer -= dt;
            return;
        }

        // 중력
        vy += 800 * dt;
        if (y >= 300) { // 바닥
            y = 300;
            vy = 0;
            onGround = true;
        }

        float dist = distanceTo(playerX, playerY);

        // 점프 공격
        if (dist < detectRange && onGround && jumpCooldown <= 0) {
            faceTarget(playerX);
            vy = -jumpForce;
            vx = facingRight ? moveSpeed * 1.5f : -moveSpeed * 1.5f;
            onGround = false;
            jumpCooldown = 2.0f;
            state = EnemyState::Attack;
            std::cout << name << " jumps!" << std::endl;
        } else if (onGround) {
            state = EnemyState::Idle;
            vx = 0;
        }

        x += vx * dt;
        y += vy * dt;
    }
};

// 원거리 적
class ShooterEnemy : public ActionEnemy {
private:
    float detectRange = 250;
    float shootCooldown = 0;
    float projectileSpeed = 300;

public:
    ShooterEnemy(float x, float y)
        : ActionEnemy("Shooter", x, y, 28, 36, 20, 8, 0) {
        scoreValue = 120;
    }

    void update(float dt, float playerX, float playerY) override {
        if (state == EnemyState::Dead) return;

        if (shootCooldown > 0) shootCooldown -= dt;
        if (stateTimer > 0) {
            stateTimer -= dt;
            return;
        }

        float dist = distanceTo(playerX, playerY);
        faceTarget(playerX);

        if (dist < detectRange && shootCooldown <= 0) {
            state = EnemyState::Attack;
            shootCooldown = 1.5f;
            shoot(playerX, playerY);
        } else {
            state = EnemyState::Idle;
        }
    }

private:
    void shoot(float targetX, float targetY) {
        std::cout << name << " shoots projectile!" << std::endl;
        // 실제로는 투사체 생성
    }
};

// 보스
class BossEnemy : public ActionEnemy {
private:
    int phase = 1;
    float attackCooldown = 0;
    float phaseThreshold1 = 0.6f;
    float phaseThreshold2 = 0.3f;

    // 패턴
    int currentPattern = 0;
    float patternTimer = 0;

public:
    BossEnemy(float x, float y)
        : ActionEnemy("Boss", x, y, 64, 80, 500, 25, 60) {
        scoreValue = 5000;
    }

    void update(float dt, float playerX, float playerY) override {
        if (state == EnemyState::Dead) return;

        // 페이즈 체크
        float hpPercent = static_cast<float>(hp) / maxHP;
        if (phase == 1 && hpPercent <= phaseThreshold1) {
            phase = 2;
            std::cout << "*** BOSS PHASE 2 ***" << std::endl;
            moveSpeed *= 1.3f;
        } else if (phase == 2 && hpPercent <= phaseThreshold2) {
            phase = 3;
            std::cout << "*** BOSS PHASE 3 ***" << std::endl;
            attackDamage = static_cast<int>(attackDamage * 1.5f);
        }

        if (attackCooldown > 0) attackCooldown -= dt;
        if (stateTimer > 0) {
            stateTimer -= dt;
            return;
        }

        // 항상 추적
        faceTarget(playerX);
        state = EnemyState::Chase;

        float dist = distanceTo(playerX, playerY);

        // 패턴 공격
        if (dist < 100 && attackCooldown <= 0) {
            performPattern();
            attackCooldown = 2.0f / phase;  // 페이즈 높을수록 빠름
        }

        // 이동
        vx = facingRight ? moveSpeed : -moveSpeed;
        x += vx * dt;
    }

    void die() override {
        state = EnemyState::Dead;
        std::cout << "*** BOSS DEFEATED! ***" << std::endl;
        std::cout << "Score: +" << scoreValue << std::endl;
    }

private:
    void performPattern() {
        state = EnemyState::Attack;
        currentPattern = (currentPattern + 1) % 3;

        switch (currentPattern) {
            case 0:
                std::cout << name << " uses Slash Attack!" << std::endl;
                break;
            case 1:
                std::cout << name << " uses Ground Pound!" << std::endl;
                break;
            case 2:
                std::cout << name << " uses Charge Attack!" << std::endl;
                break;
        }
    }
};

// 적 스포너
class EnemySpawner {
private:
    std::vector<std::unique_ptr<ActionEnemy>> enemies;
    int maxEnemies = 10;

public:
    void spawnGrunt(float x, float y) {
        if (enemies.size() < maxEnemies) {
            enemies.push_back(std::make_unique<GruntEnemy>(x, y));
            std::cout << "Spawned Grunt at (" << x << ", " << y << ")" << std::endl;
        }
    }

    void spawnJumper(float x, float y) {
        if (enemies.size() < maxEnemies) {
            enemies.push_back(std::make_unique<JumperEnemy>(x, y));
            std::cout << "Spawned Jumper at (" << x << ", " << y << ")" << std::endl;
        }
    }

    void spawnShooter(float x, float y) {
        if (enemies.size() < maxEnemies) {
            enemies.push_back(std::make_unique<ShooterEnemy>(x, y));
            std::cout << "Spawned Shooter at (" << x << ", " << y << ")" << std::endl;
        }
    }

    void spawnBoss(float x, float y) {
        enemies.push_back(std::make_unique<BossEnemy>(x, y));
        std::cout << "*** BOSS SPAWNED ***" << std::endl;
    }

    void update(float dt, float playerX, float playerY) {
        for (auto& enemy : enemies) {
            enemy->update(dt, playerX, playerY);
        }

        // 죽은 적 제거
        enemies.erase(
            std::remove_if(enemies.begin(), enemies.end(),
                [](const auto& e) { return e->isDead(); }),
            enemies.end()
        );
    }

    void printAll() const {
        std::cout << "Enemies (" << enemies.size() << "):" << std::endl;
        for (const auto& e : enemies) {
            std::cout << "  ";
            e->print();
        }
    }

    size_t count() const { return enemies.size(); }
};

int main() {
    std::cout << "=== Action Enemy Test ===" << std::endl;

    EnemySpawner spawner;
    float playerX = 200, playerY = 300;
    float dt = 0.05f;

    // 적 스폰
    std::cout << "\n--- 적 스폰 ---" << std::endl;
    spawner.spawnGrunt(300, 300);
    spawner.spawnJumper(400, 300);
    spawner.spawnShooter(500, 300);
    spawner.printAll();

    // AI 시뮬레이션
    std::cout << "\n--- AI 시뮬레이션 ---" << std::endl;
    for (int i = 0; i < 10; i++) {
        spawner.update(dt, playerX, playerY);
    }
    spawner.printAll();

    // 보스 전투
    std::cout << "\n--- 보스 전투 ---" << std::endl;
    spawner.spawnBoss(600, 300);

    // 보스 데미지
    // 직접 접근이 어려우므로 간략화
    BossEnemy boss(600, 300);
    for (int i = 0; i < 5; i++) {
        boss.update(dt, playerX, playerY);
        boss.takeDamage(80);
        boss.print();
    }

    return 0;
}
