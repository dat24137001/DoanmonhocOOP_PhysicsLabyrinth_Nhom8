// Game.h - Game so huu cac doi tuong thanh phan (composition) va quan ly state machine.
#ifndef GAME_H
#define GAME_H
#include "EnemyRobot.h"
#include "PhysicsChallenge.h"
#include "Workshop.h"
#include "EncounterManager.h"
#include "Player.h"
#include "HelpItem.h"
#include "Maze.h"
#include "QuestionBank.h"
#include "Quiz.h"
#include "PhysicsNotebook.h"
#include "raylib.h"
#include <string>
#include <random>

enum class ScreenState {
    Menu,
    LevelSelect,
    HowTo,
    Playing,
    Question,
    RiskChoice,
    Notebook,
    LevelClear,
    Victory,
    GameOver,
    Paused,
    Experiment,
    Creator,
    WriteQuestion,
    Playback
};

enum class QuizMode { Step, Overload, Boss, Exit, Emergency };

class Game {
    // Bo kiem thu chi dung quyen nay de dung checkpoint va tinh huong 0 HP.
    friend struct ProtocolTest;

  private:
    ScreenState state_ = ScreenState::Menu; // man hinh dang hoat dong
    Player player_;                         // doi tuong quan ly nhan vat
    Maze maze_;                             // doi tuong quan ly ma tran va tuong
    EnemyRobot enemy_;                      // doi tuong robot truy duoi
    HelpInventory inventory_;               // kho 4 loai tro giup
    EncounterManager encounters_;           // bo quyet dinh gap cau hoi
    bool radarUnlocked_ = false;            // da cap 3 luot Radar trong luot choi nay
    QuestionBank bank_;                     // ngan hang cau hoi
    PhysicsNotebook notebook_;
    ScreenState notebookReturn_ = ScreenState::Menu;
    int pageIndex_ = 0;
    int stepQuizCount_ = 0;
    bool emergencyReady_ = true;
    bool resultRecorded_ = false;
    QuizMode mode_ = QuizMode::Step;
    static const int STEP_SCORE = 20;
    static const int RISK_SCORE = 60;
    static const int RISK_DAMAGE = 2;
    static const int RESCUE_HP = 2;
    static const int RESCUE_SECONDS = 18;
    Quiz quiz_;               // cau hoi dang xu ly
    bool running_ = true;     // true khi vong lap game con chay
    bool shield_ = false;     // la chan dang bat
    bool bossCleared_ = true; // boss da hoan thanh hoac khong co boss
    int bossStage_ = 0;       // so cau boss dung lien tiep
    // Hieu ung pha tuong o mep ban do (khong can thu thap loi nang luong).
    // Trong luc ve, vi tri logic da o cong dich. Chi ket thuc luot mot lan.
    static constexpr float warpDuration = 1.18f;
    float warpLeft_ = 0;
    int entryRow_ = -1, entryCol_ = -1;
    void UpdatePortal(float dt);
    void DrawPortal() const;
    void PortalDemo();
    bool exitBreaking_ = false;  // dang chay hieu ung pha tuong
    float exitBreakTime_ = 0.0f; // thoi gian hieu ung da chay
    int level_ = 1;              // level hien tai (1..4)
    int unlocked_ = 1;           // level cao nhat da mo khoa
    int highScore_ = 0;          // ky luc diem da luu
    int pendingRow_ = -1;        // hang dich tam thoi khi cho tra loi
    int pendingCol_ = -1;        // cot dich tam thoi khi cho tra loi
    int checkpointRow_ = 0;      // hang diem hoi sinh
    int checkpointCol_ = 0;      // cot diem hoi sinh
    int successMoves_ = 0;       // so buoc thanh cong trong level
    float elapsed_ = 0.0f;       // thoi gian choi tich luy (giay)
    float visualTime_ = 0.0f;    // dong ho rieng cho hieu ung do hoa
    float bannerTime_ = 0.0f;    // thoi gian con lai cua thong bao
    std::string banner_ = "";    // noi dung thong bao
    unsigned int newSeed_ = 100; // seed de tao me cung moi

    // Thi nghiem cua level. Chi thuong mot lan, ke ca khi mo lai de xem.
    std::unique_ptr<PhysicsChallenge> experiment_;
    float trial_ = 0;
    bool testing_ = false, rewarded_ = false, attempted_ = false;
    // Khi nhan R, ban do thay doi nhung kho do van con. Tach hai trang thai
    // de khong the nhan nhieu lan vat pham cua cung mot level trong chien dich.
    bool labItemsGiven_[4] = {};
    float solvedAt_ = 0;
    struct LabReward {
        std::string title, detail;
    };
    std::vector<LabReward> receipt_;
    std::string LabPreview() const;
    void GiveLabRewards();
    void DrawLabSuccess();
    void TestExperiment();
    void UpdateExperiment(float dt);
    void DrawExperiment();

    // Ban nhap doc lap voi ma tran dang choi va ma tran dang phat lai.
    Maze draftMaze_, preview_;
    Course draft_;
    std::vector<Question> deck_;
    std::mt19937 deckRandom_;
    std::string previousOpening_;
    void PrepareQuestions();
    std::vector<std::string> topics_;
    int brush_ = 1, slot_ = 1, questionIndex_ = 0, field_ = 0, nextQuestion_ = 0;
    Question editing_;
    std::string notice_;
    void GenerateDraft(int level);
    void DrawCreator();
    void DrawQuestionEditor();
    void EditQuestion(int index);
    void TypeQuestion();
    void StartPractice(const Course& course, bool race, bool retry = false);
    void Retry();

    // Giu rieng ban dang ghi, ban da luu va doi thu ao.
    Replay run_, saved_, ghost_;
    bool practice_ = false, racing_ = false, savedOk_ = true;
    float raceClock_ = 0, cursor_ = 0, speed_ = 1;
    int moment_ = 0, drawnMoment_ = -1;
    bool pausedReplay_ = false;
    ScreenState fromReplay_ = ScreenState::Menu;
    void Capture(const std::string& note);
    void Archive(const std::string& note, bool completed = false);
    void OpenReplay();
    void UpdateReplay(float dt);
    void DrawReplay();
    void DrawGhost();
    void DrawExtras();

    // Nhom ham khoi tao, luat choi va luu tien do (Game.cpp).
    void StartNewRun(int firstLevel = 1);
    void LoadLevel(int level);
    void SetBanner(const std::string& message);
    void TryMove(int rowChange, int colChange);
    void StartStepQuiz(int row, int col);
    void BeginQuiz(QuizMode mode);
    float QuestionSeconds(QuizMode mode) const;
    int BasePoints() const;
    bool HelpAllowed(HelpType type) const;
    void RecordQuizResult();
    void OpenNotebook();
    void FinishQuiz(bool leaveBoss = false);
    void LeaveBoss();
    void LeavePausedRun();
    void MoveInto(int row, int col);
    void TriggerTile();
    void Damage(int count);
    void RobotTurn();
    bool CheckRobotCollision(); // Tra ve true neu da xu ly va cham trong luot nay.
    void UseHelp(HelpType type);
    void SaveProgress() const;
    void ReadProgress();
    void RecordEnd();
    void CompleteLevel();

    // Nhom ham ve man hinh (GameScreens.cpp).
    void DrawMenu();
    void DrawRiskChoice();
    void DrawNotebook();
    void DrawComboPanel();
    void DrawLevelSelect();
    void DrawHowTo();
    void DrawPlaying();
    void DrawQuestion();
    void DrawLevelClear(bool victory);
    void DrawGameOver();
    void DrawPlayBehindModal();
    void DrawHelpButtons(bool quizModal);

  public:
    Game();
    void Update();
    void Draw();
    bool Running() const;
    void SaveOnClose();
};

#endif // GAME_H
