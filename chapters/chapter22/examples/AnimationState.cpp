/**
 * Chapter 22 - 애니메이션 상태 관리
 *
 * 상태 기반 애니메이션 시스템
 */
#include <iostream>
#include <string>
#include <unordered_map>
#include <functional>

// 애니메이션 상태
enum class AnimState {
    Idle,
    Walk,
    Run,
    Jump,
    Fall,
    Attack,
    Hurt,
    Die
};

std::string animStateToString(AnimState state) {
    switch (state) {
        case AnimState::Idle: return "Idle";
        case AnimState::Walk: return "Walk";
        case AnimState::Run: return "Run";
        case AnimState::Jump: return "Jump";
        case AnimState::Fall: return "Fall";
        case AnimState::Attack: return "Attack";
        case AnimState::Hurt: return "Hurt";
        case AnimState::Die: return "Die";
    }
    return "Unknown";
}

// 상태 전환 규칙
struct AnimTransition {
    AnimState from;
    AnimState to;
    std::function<bool()> condition;
    int priority = 0;  // 높을수록 우선
};

// 애니메이션 상태 머신
class AnimationStateMachine {
private:
    AnimState currentState = AnimState::Idle;
    AnimState previousState = AnimState::Idle;
    std::unordered_map<AnimState, std::vector<AnimTransition>> transitions;
    bool stateChanged = false;

    // 상태별 콜백
    std::unordered_map<AnimState, std::function<void()>> onEnterCallbacks;
    std::unordered_map<AnimState, std::function<void()>> onExitCallbacks;

public:
    // 전환 규칙 추가
    void addTransition(AnimState from, AnimState to,
                       std::function<bool()> condition, int priority = 0) {
        transitions[from].push_back({from, to, condition, priority});
    }

    // 콜백 설정
    void onEnter(AnimState state, std::function<void()> callback) {
        onEnterCallbacks[state] = callback;
    }

    void onExit(AnimState state, std::function<void()> callback) {
        onExitCallbacks[state] = callback;
    }

    // 강제 상태 변경
    void forceState(AnimState newState) {
        if (currentState == newState) return;

        // Exit 콜백
        if (onExitCallbacks.count(currentState)) {
            onExitCallbacks[currentState]();
        }

        previousState = currentState;
        currentState = newState;
        stateChanged = true;

        std::cout << "State: " << animStateToString(previousState)
                  << " -> " << animStateToString(currentState) << std::endl;

        // Enter 콜백
        if (onEnterCallbacks.count(currentState)) {
            onEnterCallbacks[currentState]();
        }
    }

    // 조건에 따른 자동 전환 (매 프레임 호출)
    void update() {
        stateChanged = false;

        if (transitions.count(currentState) == 0) return;

        auto& possibleTransitions = transitions[currentState];

        // 우선순위 정렬
        AnimTransition* bestTransition = nullptr;
        for (auto& trans : possibleTransitions) {
            if (trans.condition()) {
                if (!bestTransition || trans.priority > bestTransition->priority) {
                    bestTransition = &trans;
                }
            }
        }

        if (bestTransition) {
            forceState(bestTransition->to);
        }
    }

    AnimState getState() const { return currentState; }
    AnimState getPreviousState() const { return previousState; }
    bool hasStateChanged() const { return stateChanged; }
};

// 플레이어 캐릭터 예제
class Player {
public:
    // 물리 상태
    float velocityX = 0;
    float velocityY = 0;
    bool onGround = true;

    // 입력 상태
    bool inputLeft = false;
    bool inputRight = false;
    bool inputJump = false;
    bool inputRun = false;
    bool inputAttack = false;

    // 게임 상태
    int hp = 100;
    bool isAttacking = false;
    float attackTimer = 0;

    // 애니메이션 상태 머신
    AnimationStateMachine animFSM;

    void setupAnimations() {
        // Idle에서 다른 상태로
        animFSM.addTransition(AnimState::Idle, AnimState::Walk,
            [this]() { return (inputLeft || inputRight) && !inputRun; });

        animFSM.addTransition(AnimState::Idle, AnimState::Run,
            [this]() { return (inputLeft || inputRight) && inputRun; });

        animFSM.addTransition(AnimState::Idle, AnimState::Jump,
            [this]() { return inputJump && onGround; });

        animFSM.addTransition(AnimState::Idle, AnimState::Attack,
            [this]() { return inputAttack; }, 10);  // 높은 우선순위

        // Walk에서 다른 상태로
        animFSM.addTransition(AnimState::Walk, AnimState::Idle,
            [this]() { return !inputLeft && !inputRight; });

        animFSM.addTransition(AnimState::Walk, AnimState::Run,
            [this]() { return inputRun; });

        animFSM.addTransition(AnimState::Walk, AnimState::Jump,
            [this]() { return inputJump && onGround; });

        animFSM.addTransition(AnimState::Walk, AnimState::Attack,
            [this]() { return inputAttack; }, 10);

        // Run에서 다른 상태로
        animFSM.addTransition(AnimState::Run, AnimState::Walk,
            [this]() { return !inputRun; });

        animFSM.addTransition(AnimState::Run, AnimState::Idle,
            [this]() { return !inputLeft && !inputRight; });

        animFSM.addTransition(AnimState::Run, AnimState::Jump,
            [this]() { return inputJump && onGround; });

        // Jump에서
        animFSM.addTransition(AnimState::Jump, AnimState::Fall,
            [this]() { return velocityY > 0; });

        animFSM.addTransition(AnimState::Jump, AnimState::Idle,
            [this]() { return onGround && velocityY >= 0; });

        // Fall에서
        animFSM.addTransition(AnimState::Fall, AnimState::Idle,
            [this]() { return onGround; });

        // Attack에서
        animFSM.addTransition(AnimState::Attack, AnimState::Idle,
            [this]() { return !isAttacking; });

        // 어디서든 Hurt로 (높은 우선순위)
        auto addHurtTransition = [this](AnimState from) {
            animFSM.addTransition(from, AnimState::Hurt,
                [this]() { return hp < 100; }, 100);  // 매우 높은 우선순위
        };

        // 콜백
        animFSM.onEnter(AnimState::Attack, [this]() {
            isAttacking = true;
            attackTimer = 0.5f;
            std::cout << "  -> Attack started!" << std::endl;
        });

        animFSM.onExit(AnimState::Attack, [this]() {
            isAttacking = false;
            inputAttack = false;
            std::cout << "  -> Attack ended!" << std::endl;
        });

        animFSM.onEnter(AnimState::Jump, [this]() {
            velocityY = -10;  // 점프
            onGround = false;
            std::cout << "  -> Jump!" << std::endl;
        });
    }

    void update(float dt) {
        // 공격 타이머
        if (isAttacking) {
            attackTimer -= dt;
            if (attackTimer <= 0) {
                isAttacking = false;
            }
        }

        // 물리 시뮬레이션 (간단)
        if (!onGround) {
            velocityY += 20 * dt;  // 중력
        }

        // 상태 머신 업데이트
        animFSM.update();
    }

    void printState() {
        std::cout << "Current state: " << animStateToString(animFSM.getState()) << std::endl;
    }
};

int main() {
    std::cout << "=== 애니메이션 상태 관리 ===" << std::endl;

    Player player;
    player.setupAnimations();

    std::cout << "\n--- 상태 전환 시뮬레이션 ---" << std::endl;

    // 초기 상태
    player.printState();

    // 걷기 시작
    std::cout << "\n[Walk]" << std::endl;
    player.inputRight = true;
    player.update(0.016f);

    // 달리기
    std::cout << "\n[Run]" << std::endl;
    player.inputRun = true;
    player.update(0.016f);

    // 점프
    std::cout << "\n[Jump]" << std::endl;
    player.inputJump = true;
    player.update(0.016f);
    player.inputJump = false;

    // 낙하
    std::cout << "\n[Falling]" << std::endl;
    for (int i = 0; i < 3; i++) {
        player.update(0.1f);
    }

    // 착지
    std::cout << "\n[Land]" << std::endl;
    player.onGround = true;
    player.velocityY = 0;
    player.update(0.016f);

    // 정지
    std::cout << "\n[Stop]" << std::endl;
    player.inputRight = false;
    player.inputRun = false;
    player.update(0.016f);

    // 공격
    std::cout << "\n[Attack]" << std::endl;
    player.inputAttack = true;
    player.update(0.016f);

    // 공격 완료 대기
    std::cout << "\n[Attack finishing...]" << std::endl;
    for (int i = 0; i < 10; i++) {
        player.update(0.1f);
        if (!player.isAttacking) break;
    }

    std::cout << "\n=== 상태 머신 장점 ===" << std::endl;
    std::cout << "- 명확한 상태 전환 규칙" << std::endl;
    std::cout << "- 우선순위로 충돌 해결" << std::endl;
    std::cout << "- 콜백으로 상태 진입/퇴장 처리" << std::endl;
    std::cout << "- 디버깅 용이" << std::endl;

    return 0;
}
