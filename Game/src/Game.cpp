// Game.cpp - Lop Game dieu phoi cac doi tuong; xu ly luat choi, input va trang thai.
#include "Game.h"
#include "Config.h"
#include "GameText.h"
#include <algorithm>
#include <ctime>
#include <fstream>
#include <filesystem>

namespace {
// Tinh thoi gian moi cau hoi: 32, 28, 24, 20 giay theo level.
float QuizSeconds(int level) {
    return (float)(32 - (level - 1) * 4);
}
} // namespace
// Constructor doc tien do da luu truoc do.
Game::Game() : notebook_(bank_, "physics_notebook.tsv") {
    ReadProgress();
    saved_.Load("last_run.plr", bank_);
    topics_.push_back("ALL");
    for (const auto& q : bank_.All()) {
        if (std::find(topics_.begin(), topics_.end(), q.topic) == topics_.end())
            topics_.push_back(q.topic);
    }
    topics_.push_back("MY QUESTIONS");
    GenerateDraft(1);
}

// Doc level da mo khoa va diem cao nhat tu file; gioi han gia tri hop le.
void Game::ReadProgress() {
    // Mo file bang ifstream; neu khong ton tai thi giu gia tri mac dinh.
    std::ifstream inputFile("physics_labyrinth_save.txt");
    int savedLevel, savedScore;
    if (inputFile >> savedLevel >> savedScore) {
        unlocked_ = savedLevel;
        highScore_ = savedScore;
        if (unlocked_ < 1) {
            unlocked_ = 1;
        }
        if (unlocked_ > 4) {
            unlocked_ = 4;
        }
        if (highScore_ < 0) {
            highScore_ = 0;
        }
    }
}
// Ghi level da mo khoa va diem cao nhat; khong luu toan bo me cung.
void Game::SaveProgress() const {
    // Ghi xong file tam moi thay ban cu, phong khi o dia het cho giua chung.
    const std::string path = "physics_labyrinth_save.txt";
    std::ofstream outputFile(path + ".tmp");
    outputFile << unlocked_ << " " << highScore_ << "\n";
    outputFile.close();
    std::error_code error;
    if (outputFile) std::filesystem::rename(path + ".tmp", path, error);
    if (!outputFile || error) std::filesystem::remove(path + ".tmp", error);
}

// Cap nhat ky luc neu diem moi cao hon, sau do ghi file.
void Game::RecordEnd() {
    Archive(player_.Alive() ? "Sector cleared" : "Mission failed", player_.Alive());
    if (practice_) return;
    if (player_.Score() > highScore_) {
        highScore_ = player_.Score();
    }
    SaveProgress();
}

// Hien thong bao trong 3 giay.
void Game::SetBanner(const std::string& message) {
    banner_ = message;
    bannerTime_ = 3.0f;
}

// Reset vat pham va nguoi choi, tao seed moi roi nap level dau.
void Game::StartNewRun(int firstLevel) {
    practice_ = racing_ = false;
    ghost_ = {};
    // Buoc 1: reset tro giup va thong ke cho luot choi moi.
    inventory_.Reset();
    for (bool& given : labItemsGiven_) given = false;
    radarUnlocked_ = false;
    player_.NewGame();
    stepQuizCount_ = 0;
    emergencyReady_ = true;
    elapsed_ = 0;
    newSeed_ = (unsigned int)std::time(nullptr);
    LoadLevel(firstLevel);
}

// Tao me cung, khoi tao su kien va reset trang thai rieng cua level.
void Game::LoadLevel(int level) {
    level_ = level;
    if (level_ < 1) {
        level_ = 1;
    }
    if (level_ > 4) {
        level_ = 4;
    }
    // Buoc 1: reset vi tri va HP, khong xoa diem da tich luy.
    player_.NewLevel();
    unsigned int levelSeed = newSeed_ + static_cast<unsigned int>(level_ * 179);
    newSeed_ = newSeed_ + 1;
    // Buoc 2: sinh ma tran va cau hinh xac suat quiz theo seed.
    // Khi dua voi Ghost, dung lai seed va ma tran truoc buoc di dau tien.
    if (practice_) levelSeed = run_.course.seed;
    maze_.Generate(level_, levelSeed);
    if (practice_) {
        maze_.Restore(level_, run_.course.layout);
    } else {
        run_.course = Course{};
        run_.course.custom = false;
        run_.course.level = level_;
        run_.course.seed = levelSeed;
        run_.course.layout = maze_.Snapshot();
    }
    bank_.StartLevel(levelSeed + 71);
    PrepareQuestions();
    run_.log.clear();
    raceClock_ = 0;
    experiment_ = PhysicsChallenge::Create(level_);
    testing_ = rewarded_ = attempted_ = false;
    receipt_.clear();
    trial_ = 0;
    encounters_.Configure(level_, levelSeed + 12345u);
    // Buoc 3: Radar chi duoc cap mot lan tu level 2.
    if (level_ >= 2 && !radarUnlocked_) {
        inventory_.UnlockRadar();
        radarUnlocked_ = true;
    }
    int startRow = maze_.StartRow();
    int startCol = maze_.StartCol();
    MazeCell& startCell = maze_.At(startRow, startCol);
    startCell.visited = true;
    bool enableRobot = level_ == 4;
    enemy_.Reset(maze_, enableRobot);
    // Tat la chan khi nap level moi.
    shield_ = false;
    bossStage_ = 0;
    warpLeft_ = 0;
    exitBreaking_ = false;
    exitBreakTime_ = 0.0f;
    bossCleared_ = (level_ != 4);
    checkpointRow_ = maze_.StartRow();
    checkpointCol_ = maze_.StartCol();
    pendingRow_ = -1;
    pendingCol_ = -1;
    successMoves_ = 0;
    // Tro lai man choi sau khi xu ly quiz hoac nap level.
    state_ = ScreenState::Playing;
    std::string levelName = GameText::LEVEL_NAMES[level_ - 1];
    std::string message = "LEVEL " + std::to_string(level_);
    message = message + "  /  " + levelName;
    SetBanner(message);
    Capture("Mission started");
}

// Tron cau cua Creator va Portal ma khong doi ban do hay vi tri cong.
// Trong Ghost, dung dung seed cua doi thu de hai ben co cung thu tu cau hoi.
void Game::PrepareQuestions() {
    deck_.clear();
    nextQuestion_ = 0;
    run_.quizSeed = racing_ ? ghost_.quizSeed : 0;
    if (!practice_) return;
    if (racing_ && !run_.course.custom && run_.quizSeed == 0) return; // Ghost chien dich
    deck_ = run_.course.Deck(bank_);
    if (deck_.empty() || run_.course.topic == "MY QUESTIONS") return;

    if (!racing_) {
        // Hai lan bam R sat nhau van co seed rieng. Dung phan du de chon cau dau.
        std::random_device entropy;
        run_.quizSeed = std::uniform_int_distribution<unsigned>(1, 0x7fffffff)(entropy);
        if (deck_.size() > 1 && deck_[run_.quizSeed % deck_.size()].prompt == previousOpening_)
            ++run_.quizSeed;
    }
    deckRandom_.seed(run_.quizSeed);
    std::swap(deck_.front(), deck_[run_.quizSeed % deck_.size()]);
    std::shuffle(deck_.begin() + 1, deck_.end(), deckRandom_);
    if (!racing_) previousOpening_ = deck_.front().prompt;
}

// Kiem tra buoc di; neu den tuong thoat thi hoi cau hoi cuoi.
void Game::TryMove(int rowChange, int colChange) {
    if (warpLeft_ > 0) return;
    int row = player_.Row();
    int col = player_.Col();
    // Tinh o dich: hang tang thi di xuong, cot tang thi di sang phai.
    int nextRow = row + rowChange;
    int nextCol = col + colChange;
    // Di ra ngoai mep ban do: buoc cuoi cung yeu cau QUIZ de pha tuong.
    if (maze_.IsExitAttempt(row, col, rowChange, colChange)) {
        BeginQuiz(QuizMode::Exit);
        SetBanner("FINAL CHALLENGE: BREAK THE OUTER WALL!");
        return;
    }
    if (!maze_.CanMove(row, col, nextRow, nextCol)) {
        SetBanner("ACCESS DENIED: WALL BLOCKS THIS PASSAGE");
        return;
    }
    // Vung signal nhu bui co Pokemon: chi co ty le gap cau hoi o level 2+.
    // Hanh lang yen tinh di chuyen truc tiep, khong mo Quiz.
    const MazeCell& nextCell = maze_.At(nextRow, nextCol);
    const bool askQuestion = nextCell.IsNewForQuiz() && encounters_.ShouldAsk(nextCell.encounterZone);
    if (askQuestion) {
        StartStepQuiz(nextRow, nextCol);
    } else {
        MoveInto(nextRow, nextCol);
    }
}

// Giu toa do dich trong khi hoi; dap an dung hoac tro giup Skip moi cho di ngay.
void Game::StartStepQuiz(int row, int col) {
    // Giu vi tri dich; chua thay doi toa do Player.
    pendingRow_ = row;
    pendingCol_ = col;
    // Chi dem nhung lan EncounterManager thuc su yeu cau mot cau hoi.
    ++stepQuizCount_;
    if ((stepQuizCount_ - 1) % 3 == 0) {
        state_ = ScreenState::RiskChoice;
    } else {
        BeginQuiz(QuizMode::Step);
    }
}

// Cau qua tai dung nua thoi gian cua level; boss va cuu ho co dong ho rieng.
float Game::QuestionSeconds(QuizMode mode) const {
    if (run_.course.custom) {
        return mode == QuizMode::Overload ? run_.course.seconds / 2.f : float(run_.course.seconds);
    }
    if (mode == QuizMode::Overload) {
        return QuizSeconds(level_) / 2;
    }
    if (mode == QuizMode::Boss) {
        return 24.0f;
    }
    if (mode == QuizMode::Emergency) {
        return RESCUE_SECONDS;
    }
    return QuizSeconds(level_);
}

// Lay cau hoi phu hop, dat lai co da ghi ket qua roi mo man tra loi.
void Game::BeginQuiz(QuizMode mode) {
    mode_ = mode;
    resultRecorded_ = false;
    int difficulty = level_;
    if (mode == QuizMode::Boss) {
        difficulty = 4;
    }
    if (!deck_.empty()) {
        quiz_.Start(deck_[nextQuestion_], QuestionSeconds(mode));
        nextQuestion_ = (nextQuestion_ + 1) % int(deck_.size());
        // Chi tron lai khi da hoi het bo cau. De tu soan giu thu tu cua tac gia.
        if (nextQuestion_ == 0 && deck_.size() > 1 && run_.course.topic != "MY QUESTIONS") {
            std::shuffle(deck_.begin(), deck_.end(), deckRandom_);
            if (deck_.front().prompt == quiz_.Current().prompt)
                std::swap(deck_[0], deck_[1]);
        }
    } else {
        quiz_.Start(bank_.Next(difficulty), QuestionSeconds(mode));
    }
    state_ = ScreenState::Question;
}

// Diem co ban chua tinh thuong chuoi; cau cuu ho chi giup hoi sinh.
int Game::BasePoints() const {
    if (mode_ == QuizMode::Emergency) {
        return 0;
    }
    if (mode_ == QuizMode::Overload) {
        return RISK_SCORE;
    }
    if (mode_ == QuizMode::Boss) {
        return 45;
    }
    return STEP_SCORE;
}

// Ket qua duoc ghi ngay khi cham. Nut Continue chi giai quyet buoc di chuyen.
void Game::RecordQuizResult() {
    if (state_ != ScreenState::Question || !quiz_.Answered() || resultRecorded_) {
        return;
    }
    resultRecorded_ = true;
    if (quiz_.Skipped()) {
        Capture("Skipped / " + quiz_.Current().prompt);
        player_.BreakCombo();
        return;
    }
    // Ghi nhan o dich ngay khi chon dap an, truoc khi mat mau co the mo cau cuu ho.
    const bool movementQuiz = mode_ == QuizMode::Step || mode_ == QuizMode::Overload;
    if (movementQuiz && quiz_.Picked() >= 0 && maze_.Inside(pendingRow_, pendingCol_)) {
        MazeCell& room = maze_.At(pendingRow_, pendingCol_);
        room.answeredAt = visualTime_;
        room.encounterZone = false;
    }
    bool correct = quiz_.Result() == QuizResult::Correct;
    player_.RecordAnswer(correct);
    StudyResult result = StudyResult::Correct;
    if (correct) {
        player_.AddScore(BasePoints());
    } else if (quiz_.Picked() < 0) {
        result = StudyResult::Timeout;
    } else {
        result = StudyResult::Wrong;
    }
    if (!practice_) notebook_.Record(quiz_.Current(), result);
    std::string choice = quiz_.Picked() < 0 ? "Timeout"
                                            : std::string(correct ? "Correct " : "Wrong ") +
                                                  char('A' + quiz_.Picked());
    Capture(choice + " / key " + char('A' + quiz_.Current().correctIndex) + "   " +
            quiz_.Current().prompt);
}

// Ghi nho man hinh hien tai de dong so tay va tro lai dung vi tri.
void Game::OpenNotebook() {
    notebookReturn_ = state_;
    pageIndex_ = std::max(0, notebook_.Count() - 1);
    state_ = ScreenState::Notebook;
}

// Tru la chan truoc HP. Het mau se mo cau cuu ho neu con luot, neu khong thi ket thuc.
void Game::Damage(int count) {
    if (shield_) {
        // La chan chi chan mot lan sat thuong, sau do tat.
        shield_ = false;
        SetBanner("SHIELD ABSORBED THE DAMAGE!");
        Capture("Shield absorbed impact");
        return;
    }
    player_.Damage(count);
    Capture("HP lost: " + std::to_string(count));
    if (!player_.Alive()) {
        player_.BreakCombo();
        if (emergencyReady_) {
            // Tieu luot ngay khi bat cuu ho. Phim R va chuyen level khong cap lai.
            emergencyReady_ = false;
            pendingRow_ = -1;
            pendingCol_ = -1;
            bossStage_ = 0;
            BeginQuiz(QuizMode::Emergency);
        } else {
            RecordEnd();
            state_ = ScreenState::GameOver;
        }
    }
}

// Xu ly ket qua quiz, diem, HP, boss, pha tuong hoac di chuyen.
void Game::FinishQuiz(bool leaveBoss) {
    if (state_ != ScreenState::Question || !quiz_.Answered()) {
        return;
    }
    // Buoc 1: doc ket qua, phan biet cau dung voi Skip.
    bool success = quiz_.Result() == QuizResult::Correct;
    RecordQuizResult();
    if (mode_ == QuizMode::Emergency) {
        if (success) {
            player_.Heal(RESCUE_HP);
            player_.SetPosition(checkpointRow_, checkpointCol_);
            maze_.Reveal(checkpointRow_, checkpointCol_, 1);
            enemy_.ReturnToSpawn();
            state_ = ScreenState::Playing;
            SetBanner("RECOVERY COMPLETE / CHECKPOINT RESTORED");
            Capture("Recovered at checkpoint");
        } else {
            RecordEnd();
            state_ = ScreenState::GameOver;
        }
        return;
    }
    if (!success) {
        int damage = 1;
        if (mode_ == QuizMode::Overload) {
            damage = RISK_DAMAGE;
        }
        Damage(damage);
        // Damage co the vua thay de hien tai thanh cau cuu ho.
        if (!player_.Alive()) {
            return;
        }
    }
    // Skip cho phep qua o thuong, con voi Boss thi chi doi cau hoi.
    // Giu so cau da giai, khong cong them vong va khong tru mau.
    if (mode_ == QuizMode::Boss && quiz_.Skipped()) {
        if (!leaveBoss) {
            BeginQuiz(QuizMode::Boss);
            SetBanner("QUESTION SKIPPED / BOSS ROUND UNCHANGED");
        }
        return;
    }
    if (mode_ == QuizMode::Boss) {
        if (success) {
            bossStage_ = bossStage_ + 1;
        } else {
            bossStage_ = 0;
        }
        if (bossStage_ >= 3) {
            bossCleared_ = true;
            // Tro lai man choi sau khi xu ly quiz hoac nap level.
            state_ = ScreenState::Playing;
            player_.AddScore(150);
            SetBanner("SECURITY AI DEFEATED! BONUS SCORE!");
            Capture("Security AI defeated");
        } else if (!leaveBoss) {
            BeginQuiz(QuizMode::Boss);
            if (success) {
                SetBanner("BOSS QUESTION CLEARED - NEXT ROUND");
            } else {
                SetBanner("BOSS COMBO RESET - RETRY");
            }
        }
        return;
    }
    // Tro lai man choi sau khi xu ly quiz hoac nap level.
    state_ = ScreenState::Playing;
    // Nhanh dac biet: pha tuong ngoai thay vi di vao o ngoai ma tran.
    if (mode_ == QuizMode::Exit) {
        bool wallBroken = false;
        if (success) {
            wallBroken = maze_.BreakExitWall();
        }
        if (wallBroken) {
            player_.Moved();
            exitBreaking_ = true;
            exitBreakTime_ = 0.0f;
            player_.AddScore(100);
            SetBanner("OUTER WALL DESTROYED! ESCAPING...");
            Capture("Exit breached");
        } else if (!success) {
            SetBanner("WALL INTACT - ANSWER CORRECTLY TO BREAK IT");
        }
        return;
    }
    if (success) {
        MoveInto(pendingRow_, pendingCol_);
    } else {
        SetBanner("WRONG ANSWER: YOU STAY IN THIS ROOM");
    }
}

// Chi cho rut khoi Boss. Neu da chon dap an, phai tinh du diem va sat thuong.
// Khong mo vong moi neu nguoi choi dang muon dung.
void Game::LeaveBoss() {
    if (state_ != ScreenState::Question || mode_ != QuizMode::Boss) return;
    if (quiz_.Answered()) {
        FinishQuiz(true);
        // Dap an cuoi co the danh bai Boss, mo cuu ho hoac ket thuc van.
        if (state_ != ScreenState::Question || mode_ != QuizMode::Boss) return;
    }
    bossStage_ = 0;
    state_ = ScreenState::Playing;
    SetBanner("BOSS CHALLENGE ENDED   /   PRESS E AT THE STAR TO RETRY");
    Capture("Left optional boss");
}

// Ca phim M va nut Main Menu deu di qua day de dung chung quy tac luu.
void Game::LeavePausedRun() {
    if (state_ != ScreenState::Paused) return;
    Archive("Returned to menu");
    state_ = ScreenState::Menu;
}

// Cap nhat toa do, mo suong mu, kich hoat su kien va cho robot di.
void Game::MoveInto(int row, int col) {
    // Ghi lai canh vua di TRUOC khi thay doi toa do cua Player.
    // MoveInto chi duoc goi khi di tu do hoac quiz da chap nhan buoc di.
    int oldRow = player_.Row();
    int oldCol = player_.Col();
    bool stepRecorded = maze_.RecordStep(oldRow, oldCol, row, col);
    if (!stepRecorded) {
        // Bao ve ma tran neu ham nay bi goi voi buoc di khong hop le.
        return;
    }

    // Buoc 1: cap nhat vi tri va so buoc.
    player_.SetPosition(row, col);
    player_.Moved();
    successMoves_ = successMoves_ + 1;
    maze_.At(row, col).visited = true;
    int radius = 1;
    if (level_ == 1) {
        radius = 2;
    }
    // Buoc 2: danh dau cac o xung quanh da duoc thay.
    maze_.Reveal(row, col, radius);
    if (maze_.IsExitCell(row, col)) {
        SetBanner("FINAL ROOM REACHED! PRESS D / RIGHT TO BREAK THE EAST WALL");
    }
    // Buoc 3: xu ly event truoc khi doi tuong robot duoc di.
    Capture("Move to (" + std::to_string(row + 1) + ", " + std::to_string(col + 1) + ")");
    TriggerTile();
    if (state_ == ScreenState::Playing && warpLeft_ <= 0) RobotTurn();
}

// Cho hieu ung cong ket thuc roi moi cho Hunter di, tranh tinh hai lan mot buoc.
void Game::UpdatePortal(float dt) {
    if (warpLeft_ <= 0) return;
    warpLeft_ = std::max(0.f, warpLeft_ - dt);
    if (warpLeft_ == 0) {
        SetBanner("ARRIVED AT PORTAL " + std::string(1, maze_.PortalLabel(player_.Row(), player_.Col()))
                  + "   /   STEP OFF AND RE-ENTER TO RETURN");
        RobotTurn();
    }
}

// Goi ham ao OnEnter qua con tro TileEvent*, sau do xu ly ket qua.
void Game::TriggerTile() {
    // Lay tham chieu de co the xoa event da dung ngay tren ma tran.
    int playerRow = player_.Row();
    int playerCol = player_.Col();
    MazeCell& cell = maze_.At(playerRow, playerCol);
    if (!cell.event) {
        return;
    }
    TileKind kind = cell.event->Kind();
    if (kind == TileKind::Boss && bossCleared_) {
        return;
    }
    // Da hinh: cung loi goi OnEnter, nhung lop con co hanh vi khac nhau.
    EventResult eventResult = cell.event->OnEnter(player_);
    if (!eventResult.message.empty()) {
        SetBanner(eventResult.message);
    }
    if (eventResult.checkpoint) {
        checkpointRow_ = player_.Row();
        checkpointCol_ = player_.Col();
    }
    if (eventResult.helpReward) {
        inventory_.AwardRandom(run_.course.seed + unsigned(successMoves_));
    }
    // Damage co the luu ngay Replay khi het HP, nen phai xoa bay truoc.
    // Vat pham mot lan. Portal, checkpoint va boss duoc giu lai tren map.
    if (kind == TileKind::Trap || kind == TileKind::Medkit || kind == TileKind::Supply) {
        // Giai phong doi tuong dung mot lan; gan nullptr de khong xoa lai.
        delete cell.event;
        cell.event = nullptr;
    }
    if (eventResult.damage) {
        Damage(eventResult.damage);
    }
    if (eventResult.portal) {
        std::pair<int, int> destination = maze_.OtherPortal(playerRow, playerCol);
        if (maze_.Inside(destination.first, destination.second)) {
            entryRow_ = playerRow;
            entryCol_ = playerCol;
            warpLeft_ = warpDuration;
            // Khong goi MoveInto lan hai, neu khong robot se bi day nguoc lai.
            const char from = maze_.PortalLabel(playerRow, playerCol);
            const char to = maze_.PortalLabel(destination.first, destination.second);
            eventResult.message = std::string("PORTAL ") + from + " -> " + to
                + "   /   (" + std::to_string(playerRow + 1) + "," + std::to_string(playerCol + 1)
                + ") TO (" + std::to_string(destination.first + 1) + ","
                + std::to_string(destination.second + 1) + ")";
            SetBanner(eventResult.message);
            // O den qua cong cung la o da di, nhung khong co canh noi tren vet chan.
            player_.SetPosition(destination.first, destination.second);
            maze_.At(destination.first, destination.second).visited = true;
            maze_.Reveal(destination.first, destination.second, 1);
        }
    }
    if (!eventResult.message.empty() && state_ != ScreenState::GameOver) Capture(eventResult.message);
}

// Neu robot va player cung o, tru mau va ve checkpoint neu con song.
bool Game::CheckRobotCollision() {
    if (!enemy_.Active() || player_.Row() != enemy_.Row() || player_.Col() != enemy_.Col()) {
        return false;
    }
    Capture("Security robot attack");
    Damage(1);
    if (state_ != ScreenState::Playing) {
        return true;
    }
    player_.SetPosition(checkpointRow_, checkpointCol_);
    maze_.Reveal(player_.Row(), player_.Col(), 1);
    enemy_.ReturnToSpawn();
    SetBanner("ROBOT ATTACK! RETURNED TO CHECKPOINT");
    Capture("Returned to checkpoint");
    return true;
}

// Robot di moi 4 buoc thanh cong; kiem tra va cham truoc/sau khi di.
void Game::RobotTurn() {
    // Da xu ly va cham thi ket thuc luot, ke ca khi la chan da do don.
    if (!enemy_.Active() || CheckRobotCollision()) {
        return;
    }
    // Robot di cham hon vi game khong con Freeze.
    if (successMoves_ % 4 == 0) {
        enemy_.Chase(maze_, player_.Row(), player_.Col());
        Capture("Security robot moved");
        CheckRobotCollision();
    }
}

// Cong diem hoan thanh, mo khoa level tiep theo hoac chuyen Victory.
void Game::CompleteLevel() {
    int bonusScore = 150 + level_ * 50;
    player_.AddScore(bonusScore);
    if (level_ < 4 && !practice_) {
        if (level_ + 1 > unlocked_) {
            unlocked_ = level_ + 1;
        }
        state_ = ScreenState::LevelClear;
    } else {
        state_ = ScreenState::Victory;
    }
    RecordEnd();
}

// Kiem tra dieu kien dung tro giup theo man hinh; tao HelpContext.
bool Game::HelpAllowed(HelpType type) const {
    if (inventory_.Get(type).Charges() == 0) {
        return false;
    }
    if (type == HelpType::Shield && shield_) {
        return false;
    }
    if (state_ == ScreenState::Playing && !exitBreaking_ && warpLeft_ <= 0) {
        return type == HelpType::Shield || (type == HelpType::Radar && level_ >= 2);
    }
    if (state_ != ScreenState::Question || quiz_.Answered()) {
        return false;
    }
    if (mode_ == QuizMode::Emergency || type == HelpType::Radar) {
        return false;
    }
    if (type == HelpType::Skip) {
        return mode_ == QuizMode::Step || mode_ == QuizMode::Boss;
    }
    return true;
}

void Game::UseHelp(HelpType type) {
    if (!HelpAllowed(type)) {
        return;
    }
    bool inQuestion = state_ == ScreenState::Question;
    // Truyen dia chi cac doi tuong ma tro giup duoc phep truy cap.
    HelpContext context;
    if (inQuestion) {
        context.quiz = &quiz_;
    }
    context.shieldActive = &shield_;
    if (state_ == ScreenState::Playing) {
        context.maze = &maze_;
    }
    context.row = player_.Row();
    context.col = player_.Col();
    bool activated = inventory_.Activate(type, context);
    if (activated) {
        const HelpItem& item = inventory_.Get(type);
        std::string message = item.Name();
        message = message + " ACTIVATED";
        SetBanner(message);
        Capture(message);
    } else if (type == HelpType::Radar) {
        SetBanner("AREA ALREADY VISIBLE   /   RADAR CHARGE SAVED");
    } else {
        SetBanner("POWER UP UNAVAILABLE");
    }
}

// Moi frame doc phim va xu ly theo trang thai hien tai (state machine).
void Game::Update() {
    // dt la thoi gian giua 2 frame, don vi giay.
    float deltaTime = GetFrameTime();
    visualTime_ += std::min(deltaTime, 0.05f);
    if (bannerTime_ > 0) {
        bannerTime_ = bannerTime_ - deltaTime;
        if (bannerTime_ < 0.0f) {
            bannerTime_ = 0.0f;
        }
    }
    // Hai dong ho cung dung khi tam dung hay xem so tay. elapsed_ la tong thoi
    // gian chien dich, raceClock_ chi dem tu dau man de so sanh voi Ghost.
    if (state_ == ScreenState::Playing || state_ == ScreenState::Question ||
        state_ == ScreenState::RiskChoice || state_ == ScreenState::Experiment) {
        elapsed_ += deltaTime;
        raceClock_ += deltaTime;
    }
    if (warpLeft_ > 0) {
        UpdatePortal(deltaTime);
        return;
    }
    if ((state_ == ScreenState::Menu || state_ == ScreenState::GameOver ||
         state_ == ScreenState::Victory || state_ == ScreenState::LevelClear ||
         state_ == ScreenState::Paused) &&
        IsKeyPressed(KEY_P)) {
        OpenReplay();
        return;
    }
    bool canRead = state_ == ScreenState::Menu || state_ == ScreenState::Paused ||
                   state_ == ScreenState::LevelClear || state_ == ScreenState::Victory ||
                   state_ == ScreenState::GameOver ||
                   (state_ == ScreenState::Playing && !exitBreaking_ && warpLeft_ <= 0);
    if (canRead && IsKeyPressed(KEY_N)) {
        OpenNotebook();
        return;
    }
    // State machine: moi case chi xu ly input cua man hinh tuong ung.
    switch (state_) {
    // Menu: Enter bat dau, Esc thoat game.
    case ScreenState::Experiment:
        if (IsKeyPressed(KEY_ESCAPE))
            state_ = ScreenState::Playing;
        else if (IsKeyPressed(KEY_ENTER) && rewarded_)
            state_ = ScreenState::Playing;
        else {
            if (IsKeyPressed(KEY_ENTER)) TestExperiment();
            UpdateExperiment(deltaTime);
        }
        break;
    case ScreenState::Creator:
        if (IsKeyPressed(KEY_ESCAPE)) state_ = ScreenState::Menu;
        break;
    case ScreenState::WriteQuestion:
        TypeQuestion();
        break;
    case ScreenState::Playback:
        UpdateReplay(deltaTime);
        break;
    case ScreenState::Menu:
        if (IsKeyPressed(KEY_T)) {
            PortalDemo();
            break;
        }
        if (IsKeyPressed(KEY_C)) {
            state_ = ScreenState::Creator;
            break;
        }
        if (IsKeyPressed(KEY_ENTER)) {
            StartNewRun();
        }
        if (IsKeyPressed(KEY_ESCAPE)) {
            running_ = false;
        }
        break;
    case ScreenState::LevelSelect:
        if (IsKeyPressed(KEY_ESCAPE)) {
            state_ = ScreenState::Menu;
        }
        for (int i = 0; i < 4; i++) {
            if (IsKeyPressed(KEY_ONE + i) && i + 1 <= unlocked_) {
                StartNewRun(i + 1);
            }
        }
        break;
    case ScreenState::HowTo:
        if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER)) {
            state_ = ScreenState::Menu;
        }
        break;
    // Dang choi: kiem tra hoat anh, Pause, tro giup, boss roi phim di chuyen.
    case ScreenState::Playing: {
        if (exitBreaking_) {
            exitBreakTime_ = exitBreakTime_ + deltaTime;
            if (exitBreakTime_ >= 1.15f) {
                exitBreaking_ = false;
                CompleteLevel();
            }
            break;
        }
        if (IsKeyPressed(KEY_ESCAPE)) {
            state_ = ScreenState::Paused;
            break;
        }
        if (IsKeyPressed(KEY_L)) {
            state_ = ScreenState::Experiment;
            break;
        }
        if (IsKeyPressed(KEY_R)) {
            if (practice_)
                Retry();
            else
                LoadLevel(level_);
            break;
        }
        if (IsKeyPressed(KEY_B)) {
            UseHelp(HelpType::Shield);
        }
        if (IsKeyPressed(KEY_V) && level_ >= 2) {
            UseHelp(HelpType::Radar);
        }
        if (IsKeyPressed(KEY_E) && !bossCleared_) {
            const MazeCell& current = maze_.At(player_.Row(), player_.Col());
            if (current.event && current.event->Kind() == TileKind::Boss) {
                bossStage_ = 0;
                BeginQuiz(QuizMode::Boss);
                break;
            }
        }
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
            TryMove(-1, 0);
        } else if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
            TryMove(1, 0);
        } else if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) {
            TryMove(0, -1);
        } else if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
            TryMove(0, 1);
        }
        break;
    }
    case ScreenState::RiskChoice:
        if (IsKeyPressed(KEY_ONE)) {
            BeginQuiz(QuizMode::Step);
        } else if (IsKeyPressed(KEY_TWO)) {
            BeginQuiz(QuizMode::Overload);
        }
        break;
    case ScreenState::Notebook:
        if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_N)) {
            state_ = notebookReturn_;
        } else if (IsKeyPressed(KEY_LEFT) && pageIndex_ > 0) {
            --pageIndex_;
        } else if (IsKeyPressed(KEY_RIGHT) && pageIndex_ + 1 < notebook_.Count()) {
            ++pageIndex_;
        }
        break;
    // Dang hoi: dem nguoc, doc dap an va doi Enter sau khi cham.
    case ScreenState::Question:
        if (mode_ == QuizMode::Boss && IsKeyPressed(KEY_ESCAPE)) {
            LeaveBoss();
            break;
        }
        if (!quiz_.Answered()) {
            quiz_.Update(deltaTime);
            if (IsKeyPressed(KEY_F)) {
                UseHelp(HelpType::Fifty);
            }
            if (IsKeyPressed(KEY_B)) {
                UseHelp(HelpType::Shield);
            }
            if (IsKeyPressed(KEY_X)) {
                UseHelp(HelpType::Skip);
            }
            if (IsKeyPressed(KEY_ONE)) {
                quiz_.Answer(0);
            }
            if (IsKeyPressed(KEY_TWO)) {
                quiz_.Answer(1);
            }
            if (IsKeyPressed(KEY_THREE)) {
                quiz_.Answer(2);
            }
            if (IsKeyPressed(KEY_FOUR)) {
                quiz_.Answer(3);
            }
            RecordQuizResult();
        } else if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
            FinishQuiz();
        }
        break;
    // Pause: khong cho nhan vat di chuyen.
    case ScreenState::Paused:
        if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER)) {
            // Tro lai man choi sau khi xu ly quiz hoac nap level.
            state_ = ScreenState::Playing;
        } else if (IsKeyPressed(KEY_M)) {
            LeavePausedRun();
        }
        break;
    // Qua man: Enter nap level tiep, M quay ve menu.
    case ScreenState::LevelClear:
        if (IsKeyPressed(KEY_ENTER)) {
            LoadLevel(level_ + 1);
        }
        if (IsKeyPressed(KEY_M)) {
            state_ = ScreenState::Menu;
        }
        break;
    // Thang/thua: R choi lai, Enter hoac M ve menu.
    case ScreenState::Victory:
    case ScreenState::GameOver:
        if (IsKeyPressed(KEY_R)) {
            Retry();
        }
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_M)) {
            state_ = ScreenState::Menu;
        }
        break;
    }
}

// Tra ve co cho phep tiep tuc vong lap game.
bool Game::Running() const {
    return running_;
}
