// Xu ly cac trang thai moi cua Game. Phan ve nam o WorkshopScreens.cpp.
#include "Game.h"
#include <algorithm>
#include <ctime>
using namespace std;

// Tao ban choi thu rieng, khong ghi de ban nhap cua Creator.
// Tim hat giong cho cong A ngay ben phai START, cong B cach it nhat 8 buoc luoi.
void Game::PortalDemo() {
    Course demo;
    demo.level = 3;
    demo.custom = false; // Dung dong ho cua level 3, khong dung 30 giay cua Creator.
    demo.seconds = 24;
    Maze sample;
    for (demo.seed = 1; demo.seed <= 2000; ++demo.seed) {
        sample.Generate(3, demo.seed);
        auto other = sample.OtherPortal(0, 1);
        if (!sample.CanMove(0, 0, 0, 1) || other.first + other.second < 8) continue;
        demo.layout = sample.Snapshot();
        StartPractice(demo, false);
        SetBanner("PORTAL DEMO   /   PRESS D OR RIGHT TO ENTER A");
        return;
    }
    // Neu thu vien ngau nhien khac, van cho choi thu tren ban do hop le.
    demo.seed--;
    demo.layout = sample.Snapshot();
    StartPractice(demo, false);
}

// Choi thu bat dau voi HP va kho do moi, khong mo khoa level chien dich.
void Game::StartPractice(const Course& course, bool race, bool retry) {
    // Chan ca loi goi tu phim tat neu sau nay them nut dua moi.
    if (race && (saved_.log.empty() || !saved_.fixedWalls || state_ == ScreenState::LevelClear ||
        state_ == ScreenState::Paused || (state_ == ScreenState::Playback &&
        (fromReplay_ == ScreenState::LevelClear || fromReplay_ == ScreenState::Paused)))) return;
    practice_ = true;
    racing_ = race;
    if (!race)
        ghost_ = {};
    else if (!retry)
        ghost_ = saved_;
    run_.course = course;
    player_.NewGame();
    inventory_.Reset();
    for (bool& given : labItemsGiven_)
        given = false;
    radarUnlocked_ = false;
    stepQuizCount_ = 0;
    emergencyReady_ = true;
    elapsed_ = 0;
    LoadLevel(run_.course.level);
    if (race)
        SetBanner("GHOST RACE / FOLLOW THE VIOLET ROBOT");
    else if (course.custom)
        SetBanner("CREATOR PLAYTEST / NO CAMPAIGN PROGRESS");
    else
        SetBanner("PORTAL DEMO / LEVEL 3");
}

void Game::Retry() {
    if (!practice_) {
        StartNewRun();
        return;
    }
    // Giu nguyen doi thu cu ke ca khi luot vua choi da duoc luu.
    StartPractice(run_.course, racing_, true);
}

void Game::TestExperiment() {
    if (testing_ || rewarded_) return;
    trial_ = 0;
    testing_ = true;
    attempted_ = true;
}
void Game::UpdateExperiment(float dt) {
    if (!testing_) return;
    trial_ = min(1.f, trial_ + dt / (level_ == 1 ? 2.f : 1.f));
    if (trial_ < 1) return;
    testing_ = false;
    if (!experiment_->Solved()) {
        Capture("Lab retry / " + experiment_->Reading());
        return;
    }
    GiveLabRewards();
}

// Nguoi choi thay truoc phan thuong ngay ca khi chua chay thu.
string Game::LabPreview() const {
    bool taken = labItemsGiven_[level_ - 1];
    switch (level_) {
    case 1:
        return taken ? "Activate shield / Skip already claimed" : "Activate shield and gain 1 Skip";
    case 2:
        return taken ? "Items already claimed this run" : "+1 Radar and +1 50:50";
    case 3:
        return "Reveal the entire map";
    default:
        return taken ? "Stop hunter / Items already claimed" : "Stop hunter, +1 Shield and +1 50:50";
    }
}

// Chi goi khi mo hinh da chay xong va dap an dung. Luu ket qua tai thoi diem
// nhan thuong de viec mo lai phong thi nghiem khong thay doi kho do.
void Game::GiveLabRewards() {
    if (rewarded_) return;
    rewarded_ = true;
    solvedAt_ = visualTime_;
    bool& taken = labItemsGiven_[level_ - 1];

    auto give = [&](HelpType type, const string& name, const string& key) {
        if (taken) {
            receipt_.push_back({name, "Already collected this run"});
            return;
        }
        int before = inventory_.Get(type).Charges();
        inventory_.Grant(type);
        int after = inventory_.Get(type).Charges();
        receipt_.push_back({"+1 " + name, key + "    /    " + to_string(before) + "  ->  " +
                                              to_string(after) + " uses"});
    };

    switch (level_) {
    case 1:
        // Khien bat truc tiep, khong tru luot B. Hai khien khong cong don.
        receipt_.push_back(
            {shield_ ? "Shield already active" : "Shield activated", "Blocks the next hit"});
        shield_ = true;
        give(HelpType::Skip, "Skip", "X");
        break;
    case 2:
        // Radar chi mo cac o xung quanh khi nguoi choi tu nhan V.
        give(HelpType::Radar, "Radar", "V");
        give(HelpType::Fifty, "50:50", "F");
        break;
    case 3:
        // Chi mo tam nhin. Bay va trang thai tra loi van duoc giu nguyen.
        maze_.Reveal(player_.Row(), player_.Col(), 2 * maze_.Size());
        receipt_.push_back({"Full map revealed", "Traps are still active"});
        break;
    case 4:
        enemy_.Reset(maze_, false);
        receipt_.push_back({"Hunter disabled", "Safe from pursuit this sector"});
        give(HelpType::Shield, "Shield", "B");
        give(HelpType::Fifty, "50:50", "F");
        break;
    }
    taken = true;
    string entry = "Lab solved";
    for (const auto& row : receipt_)
        entry += " / " + row.title;
    Capture(entry);
}

// Anh chup logic luu du lieu cua cac o, khong luu bien con tro trong Maze.
void Game::Capture(const string& note) {
    if (run_.course.layout.empty()) return;
    Moment m{raceClock_,   player_.Row(),   player_.Col(),   enemy_.Row(), enemy_.Col(),
             player_.HP(), player_.Score(), player_.Steps(), note,         maze_.Snapshot()};
    if (run_.log.size() < 16000)
        run_.log.push_back(std::move(m));
    else
        run_.log.back() = std::move(m);
}
void Game::Archive(const string& note, bool completed) {
    Capture(note);
    // Khi dua, chi thay ban ghi neu ve dich va tot hon moc da luu.
    // So voi saved_ vi sau khi nhan R, ghost_ co the la moc cu hon.
    if (racing_) {
        if (!completed) return;
        if (saved_.Finished() && run_.Duration() >= saved_.Duration()) return;
    }
    saved_ = run_;
    savedOk_ = saved_.Save("last_run.plr");
}
void Game::SaveOnClose() {
    // Nguoi choi da pha cua E. Neu dong cua so trong 1,15 giay hieu ung,
    // van tinh qua man va luu thuong dung mot lan nhu khi xem het hieu ung.
    if (state_ == ScreenState::Playing && exitBreaking_ && maze_.ExitBroken()) {
        exitBreaking_ = false;
        CompleteLevel();
        return;
    }
    if (run_.log.size() < 2) return;
    auto screen = state_;
    if (screen == ScreenState::Playback) screen = fromReplay_;
    if (screen == ScreenState::Notebook) screen = notebookReturn_;
    if (screen == ScreenState::Playing || screen == ScreenState::Question ||
        screen == ScreenState::RiskChoice || screen == ScreenState::Paused ||
        screen == ScreenState::Experiment)
        Archive("Session closed");
}

void Game::OpenReplay() {
    if (state_ == ScreenState::Paused) {
        Capture("Paused");
        if (run_.log.empty()) return;
    } else if (saved_.log.empty()) {
        return;
    }
    fromReplay_ = state_;
    state_ = ScreenState::Playback;
    moment_ = 0;
    drawnMoment_ = -1;
    cursor_ = 0;
    speed_ = 1;
    pausedReplay_ = false;
}
void Game::UpdateReplay(float dt) {
    const Replay& tape = fromReplay_ == ScreenState::Paused ? run_ : saved_;
    if (IsKeyPressed(KEY_ESCAPE)) {
        state_ = fromReplay_;
        return;
    }
    if (IsKeyPressed(KEY_SPACE)) {
        if (cursor_ >= tape.Duration()) {
            cursor_ = 0;
            moment_ = 0;
            pausedReplay_ = false;
        } else
            pausedReplay_ = !pausedReplay_;
    }
    int step = int(IsKeyPressed(KEY_RIGHT)) - int(IsKeyPressed(KEY_LEFT));
    if (step != 0) {
        // Co the xem tung su kien cung thoi diem, vi du tru HP va ve checkpoint.
        pausedReplay_ = true;
        moment_ = clamp(moment_ + step, 0, int(tape.log.size()) - 1);
        cursor_ = tape.log[moment_].time;
    }
    if (!pausedReplay_) {
        cursor_ = min(tape.Duration(), cursor_ + dt * speed_);
        moment_ = tape.IndexAt(cursor_);
        if (cursor_ >= tape.Duration()) pausedReplay_ = true;
    }
}

void Game::GenerateDraft(int level) {
    draft_.level = level;
    if (draft_.Deck(bank_).empty()) draft_.topic = "ALL";
    draft_.seed = unsigned(time(nullptr)) + draft_.seed + 1;
    draftMaze_.Generate(level, draft_.seed);
    if (level == 1 && brush_ == 7) brush_ = 1;
    notice_ = "New layout. Save to keep changes.";
}
void Game::EditQuestion(int index) {
    questionIndex_ = index;
    field_ = 0;
    editing_ = index < int(draft_.questions.size()) ? draft_.questions[index] : Question{};
    editing_.topic = "CUSTOM";
    notice_.clear();
    state_ = ScreenState::WriteQuestion;
}

// Font cua game dung bo ma ASCII. Han che do dai de nut tra loi con de doc.
void Game::TypeQuestion() {
    if (IsKeyPressed(KEY_ESCAPE)) {
        state_ = ScreenState::Creator;
        notice_ = "Changes discarded.";
        return;
    }
    if (IsKeyPressed(KEY_TAB)) field_ = (field_ + 1) % 7;
    string* fields[] = {&editing_.prompt,     &editing_.options[0], &editing_.options[1],
                        &editing_.options[2], &editing_.options[3], &editing_.formula,
                        &editing_.explanation};
    string& s = *fields[field_];
    int limit = field_ == 0 ? 90 : field_ == 5 ? 36 : field_ == 6 ? 54 : 24;
    if ((IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) && !s.empty())
        s.pop_back();
    if (IsKeyPressed(KEY_DELETE)) s.clear();
    for (int ch = GetCharPressed(); ch; ch = GetCharPressed()) {
        if (ch >= 32 && ch <= 126 && int(s.size()) < limit) s += char(ch);
    }
}
