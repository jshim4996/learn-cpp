/**
 * Chapter 29 - 플레이어 클래스
 *
 * 플레이어 캐릭터 구현
 *
 * 컴파일: g++ -std=c++17 Player.cpp -o Player
 */
#include <iostream>
#include <string>
#include <cmath>
#include <algorithm>

// 방향
enum class Direction {
    Left,
    Right
};

// 플레이어 상태
enum class PlayerState {
    Idle,
    Walking,
    Running,
    Jumping,
    Falling,
    Attacking,
    Hurt,
    Dead
};

std::string stateToString(PlayerState state) {
    switch (state) {
        case PlayerState::Idle: return "Idle";
        case PlayerState::Walking: return "Walking";
        case PlayerState::Running: return "Running";
        case PlayerState::Jumping: return "Jumping";
        case PlayerState::Falling: return "Falling";
        case PlayerState::Attacking: return "Attacking";
        case PlayerState::Hurt: return "Hurt";
        case PlayerState::Dead: return "Dead";
    }
    return "Unknown";
}

// 입력 상태
struct InputState {
    bool left = false;
    bool right = false;
    bool jump = false;
    bool attack = false;
    bool run = false;
};

// 플레이어 스탯
struct PlayerStats {
    int maxHP = 100;
    int currentHP = 100;
    int attack = 10;
    int defense = 5;
    float moveSpeed = 150.0f;
    float runSpeed = 250.0f;
    float jumpForce = 400.0f;
};

// 플레이어 클래스
class Player {
private:
    // 위치 및 물리
    float x = 0, y = 0;
    float velocityX = 0, velocityY = 0;
    float width = 32, height = 48;

    // 상태
    PlayerState state = PlayerState::Idle;
    Direction facing = Direction::Right;
    bool onGround = false;
    bool canMove = true;
    bool invincible = false;
    float invincibleTimer = 0;

    // 공격
    bool isAttacking = false;
    float attackTimer = 0;
    float attackDuration = 0.3f;
    float attackCooldown = 0.5f;
    float attackCooldownTimer = 0;

    // 스탯
    PlayerStats stats;

    // 물리 상수
    const float GRAVITY = 980.0f;
    const float MAX_FALL_SPEED = 600.0f;
    const float COYOTE_TIME = 0.1f;  // 절벽에서 떨어진 후 점프 허용 시간
    float coyoteTimer = 0;

public:
    Player(float startX, float startY)
        : x(startX), y(startY) {}

    // 입력 처리
    void handleInput(const InputState& input) {
        if (!canMove || state == PlayerState::Dead) return;

        // 좌우 이동
        if (input.left && !input.right) {
            float speed = input.run ? stats.runSpeed : stats.moveSpeed;
            velocityX = -speed;
            facing = Direction::Left;
        } else if (input.right && !input.left) {
            float speed = input.run ? stats.runSpeed : stats.moveSpeed;
            velocityX = speed;
            facing = Direction::Right;
        } else {
            velocityX = 0;
        }

        // 점프
        if (input.jump && canJump()) {
            jump();
        }

        // 공격
        if (input.attack && canAttack()) {
            attack();
        }
    }

    // 업데이트
    void update(float deltaTime) {
        if (state == PlayerState::Dead) return;

        // 물리 업데이트
        updatePhysics(deltaTime);

        // 공격 타이머
        updateAttack(deltaTime);

        // 무적 타이머
        updateInvincibility(deltaTime);

        // 코요테 타임
        if (onGround) {
            coyoteTimer = COYOTE_TIME;
        } else {
            coyoteTimer -= deltaTime;
        }

        // 상태 업데이트
        updateState();
    }

    // 데미지 받기
    void takeDamage(int damage) {
        if (invincible || state == PlayerState::Dead) return;

        int actualDamage = std::max(1, damage - stats.defense);
        stats.currentHP -= actualDamage;

        std::cout << "Player took " << actualDamage << " damage! HP: "
                  << stats.currentHP << "/" << stats.maxHP << std::endl;

        if (stats.currentHP <= 0) {
            die();
        } else {
            hurt();
        }
    }

    // 회복
    void heal(int amount) {
        stats.currentHP = std::min(stats.maxHP, stats.currentHP + amount);
        std::cout << "Player healed " << amount << "! HP: "
                  << stats.currentHP << "/" << stats.maxHP << std::endl;
    }

    // 상태 출력
    void printStatus() const {
        std::cout << "Player Status:" << std::endl;
        std::cout << "  Position: (" << x << ", " << y << ")" << std::endl;
        std::cout << "  Velocity: (" << velocityX << ", " << velocityY << ")" << std::endl;
        std::cout << "  State: " << stateToString(state) << std::endl;
        std::cout << "  Facing: " << (facing == Direction::Left ? "Left" : "Right") << std::endl;
        std::cout << "  OnGround: " << (onGround ? "Yes" : "No") << std::endl;
        std::cout << "  HP: " << stats.currentHP << "/" << stats.maxHP << std::endl;
        if (invincible) {
            std::cout << "  Invincible: " << invincibleTimer << "s" << std::endl;
        }
    }

    // Getters
    float getX() const { return x; }
    float getY() const { return y; }
    float getWidth() const { return width; }
    float getHeight() const { return height; }
    PlayerState getState() const { return state; }
    Direction getFacing() const { return facing; }
    bool isOnGround() const { return onGround; }
    int getHP() const { return stats.currentHP; }
    int getMaxHP() const { return stats.maxHP; }

    // Setters
    void setPosition(float newX, float newY) { x = newX; y = newY; }
    void setOnGround(bool grounded) { onGround = grounded; if (grounded) velocityY = 0; }

private:
    void updatePhysics(float deltaTime) {
        // 중력
        if (!onGround) {
            velocityY += GRAVITY * deltaTime;
            velocityY = std::min(velocityY, MAX_FALL_SPEED);
        }

        // 이동
        x += velocityX * deltaTime;
        y += velocityY * deltaTime;
    }

    void updateAttack(float deltaTime) {
        if (isAttacking) {
            attackTimer -= deltaTime;
            if (attackTimer <= 0) {
                isAttacking = false;
                canMove = true;
            }
        }

        if (attackCooldownTimer > 0) {
            attackCooldownTimer -= deltaTime;
        }
    }

    void updateInvincibility(float deltaTime) {
        if (invincible) {
            invincibleTimer -= deltaTime;
            if (invincibleTimer <= 0) {
                invincible = false;
            }
        }
    }

    void updateState() {
        if (state == PlayerState::Dead) return;
        if (state == PlayerState::Hurt) return;  // 피격 애니메이션 완료 대기

        if (isAttacking) {
            state = PlayerState::Attacking;
        } else if (!onGround) {
            state = (velocityY < 0) ? PlayerState::Jumping : PlayerState::Falling;
        } else if (std::abs(velocityX) > stats.moveSpeed * 0.9f) {
            state = PlayerState::Running;
        } else if (std::abs(velocityX) > 1.0f) {
            state = PlayerState::Walking;
        } else {
            state = PlayerState::Idle;
        }
    }

    bool canJump() const {
        return (onGround || coyoteTimer > 0) && velocityY >= 0;
    }

    void jump() {
        velocityY = -stats.jumpForce;
        onGround = false;
        coyoteTimer = 0;
        std::cout << "Player jumped!" << std::endl;
    }

    bool canAttack() const {
        return !isAttacking && attackCooldownTimer <= 0 && onGround;
    }

    void attack() {
        isAttacking = true;
        attackTimer = attackDuration;
        attackCooldownTimer = attackCooldown;
        canMove = false;

        std::cout << "Player attacks! (damage: " << stats.attack << ")" << std::endl;
    }

    void hurt() {
        state = PlayerState::Hurt;
        invincible = true;
        invincibleTimer = 1.0f;  // 1초 무적

        // 넉백
        velocityX = (facing == Direction::Right) ? -100 : 100;
        velocityY = -150;
        onGround = false;
    }

    void die() {
        state = PlayerState::Dead;
        stats.currentHP = 0;
        canMove = false;
        std::cout << "Player died!" << std::endl;
    }
};

int main() {
    std::cout << "=== 플레이어 클래스 ===" << std::endl;

    Player player(100, 300);

    std::cout << "\n--- 초기 상태 ---" << std::endl;
    player.printStatus();

    // 이동 시뮬레이션
    std::cout << "\n--- 이동 시뮬레이션 ---" << std::endl;

    InputState input;
    float dt = 0.016f;

    // 오른쪽 걷기
    input.right = true;
    for (int i = 0; i < 5; i++) {
        player.handleInput(input);
        player.update(dt);
    }
    std::cout << "After walking right:" << std::endl;
    player.printStatus();

    // 달리기
    input.run = true;
    for (int i = 0; i < 5; i++) {
        player.handleInput(input);
        player.update(dt);
    }
    std::cout << "\nAfter running:" << std::endl;
    player.printStatus();

    // 점프
    std::cout << "\n--- 점프 ---" << std::endl;
    player.setOnGround(true);
    input = {};
    input.jump = true;
    player.handleInput(input);
    player.update(dt);

    for (int i = 0; i < 20; i++) {
        input.jump = false;
        player.handleInput(input);
        player.update(dt);
        if (i % 5 == 0) {
            std::cout << "Jump frame " << i << ": y=" << player.getY()
                      << " state=" << stateToString(player.getState()) << std::endl;
        }
    }

    // 공격
    std::cout << "\n--- 공격 ---" << std::endl;
    player.setOnGround(true);
    player.setPosition(player.getX(), 300);
    input = {};
    input.attack = true;
    player.handleInput(input);
    player.update(dt);
    player.printStatus();

    // 데미지
    std::cout << "\n--- 데미지 받기 ---" << std::endl;
    player.setOnGround(true);
    for (int i = 0; i < 10; i++) {
        player.update(dt);
    }
    player.takeDamage(30);
    player.printStatus();

    // 회복
    std::cout << "\n--- 회복 ---" << std::endl;
    player.heal(20);
    player.printStatus();

    // 사망
    std::cout << "\n--- 사망 ---" << std::endl;
    player.takeDamage(100);
    player.takeDamage(100);  // 무적이라 무시됨
    player.printStatus();

    std::cout << "\n=== 플레이어 구현 포인트 ===" << std::endl;
    std::cout << "- 상태 머신으로 애니메이션 연결" << std::endl;
    std::cout << "- 코요테 타임 (절벽 점프)" << std::endl;
    std::cout << "- 공격 쿨다운" << std::endl;
    std::cout << "- 피격 무적 시간" << std::endl;
    std::cout << "- 넉백 효과" << std::endl;

    return 0;
}
