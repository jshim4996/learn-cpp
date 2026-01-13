/**
 * Chapter 32 - 2D RPG 게임
 *
 * NPC 및 대화 시스템
 *
 * 컴파일: g++ -std=c++17 NPC.cpp -o NPCTest
 */
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <functional>

// 대화 선택지
struct DialogueChoice {
    std::string text;
    std::string nextDialogueID;
    std::function<void()> action;  // 선택 시 실행
};

// 대화 노드
struct DialogueNode {
    std::string id;
    std::string speaker;
    std::string text;
    std::vector<DialogueChoice> choices;
    std::string nextID;  // 선택지 없을 때 다음 대화

    bool isEnd() const {
        return choices.empty() && nextID.empty();
    }
};

// 대화 시스템
class DialogueSystem {
private:
    std::unordered_map<std::string, DialogueNode> nodes;
    std::string currentNodeID;
    bool inDialogue = false;

public:
    void addNode(const DialogueNode& node) {
        nodes[node.id] = node;
    }

    void start(const std::string& startID) {
        if (nodes.find(startID) == nodes.end()) {
            std::cout << "Dialogue not found: " << startID << std::endl;
            return;
        }

        currentNodeID = startID;
        inDialogue = true;
        display();
    }

    void display() {
        if (!inDialogue) return;

        const DialogueNode& node = nodes[currentNodeID];

        std::cout << "\n" << node.speaker << ": \"" << node.text << "\"" << std::endl;

        if (!node.choices.empty()) {
            for (size_t i = 0; i < node.choices.size(); i++) {
                std::cout << "  " << (i + 1) << ". " << node.choices[i].text << std::endl;
            }
        }
    }

    void selectChoice(int index) {
        if (!inDialogue) return;

        const DialogueNode& node = nodes[currentNodeID];

        if (node.choices.empty()) {
            // 선택지 없음 - 다음으로 진행
            if (node.nextID.empty()) {
                end();
            } else {
                currentNodeID = node.nextID;
                display();
            }
            return;
        }

        if (index < 0 || index >= static_cast<int>(node.choices.size())) {
            std::cout << "Invalid choice" << std::endl;
            return;
        }

        const DialogueChoice& choice = node.choices[index];

        // 액션 실행
        if (choice.action) {
            choice.action();
        }

        // 다음 대화로
        if (choice.nextDialogueID.empty()) {
            end();
        } else {
            currentNodeID = choice.nextDialogueID;
            display();
        }
    }

    void advance() {
        if (!inDialogue) return;

        const DialogueNode& node = nodes[currentNodeID];

        if (node.choices.empty()) {
            if (node.nextID.empty()) {
                end();
            } else {
                currentNodeID = node.nextID;
                display();
            }
        }
    }

    void end() {
        inDialogue = false;
        std::cout << "\n[대화 종료]" << std::endl;
    }

    bool isInDialogue() const { return inDialogue; }
};

// NPC 타입
enum class NPCType {
    Villager,   // 일반 마을 사람
    Merchant,   // 상인
    QuestGiver, // 퀘스트 NPC
    Inn,        // 여관 주인
    Guard,      // 경비병
    Story       // 스토리 NPC
};

// NPC 클래스
class NPC {
private:
    std::string id;
    std::string name;
    NPCType type;
    float x, y;

    // 대화 ID
    std::string defaultDialogueID;
    std::unordered_map<std::string, std::string> conditionalDialogues;

    // 상점 데이터 (상인 타입)
    std::vector<std::pair<std::string, int>> shopItems;

public:
    NPC(const std::string& id, const std::string& name, NPCType type, float x, float y)
        : id(id), name(name), type(type), x(x), y(y) {}

    void setDefaultDialogue(const std::string& dialogueID) {
        defaultDialogueID = dialogueID;
    }

    void addConditionalDialogue(const std::string& condition, const std::string& dialogueID) {
        conditionalDialogues[condition] = dialogueID;
    }

    void addShopItem(const std::string& item, int price) {
        shopItems.emplace_back(item, price);
    }

    std::string getDialogueID(const std::unordered_map<std::string, bool>& flags) const {
        // 조건부 대화 체크
        for (const auto& [condition, dialogueID] : conditionalDialogues) {
            if (flags.count(condition) && flags.at(condition)) {
                return dialogueID;
            }
        }
        return defaultDialogueID;
    }

    void printShop() const {
        if (type != NPCType::Merchant) return;

        std::cout << "\n=== " << name << "의 상점 ===" << std::endl;
        for (size_t i = 0; i < shopItems.size(); i++) {
            std::cout << "  " << (i + 1) << ". " << shopItems[i].first
                      << " - " << shopItems[i].second << "G" << std::endl;
        }
    }

    // Getters
    const std::string& getID() const { return id; }
    const std::string& getName() const { return name; }
    NPCType getType() const { return type; }
    float getX() const { return x; }
    float getY() const { return y; }
};

// 퀘스트 상태
enum class QuestState {
    NotStarted,
    InProgress,
    Completed,
    TurnedIn
};

// 퀘스트
struct Quest {
    std::string id;
    std::string name;
    std::string description;
    std::string giverNPC;
    QuestState state = QuestState::NotStarted;

    // 보상
    int goldReward = 0;
    int expReward = 0;
    std::string itemReward;

    void printStatus() const {
        std::cout << "[" << name << "] ";
        switch (state) {
            case QuestState::NotStarted: std::cout << "(미시작)"; break;
            case QuestState::InProgress: std::cout << "(진행중)"; break;
            case QuestState::Completed: std::cout << "(완료)"; break;
            case QuestState::TurnedIn: std::cout << "(보고완료)"; break;
        }
        std::cout << std::endl;
        std::cout << "  " << description << std::endl;
    }
};

// 퀘스트 매니저
class QuestManager {
private:
    std::vector<Quest> quests;

public:
    void addQuest(const Quest& quest) {
        quests.push_back(quest);
    }

    void startQuest(const std::string& id) {
        for (auto& quest : quests) {
            if (quest.id == id && quest.state == QuestState::NotStarted) {
                quest.state = QuestState::InProgress;
                std::cout << "\n[퀘스트 시작: " << quest.name << "]" << std::endl;
                std::cout << quest.description << std::endl;
                return;
            }
        }
    }

    void completeQuest(const std::string& id) {
        for (auto& quest : quests) {
            if (quest.id == id && quest.state == QuestState::InProgress) {
                quest.state = QuestState::Completed;
                std::cout << "\n[퀘스트 완료: " << quest.name << "]" << std::endl;
                std::cout << "NPC에게 보고하세요!" << std::endl;
                return;
            }
        }
    }

    void turnInQuest(const std::string& id, int& gold, int& exp) {
        for (auto& quest : quests) {
            if (quest.id == id && quest.state == QuestState::Completed) {
                quest.state = QuestState::TurnedIn;
                gold += quest.goldReward;
                exp += quest.expReward;
                std::cout << "\n[퀘스트 보상 획득!]" << std::endl;
                std::cout << "  +" << quest.goldReward << " Gold" << std::endl;
                std::cout << "  +" << quest.expReward << " EXP" << std::endl;
                if (!quest.itemReward.empty()) {
                    std::cout << "  " << quest.itemReward << " 획득!" << std::endl;
                }
                return;
            }
        }
    }

    void printActiveQuests() const {
        std::cout << "\n=== 진행중인 퀘스트 ===" << std::endl;
        bool hasActive = false;
        for (const auto& quest : quests) {
            if (quest.state == QuestState::InProgress ||
                quest.state == QuestState::Completed) {
                quest.printStatus();
                hasActive = true;
            }
        }
        if (!hasActive) {
            std::cout << "진행중인 퀘스트가 없습니다." << std::endl;
        }
    }

    QuestState getQuestState(const std::string& id) const {
        for (const auto& quest : quests) {
            if (quest.id == id) return quest.state;
        }
        return QuestState::NotStarted;
    }
};

int main() {
    std::cout << "=== NPC & Dialogue System Test ===" << std::endl;

    DialogueSystem dialogue;
    QuestManager questManager;

    // 퀘스트 추가
    Quest mainQuest;
    mainQuest.id = "main_1";
    mainQuest.name = "마을의 위기";
    mainQuest.description = "숲에 나타난 고블린을 처치하라.";
    mainQuest.giverNPC = "village_chief";
    mainQuest.goldReward = 200;
    mainQuest.expReward = 150;
    questManager.addQuest(mainQuest);

    // 촌장 대화 설정
    DialogueNode chief1;
    chief1.id = "chief_start";
    chief1.speaker = "촌장";
    chief1.text = "오, 여행자여! 마침 잘 왔네.";
    chief1.nextID = "chief_2";
    dialogue.addNode(chief1);

    DialogueNode chief2;
    chief2.id = "chief_2";
    chief2.speaker = "촌장";
    chief2.text = "최근 마을 북쪽 숲에 고블린이 나타났다네. 도와줄 수 있겠나?";
    chief2.choices.push_back({"물론이죠!", "chief_accept", [&]() {
        questManager.startQuest("main_1");
    }});
    chief2.choices.push_back({"아직 준비가...", "chief_decline", nullptr});
    dialogue.addNode(chief2);

    DialogueNode chiefAccept;
    chiefAccept.id = "chief_accept";
    chiefAccept.speaker = "촌장";
    chiefAccept.text = "고맙네! 조심하게나.";
    dialogue.addNode(chiefAccept);

    DialogueNode chiefDecline;
    chiefDecline.id = "chief_decline";
    chiefDecline.speaker = "촌장";
    chiefDecline.text = "그래, 준비가 되면 다시 오게.";
    dialogue.addNode(chiefDecline);

    // 퀘스트 완료 후 대화
    DialogueNode chiefComplete;
    chiefComplete.id = "chief_quest_done";
    chiefComplete.speaker = "촌장";
    chiefComplete.text = "오오! 해냈군! 여기 보상이네.";
    dialogue.addNode(chiefComplete);

    // 대화 시뮬레이션
    std::cout << "\n--- 촌장과 대화 ---" << std::endl;
    dialogue.start("chief_start");

    std::cout << "\n[Enter 입력]" << std::endl;
    dialogue.advance();

    std::cout << "\n[1번 선택: 수락]" << std::endl;
    dialogue.selectChoice(0);

    // 퀘스트 상태 확인
    questManager.printActiveQuests();

    // 상인 NPC
    std::cout << "\n--- 상인 NPC ---" << std::endl;
    NPC merchant("merchant_1", "무기 상인", NPCType::Merchant, 4, 3);
    merchant.addShopItem("철검", 150);
    merchant.addShopItem("강철검", 350);
    merchant.addShopItem("마법검", 800);
    merchant.addShopItem("포션", 50);
    merchant.printShop();

    // 퀘스트 완료
    std::cout << "\n--- 퀘스트 완료 ---" << std::endl;
    questManager.completeQuest("main_1");

    int gold = 100, exp = 0;
    questManager.turnInQuest("main_1", gold, exp);
    std::cout << "\n현재 골드: " << gold << ", 경험치: " << exp << std::endl;

    std::cout << "\n=== NPC 시스템 기능 ===" << std::endl;
    std::cout << "- 분기형 대화" << std::endl;
    std::cout << "- 조건부 대화" << std::endl;
    std::cout << "- 퀘스트 시스템" << std::endl;
    std::cout << "- 상점 기능" << std::endl;

    return 0;
}
