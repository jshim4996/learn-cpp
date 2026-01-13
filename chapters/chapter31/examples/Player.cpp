/**
 * Chapter 31 - 횡스크롤 액션 게임
 *
 * 플레이어 구현
 *
 * 컴파일: g++ -std=c++17 Player.cpp -o PlayerTest
 */
#include <iostream>
#include <string>
#include <cmath>
#include <algorithm>

// 플레이어 상태
enum class PlayerState {
    Idle, Walk, Run, Jump, Fall, Attack, Dash, Hurt, Dead
};

// 공격 타입
enum class AttackType {
    None, Normal, Heavy, Aerial, Dash
};

// 플레이어 클래스 (횡스크롤 액션용)
class ActionPlayer {
private:
    // 위치/물리
    float x, y;
    float vx = 0, vy = 0;
    float width = 32, height = 48;

    // 상태
    PlayerState state = PlayerState::Idle;
    bool facingRight = true;
    bool onGround = false;

    // 스탯
    int hp = 100, maxHP = 100;
    int attack = 15;
    float moveSpeed = 200;
    float runSpeed = 350;
    float jumpForce = 450;
    float dashSpeed = 500;

    // 전투
    AttackType currentAttack = AttackType::None;
    float attackTimer = 0;
    float attackDuration = 0.25f;
    int comboCount = 0;
    float comboTimer = 0;
    float comboDuration = 0.5f;

    // 대시
    bool isDashing = false;
    float dashTimer = 0;
    float dashDuration = 0.2f;
    float dashCooldown = 0;
    float dashCooldownMax = 0.8f;

    // 무적
    bool invincible = false;
    float invTimer = 0;

    // 물리 상수
    const float GRAVITY = 1200;
    const float MAX_FALL = 800;

    // 입력 상태
    bool inputLeft = false, inputRight = false;
    bool inputJump = false, inputAttack = false;
    bool inputDash = false, inputRun = false;

public:
    ActionPlayer(float startX, float startY)
        : x(startX), y(startY) {}

    // 입력 설정
    void setInput(bool left, bool right, bool jump, bool attack, bool dash, bool run) {
        inputLeft = left;
        inputRight = right;
        inputJump = jump;
        inputAttack = attack;
        inputDash = dash;
        inputRun = run;
    }

    // 업데이트
    void update(float dt) {
        if (state == PlayerState::Dead) return;

        // 타이머 업데이트
        updateTimers(dt);

        // 입력 처리
        handleMovement(dt);
        handleJump();
        handleDash(dt);
        handleAttack();

        // 물리
        applyGravity(dt);
        applyMovement(dt);

        // 상태 업데이트
        updateState();
    }

    // 데미지
    void takeDamage(int damage) {
        if (invincible || state == PlayerState::Dead) return;

        hp -= damage;
        std::cout << "Player hit! HP: " << hp << "/" << maxHP << std::endl;

        if (hp <= 0) {
            hp = 0;
            die();
        } else {
            hurt();
        }
    }

    // 공격 히트박스 (현재 공격 중일 때)
    bool getAttackHitbox(float& hx, float& hy, float& hw, float& hh) const {
        if (currentAttack == AttackType::None) return false;

        hw = 40;
        hh = 30;
        hx = facingRight ? x + width : x - hw;
        hy = y + height / 2 - hh / 2;

        return true;
    }

    int getAttackDamage() const {
        int baseDmg = attack;
        switch (currentAttack) {
            case AttackType::Normal: return baseDmg;
            case AttackType::Heavy: return baseDmg * 2;
            case AttackType::Aerial: return static_cast<int>(baseDmg * 1.5f);
            case AttackType::Dash: return static_cast<int>(baseDmg * 1.8f);
            default: return 0;
        }
    }

    // 상태 출력
    void print() const {
        std::cout << "Player: (" << x << ", " << y << ")";
        std::cout << " HP: " << hp << "/" << maxHP;
        std::cout << " State: ";
        switch (state) {
            case PlayerState::Idle: std::cout << "Idle"; break;
            case PlayerState::Walk: std::cout << "Walk"; break;
            case PlayerState::Run: std::cout << "Run"; break;
            case PlayerState::Jump: std::cout << "Jump"; break;
            case PlayerState::Fall: std::cout << "Fall"; break;
            case PlayerState::Attack: std::cout << "Attack"; break;
            case PlayerState::Dash: std::cout << "Dash"; break;
            case PlayerState::Hurt: std::cout << "Hurt"; break;
            case PlayerState::Dead: std::cout << "Dead"; break;
        }
        if (comboCount > 0) std::cout << " Combo:" << comboCount;
        std::cout << std::endl;
    }

    // Getters/Setters
    float getX() const { return x; }
    float getY() const { return y; }
    void setPosition(float newX, float newY) { x = newX; y = newY; }
    void setOnGround(bool g) { onGround = g; if (g) vy = 0; }
    PlayerState getState() const { return state; }
    int getHP() const { return hp; }

private:
    void updateTimers(float dt) {
        // 공격 타이머
        if (attackTimer > 0) {
            attackTimer -= dt;
            if (attackTimer <= 0) {
                currentAttack = AttackType::None;
            }
        }

        // 콤보 타이머
        if (comboTimer > 0) {
            comboTimer -= dt;
            if (comboTimer <= 0) {
                comboCount = 0;
            }
        }

        // 대시 쿨다운
        if (dashCooldown > 0) {
            dashCooldown -= dt;
        }

        // 대시 타이머
        if (isDashing) {
            dashTimer -= dt;
            if (dashTimer <= 0) {
                isDashing = false;
                vx = 0;
            }
        }

        // 무적 타이머
        if (invincible) {
            invTimer -= dt;
            if (invTimer <= 0) {
                invincible = false;
            }
        }
    }

    void handleMovement(float dt) {
        if (isDashing || state == PlayerState::Attack || state == PlayerState::Hurt) return;

        float targetSpeed = inputRun ? runSpeed : moveSpeed;

        if (inputLeft && !inputRight) {
            vx = -targetSpeed;
            facingRight = false;
        } else if (inputRight && !inputLeft) {
            vx = targetSpeed;
            facingRight = true;
        } else {
            vx = 0;
        }
    }

    void handleJump() {
        if (inputJump && onGround && state != PlayerState::Attack) {
            vy = -jumpForce;
            onGround = false;
            std::cout << "Jump!" << std::endl;
        }
    }

    void handleDash(float dt) {
        if (inputDash && dashCooldown <= 0 && !isDashing) {
            isDashing = true;
            dashTimer = dashDuration;
            dashCooldown = dashCooldownMax;
            invincible = true;
            invTimer = dashDuration;

            vx = facingRight ? dashSpeed : -dashSpeed;
            vy = 0;

            std::cout << "Dash!" << std::endl;
        }
    }

    void handleAttack() {
        if (!inputAttack || currentAttack != AttackType::None) return;
        if (isDashing) return;

        attackTimer = attackDuration;

        // 공격 타입 결정
        if (isDashing) {
            currentAttack = AttackType::Dash;
        } else if (!onGround) {
            currentAttack = AttackType::Aerial;
        } else if (comboCount >= 2) {
            currentAttack = AttackType::Heavy;
            comboCount = 0;
        } else {
            currentAttack = AttackType::Normal;
            comboCount++;
            comboTimer = comboDuration;
        }

        std::cout << "Attack! (";
        switch (currentAttack) {
            case AttackType::Normal: std::cout << "Normal"; break;
            case AttackType::Heavy: std::cout << "Heavy"; break;
            case AttackType::Aerial: std::cout << "Aerial"; break;
            case AttackType::Dash: std::cout << "Dash"; break;
            default: break;
        }
        std::cout << ") Damage: " << getAttackDamage() << std::endl;
    }

    void applyGravity(float dt) {
        if (!onGround && !isDashing) {
            vy += GRAVITY * dt;
            vy = std::min(vy, MAX_FALL);
        }
    }

    void applyMovement(float dt) {
        x += vx * dt;
        y += vy * dt;
    }

    void updateState() {
        if (state == PlayerState::Dead) return;

        if (isDashing) {
            state = PlayerState::Dash;
        } else if (currentAttack != AttackType::None) {
            state = PlayerState::Attack;
        } else if (!onGround) {
            state = vy < 0 ? PlayerState::Jump : PlayerState::Fall;
        } else if (std::abs(vx) > runSpeed * 0.9f) {
            state = PlayerState::Run;
        } else if (std::abs(vx) > 1) {
            state = PlayerState::Walk;
        } else {
            state = PlayerState::Idle;
        }
    }

    void hurt() {
        state = PlayerState::Hurt;
        invincible = true;
        invTimer = 1.0f;
        vx = facingRight ? -150 : 150;
        vy = -200;
    }

    void die() {
        state = PlayerState::Dead;
        std::cout << "Player died!" << std::endl;
    }
};

int main() {
    std::cout << "=== Action Player Test ===" << std::endl;

    ActionPlayer player(100, 300);
    float dt = 0.016f;

    // 초기 상태
    player.setOnGround(true);
    player.print();

    // 이동
    std::cout << "\n--- 이동 ---" << std::endl;
    player.setInput(false, true, false, false, false, false);
    for (int i = 0; i < 5; i++) {
        player.update(dt);
    }
    player.print();

    // 달리기
    std::cout << "\n--- 달리기 ---" << std::endl;
    player.setInput(false, true, false, false, false, true);
    for (int i = 0; i < 5; i++) {
        player.update(dt);
    }
    player.print();

    // 점프
    std::cout << "\n--- 점프 ---" << std::endl;
    player.setInput(false, false, true, false, false, false);
    player.update(dt);
    player.setInput(false, false, false, false, false, false);
    for (int i = 0; i < 20; i++) {
        player.update(dt);
        if (player.getY() >= 300) {
            player.setPosition(player.getX(), 300);
            player.setOnGround(true);
            break;
        }
    }
    player.print();

    // 공격 콤보
    std::cout << "\n--- 공격 콤보 ---" << std::endl;
    for (int combo = 0; combo < 3; combo++) {
        player.setInput(false, false, false, true, false, false);
        player.update(dt);
        player.setInput(false, false, false, false, false, false);
        for (int i = 0; i < 10; i++) {
            player.update(dt);
        }
    }

    // 대시
    std::cout << "\n--- 대시 ---" << std::endl;
    player.setInput(false, true, false, false, true, false);
    player.update(dt);
    player.print();

    for (int i = 0; i < 15; i++) {
        player.setInput(false, false, false, false, false, false);
        player.update(dt);
    }
    player.print();

    // 데미지
    std::cout << "\n--- 데미지 ---" << std::endl;
    player.setOnGround(true);
    player.takeDamage(30);
    player.print();

    return 0;
}
