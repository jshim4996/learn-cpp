/**
 * Chapter 30 - 점프
 *
 * 다양한 점프 메카닉 구현
 *
 * 컴파일: g++ -std=c++17 Jump.cpp -o Jump
 */
#include <iostream>
#include <cmath>
#include <string>
#include <algorithm>

// 점프 타입
enum class JumpType {
    Fixed,          // 고정 높이
    Variable,       // 가변 높이 (버튼 누른 시간)
    Double,         // 이단 점프
    Wall,           // 벽 점프
    Dash            // 대시 점프
};

// 점프 상태
enum class JumpState {
    Grounded,
    Rising,
    Falling,
    WallSliding
};

std::string stateToString(JumpState state) {
    switch (state) {
        case JumpState::Grounded: return "Grounded";
        case JumpState::Rising: return "Rising";
        case JumpState::Falling: return "Falling";
        case JumpState::WallSliding: return "WallSliding";
    }
    return "Unknown";
}

// 점프 캐릭터
class JumpCharacter {
private:
    // 위치 및 속도
    float x = 0, y = 0;
    float velocityX = 0, velocityY = 0;

    // 점프 상태
    JumpState state = JumpState::Grounded;
    bool jumpPressed = false;
    bool jumpHeld = false;
    float jumpHoldTime = 0;

    // 점프 파라미터
    float jumpForce = 400.0f;          // 초기 점프 힘
    float jumpHoldForce = 200.0f;      // 점프 버튼 유지 시 추가 힘
    float maxJumpHoldTime = 0.2f;      // 최대 점프 홀드 시간
    float gravity = 980.0f;
    float maxFallSpeed = 600.0f;

    // 이단 점프
    int maxJumps = 2;
    int jumpsRemaining = 2;

    // 벽 점프
    bool touchingWallLeft = false;
    bool touchingWallRight = false;
    float wallSlideSpeed = 100.0f;
    float wallJumpForceX = 300.0f;
    float wallJumpForceY = 350.0f;

    // 코요테 타임 & 점프 버퍼
    float coyoteTime = 0.1f;           // 절벽에서 떨어진 후 점프 허용 시간
    float coyoteTimer = 0;
    float jumpBufferTime = 0.1f;       // 착지 전 점프 입력 유지 시간
    float jumpBufferTimer = 0;

    // 에이펙스 수정자 (정점에서 잠시 떠있는 효과)
    float apexThreshold = 50.0f;       // 에이펙스 판정 속도
    float apexGravityMultiplier = 0.5f;

public:
    // 입력 처리
    void setJumpInput(bool pressed, bool held) {
        jumpPressed = pressed;
        jumpHeld = held;

        // 점프 버퍼
        if (pressed) {
            jumpBufferTimer = jumpBufferTime;
        }
    }

    void setWallTouch(bool left, bool right) {
        touchingWallLeft = left;
        touchingWallRight = right;
    }

    void setGrounded(bool grounded) {
        if (grounded && state != JumpState::Grounded) {
            // 착지
            state = JumpState::Grounded;
            velocityY = 0;
            jumpsRemaining = maxJumps;
            coyoteTimer = coyoteTime;

            // 버퍼된 점프 체크
            if (jumpBufferTimer > 0) {
                jump();
            }
        } else if (!grounded && state == JumpState::Grounded) {
            // 절벽에서 떨어짐
            state = JumpState::Falling;
        }
    }

    // 점프 시도
    bool tryJump() {
        if (jumpBufferTimer <= 0) return false;

        // 바닥 또는 코요테 타임
        if (state == JumpState::Grounded || coyoteTimer > 0) {
            jump();
            return true;
        }

        // 이단 점프
        if (jumpsRemaining > 0 && state != JumpState::Grounded) {
            doubleJump();
            return true;
        }

        // 벽 점프
        if (state == JumpState::WallSliding) {
            wallJump();
            return true;
        }

        return false;
    }

    // 업데이트
    void update(float deltaTime) {
        // 타이머 업데이트
        if (coyoteTimer > 0) coyoteTimer -= deltaTime;
        if (jumpBufferTimer > 0) jumpBufferTimer -= deltaTime;

        // 점프 시도
        if (jumpPressed) {
            tryJump();
            jumpPressed = false;
        }

        // 가변 점프 (버튼 유지 시 더 높이)
        if (jumpHeld && state == JumpState::Rising && jumpHoldTime < maxJumpHoldTime) {
            velocityY -= jumpHoldForce * deltaTime;
            jumpHoldTime += deltaTime;
        }

        // 중력 적용
        float currentGravity = gravity;

        // 에이펙스 수정자
        if (std::abs(velocityY) < apexThreshold && state != JumpState::Grounded) {
            currentGravity *= apexGravityMultiplier;
        }

        // 벽 슬라이딩
        if ((touchingWallLeft || touchingWallRight) && velocityY > 0) {
            state = JumpState::WallSliding;
            velocityY = std::min(velocityY, wallSlideSpeed);
        } else {
            velocityY += currentGravity * deltaTime;
        }

        // 최대 낙하 속도
        velocityY = std::min(velocityY, maxFallSpeed);

        // 상태 업데이트
        if (state != JumpState::Grounded && state != JumpState::WallSliding) {
            state = (velocityY < 0) ? JumpState::Rising : JumpState::Falling;
        }

        // 위치 업데이트
        x += velocityX * deltaTime;
        y += velocityY * deltaTime;
    }

    // 상태 출력
    void printStatus() const {
        std::cout << "Jump Character: y=" << y << " vy=" << velocityY
                  << " state=" << stateToString(state)
                  << " jumps=" << jumpsRemaining << "/" << maxJumps;
        if (coyoteTimer > 0) std::cout << " [Coyote]";
        if (jumpBufferTimer > 0) std::cout << " [Buffered]";
        std::cout << std::endl;
    }

    // Getters
    float getY() const { return y; }
    float getVelocityY() const { return velocityY; }
    JumpState getState() const { return state; }

    void setPosition(float newX, float newY) { x = newX; y = newY; }

private:
    void jump() {
        velocityY = -jumpForce;
        state = JumpState::Rising;
        jumpsRemaining--;
        jumpHoldTime = 0;
        coyoteTimer = 0;
        jumpBufferTimer = 0;
        std::cout << "  >> JUMP!" << std::endl;
    }

    void doubleJump() {
        velocityY = -jumpForce * 0.9f;  // 이단 점프는 약간 약함
        state = JumpState::Rising;
        jumpsRemaining--;
        jumpHoldTime = maxJumpHoldTime;  // 가변 점프 비활성화
        std::cout << "  >> DOUBLE JUMP!" << std::endl;
    }

    void wallJump() {
        float directionX = touchingWallLeft ? 1.0f : -1.0f;
        velocityX = wallJumpForceX * directionX;
        velocityY = -wallJumpForceY;
        state = JumpState::Rising;
        jumpsRemaining = maxJumps - 1;  // 벽 점프 후 1회 이단 점프 가능
        jumpHoldTime = maxJumpHoldTime;
        std::cout << "  >> WALL JUMP!" << std::endl;
    }
};

int main() {
    std::cout << "=== 점프 메카닉 ===" << std::endl;

    JumpCharacter character;
    float groundY = 300;
    float dt = 0.016f;

    // 1. 기본 점프
    std::cout << "\n--- 1. 기본 점프 ---" << std::endl;
    character.setPosition(0, groundY);
    character.setGrounded(true);
    character.printStatus();

    character.setJumpInput(true, true);
    for (int frame = 0; frame < 60; frame++) {
        character.update(dt);

        // 바닥 충돌
        if (character.getY() >= groundY) {
            character.setPosition(0, groundY);
            character.setGrounded(true);
        }

        if (frame % 10 == 0) {
            character.printStatus();
        }
    }

    // 2. 가변 점프 (짧게 누름 vs 길게 누름)
    std::cout << "\n--- 2. 가변 점프 ---" << std::endl;

    // 짧게 누름
    std::cout << "\n[Short Press]" << std::endl;
    character.setPosition(0, groundY);
    character.setGrounded(true);
    character.setJumpInput(true, true);
    character.update(dt);
    character.setJumpInput(false, false);  // 바로 뗌

    float peakY = groundY;
    for (int frame = 0; frame < 60; frame++) {
        character.update(dt);
        peakY = std::min(peakY, character.getY());
        if (character.getY() >= groundY) {
            character.setGrounded(true);
            break;
        }
    }
    std::cout << "Peak height (short): " << (groundY - peakY) << "px" << std::endl;

    // 길게 누름
    std::cout << "\n[Long Press]" << std::endl;
    character.setPosition(0, groundY);
    character.setGrounded(true);
    character.setJumpInput(true, true);

    peakY = groundY;
    for (int frame = 0; frame < 60; frame++) {
        // 처음 15프레임 동안 버튼 유지
        if (frame >= 15) {
            character.setJumpInput(false, false);
        }
        character.update(dt);
        peakY = std::min(peakY, character.getY());
        if (character.getY() >= groundY && frame > 5) {
            character.setGrounded(true);
            break;
        }
    }
    std::cout << "Peak height (long): " << (groundY - peakY) << "px" << std::endl;

    // 3. 이단 점프
    std::cout << "\n--- 3. 이단 점프 ---" << std::endl;
    character.setPosition(0, groundY);
    character.setGrounded(true);

    // 첫 번째 점프
    character.setJumpInput(true, false);
    character.update(dt);
    character.printStatus();

    // 공중에서 이단 점프
    for (int frame = 0; frame < 20; frame++) {
        character.update(dt);
    }
    std::cout << "\nIn air:" << std::endl;
    character.printStatus();

    character.setJumpInput(true, false);
    character.update(dt);
    character.printStatus();

    // 4. 코요테 타임
    std::cout << "\n--- 4. 코요테 타임 ---" << std::endl;
    character.setPosition(0, groundY);
    character.setGrounded(true);
    character.update(dt);

    // 절벽에서 떨어짐
    character.setGrounded(false);
    std::cout << "Walked off ledge" << std::endl;
    character.printStatus();

    // 조금 기다린 후 점프 (코요테 타임 내)
    character.update(dt * 2);
    std::cout << "After 2 frames:" << std::endl;
    character.printStatus();

    character.setJumpInput(true, false);
    character.update(dt);
    character.printStatus();

    // 5. 점프 버퍼
    std::cout << "\n--- 5. 점프 버퍼 ---" << std::endl;
    character.setPosition(0, groundY - 50);  // 공중에서 시작
    character.setGrounded(false);

    // 착지 전 점프 입력
    std::cout << "Pre-input jump while in air" << std::endl;
    character.setJumpInput(true, true);
    character.printStatus();

    // 착지 (버퍼된 점프 자동 실행)
    character.setPosition(0, groundY);
    character.setGrounded(true);
    std::cout << "Landed with buffered jump:" << std::endl;
    character.printStatus();

    std::cout << "\n=== 점프 메카닉 팁 ===" << std::endl;
    std::cout << "1. 가변 점프: 버튼 유지 시간으로 높이 조절" << std::endl;
    std::cout << "2. 코요테 타임: 절벽에서 떨어진 직후 점프 허용" << std::endl;
    std::cout << "3. 점프 버퍼: 착지 직전 입력을 기억" << std::endl;
    std::cout << "4. 에이펙스 수정자: 정점에서 잠시 떠있는 느낌" << std::endl;
    std::cout << "5. 이단 점프: 공중에서 추가 점프" << std::endl;
    std::cout << "6. 벽 점프: 벽에서 반대로 점프" << std::endl;

    return 0;
}
