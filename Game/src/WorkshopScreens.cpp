// Man hinh thi nghiem, xem lai va tao de. Toa do deu theo khung ao 1440 x 860.
#include "Game.h"
#include "Renderer.h"
#include <algorithm>
#include <cmath>
using namespace std;
using namespace Cfg;

namespace {
// Dung chung thanh tieu de va nut quay lai de ba man moi giong giao dien cu.
bool Header(const char* group, const char* name, Color color) {
    DrawRectangleGradientH(46, 27, 1348, 81, {28, 55, 80, 255}, {13, 26, 43, 210});
    DrawRectangle(46, 27, 6, 81, color);
    UI::Text(group, 78, 35, 16, color);
    UI::Text(name, 76, 54, 36);
    return UI::Button({1196, 42, 176, 50}, "BACK   [ESC]", color, true, 18);
}
// Mau vang la gia tri can dat. Xanh la ket qua da chay thu.
void Scope(int x, int y, int w, int h, Color color) {
    DrawRectangle(x, y, w, h, {10, 23, 40, 255});
    for (int i = 0; i <= w; i += 32)
        DrawLine(x + i, y, x + i, y + h, Fade(color, .075f));
    for (int i = 0; i <= h; i += 32)
        DrawLine(x, y + i, x + w, y + i, Fade(color, .075f));
    for (int dx : {0, w})
        for (int dy : {0, h}) {
            DrawRectangle(x + dx - (dx ? 20 : 0), y + dy, 22, 2, color);
            DrawRectangle(x + dx, y + dy - (dy ? 20 : 0), 2, 22, color);
        }
}
} // namespace

void Game::DrawExperiment() {
    Color color = UI::SectorColor(maze_.Size());
    if (Header(TextFormat("PHYSICS ANOMALY    /    SECTOR 0%d", level_), experiment_->Title(), color))
        state_ = ScreenState::Playing;
    UI::Panel({46, 134, 866, 677}, color);
    UI::Panel({938, 134, 456, 677}, color);
    UI::Text("01    /    LIVE MODEL", 81, 165, 19, color);
    UI::Text(testing_    ? "RUNNING"
             : rewarded_ ? "ONLINE"
                         : "STANDBY",
             760, 165, 17, rewarded_ ? TRAIL_NEON : GOLD_NEON);
    Scope(78, 211, 800, 448, color);
    experiment_->Draw(trial_, visualTime_);
    UI::StatusBar({79, 677, 800, 5}, trial_, rewarded_ ? TRAIL_NEON : color);
    UI::Text(attempted_ ? "MODEL OUTPUT" : "PREDICTION", 85, 703, 15, MUTED_TEXT);
    UI::Text(experiment_->Reading().c_str(), 82, 736, 26, WHITE_TEXT);
    // Hien bang ket qua thay cho nut dieu chinh, van thay thi nghiem ben trai.
    if (rewarded_) {
        DrawLabSuccess();
        return;
    }
    UI::Text("02    /    OBJECTIVE", 969, 165, 19, color);
    UI::WrapText(experiment_->Goal(), 969, 211, 21, 397, WHITE_TEXT, 6);
    DrawRectangle(969, 347, 393, 51, {10, 24, 43, 255});
    UI::CenterText(experiment_->Rule(), 1165, 362, 19, GOLD_NEON);
    bool unlocked = !testing_ && !rewarded_;
    for (int i = 0; i < 2; ++i) {
        float y = 428 + i * 77.f;
        UI::CenterText(experiment_->Label(i).c_str(), 1165, int(y) + 14, 21);
        for (int sign : {-1, 1}) {
            if (UI::Button({sign < 0 ? 969.f : 1303.f, y, 58, 55}, sign < 0 ? "-" : "+", color,
                           unlocked, 26)) {
                experiment_->Adjust(i, sign);
                attempted_ = false;
                trial_ = 0;
            }
        }
    }
    Color status = attempted_ && !testing_ ? RED_NEON : GOLD_NEON;
    UI::Text(testing_     ? "MEASURING ..."
             : attempted_ ? "ADJUST AND RETRY"
                          : "REWARD",
             970, 600, 17, status);
    UI::WrapText(LabPreview(), 970, 631, 20, 390, WHITE_TEXT, 3);
    if (UI::Button({968, 709, 396, 67}, "RUN TEST   [ENTER]", status, !testing_, 21))
        TestExperiment();
}

// Dau tich, vong sang va cac dong thuong xuat hien lan luot.
// Giu bang tren man hinh cho den khi nguoi choi tu quay ve me cung.
void Game::DrawLabSuccess() {
    float age = max(0.f, visualTime_ - solvedAt_);
    Vector2 center{1166, 224};
    float pulse = min(1.f, age * 1.5f);
    UI::Glow(center, 100, Fade(TRAIL_NEON, .19f), Fade(TRAIL_NEON, 0));
    DrawRing(center, 42, 45, 0, 360, 72, TRAIL_NEON);
    DrawRing(center, 45 + 32 * pulse, 48 + 32 * pulse, 0, 360, 72, Fade(TRAIL_NEON, 1 - pulse));
    DrawLineEx({1145, 223}, {1160, 238}, 6, TRAIL_NEON);
    DrawLineEx({1156, 238}, {1187, 207}, 6, TRAIL_NEON);
    UI::CenterText("Lab complete!", 1166, 287, 36, TRAIL_NEON);
    UI::CenterText(TextFormat("REWARDS    /    SECTOR %02d", level_), 1166, 349, 16, MUTED_TEXT);

    int count = int(receipt_.size());
    for (int i = 0; i < count; ++i) {
        const auto& row = receipt_[i];
        float progress = clamp((age - .07f * i) * 4.f, 0.f, 1.f);
        float y = 395 + 92.f * i + 46.f * (3 - count) + 12 * (1 - progress);
        Color tone = i == 0 ? TRAIL_NEON : i == 1 ? GOLD_NEON : PURPLE_NEON;
        DrawRectangleRounded({969, y, 394, 80}, .19f, 8, {12, 25, 44, 255});
        DrawRectangleRounded({969, y + 10, 4, 60}, .5f, 6, tone);
        UI::Text(row.title.c_str(), 995, int(y) + 10, 23, tone);
        UI::Text(row.detail.c_str(), 995, int(y) + 46, 17, MUTED_TEXT);
    }
    if (UI::Button({968, 709, 396, 67}, "RETURN TO MAZE   [ENTER]", TRAIL_NEON, true, 20))
        state_ = ScreenState::Playing;
}

void Game::DrawExtras() {
    bool active = state_ == ScreenState::Playing && !exitBreaking_ && warpLeft_ <= 0;
    if (UI::Button({779, 23, 269, 49}, rewarded_ ? "LAB  /  COMPLETE   [L]" : "PHYSICS LAB   [L]",
                   rewarded_ ? TRAIL_NEON : GOLD_NEON, active, 18))
        state_ = ScreenState::Experiment;
    if (racing_)
        DrawGhost();
    else if (practice_)
        UI::Text(run_.course.custom ? "CREATOR  /  TRAINING" : "PORTAL DEMO  /  LV 3",
                 586, 133, 18, GOLD_NEON);
}
// Ghost la du lieu de so sanh, khong duoc goi MoveInto hay kich hoat TileEvent.
void Game::DrawGhost() {
    const auto& m = ghost_.log[ghost_.IndexAt(raceClock_)];
    int cell = UI::CellSize(maze_.Size());
    Rectangle board = UI::MazeBounds(maze_.Size());
    int x = int(board.x) + cell * m.col + cell / 2, y = int(board.y) + cell * m.row + cell / 2;
    float radius = cell * (.38f + .035f * sinf(visualTime_ * 4));
    DrawRing({float(x), float(y)}, radius, radius + 2, 0, 360, 36, PURPLE_NEON);
    if (m.row != player_.Row() || m.col != player_.Col()) {
        UI::TinyRobot(x, y, int(cell * .54f), PURPLE_NEON, visualTime_);
        DrawRectangle(x - cell / 3, y - cell / 3, 2 * cell / 3, 2 * cell / 3,
                      Fade(PURPLE_NEON, .18f));
    }
    UI::Text(TextFormat("GHOST    %.1f / %.1f s", raceClock_, ghost_.Duration()), 574, 116, 17,
             PURPLE_NEON);
    UI::Text(raceClock_ >= ghost_.Duration() ? "RECORDING ENDED" : "RACE IN PROGRESS", 574, 145, 15,
             MUTED_TEXT);
}

void Game::DrawReplay() {
    bool live = fromReplay_ == ScreenState::Paused;
    const Replay& tape = live ? run_ : saved_;
    const auto& m = tape.log[moment_];
    if (Header("REPLAY    /    FLIGHT RECORDER",
               TextFormat("Sector 0%d    /    Mission playback", tape.course.level), PURPLE_NEON))
        state_ = fromReplay_;
    // Chi khoi phuc ma tran khi chuyen moc, khong tao lai moi khung hinh.
    if (drawnMoment_ != moment_) {
        preview_.Restore(tape.course.level, m.map, true);
        drawnMoment_ = moment_;
    }
    UI::Panel({46, 134, 832, 618}, PURPLE_NEON);
    UI::MazeBoard(preview_, m.row, m.col, m.enemyRow, m.enemyCol, cursor_, tape.course.level == 1);
    UI::Panel({900, 134, 494, 618}, PURPLE_NEON);
    UI::Text("RUN DATA", 932, 160, 18, PURPLE_NEON);
    UI::Text(TextFormat("%.1f  /  %.1f s", cursor_, tape.Duration()), 930, 190, 32);
    UI::Text(TextFormat("HP   %d / 5       SCORE   %d       STEPS   %d", m.hp, m.score, m.steps), 932,
             251, 18, TRAIL_NEON);
    DrawLine(932, 296, 1360, 296, {65, 85, 104, 255});
    UI::Text(TextFormat("EVENT   %03d / %03d", moment_ + 1, int(tape.log.size())), 932, 315, 17,
             MUTED_TEXT);
    UI::WrapText(m.note, 932, 352, 17, 420, WHITE_TEXT, 4);
    for (int i = 1; i <= 3 && moment_ - i >= 0; ++i) {
        const auto& old = tape.log[moment_ - i];
        string note = old.note.size() > 29 ? old.note.substr(0, 26) + "..." : old.note;
        UI::Text(TextFormat("%6.1f s", old.time), 932, 507 + i * 31, 16, PURPLE_NEON);
        UI::Text(note.c_str(), 1022, 507 + i * 31, 16, MUTED_TEXT);
    }
    // Khi van con chien dich, xem lai xong phai ve duoc man tiep theo.
    if (live) {
        UI::CenterText("Back to pause   [ESC]", 1147, 673, 18, GOLD_NEON);
    } else if (fromReplay_ == ScreenState::LevelClear) {
        if (UI::Button({933, 656, 426, 62}, "BACK TO SECTOR CLEAR   [ESC]", TRAIL_NEON, true, 18))
            state_ = fromReplay_;
        UI::CenterText("Start a ghost race from the main menu.", 1147, 724, 16, MUTED_TEXT);
    } else if (!tape.fixedWalls) {
        UI::CenterText("Moving walls / replay only", 1147, 669, 19, GOLD_NEON);
        UI::CenterText("Finish a new run to race on fixed walls.", 1147, 704, 16, MUTED_TEXT);
    } else if (UI::Button({933, 656, 426, 62}, "RACE GHOST    /    SAME MAZE", PURPLE_NEON, true, 19)) {
        StartPractice(saved_.course, true);
        return;
    }
    if (UI::Button({46, 774, 176, 55}, pausedReplay_ ? "PLAY   [SPACE]" : "PAUSE   [SPACE]",
                   CYAN_NEON, true, 16)) {
        if (cursor_ >= tape.Duration()) {
            cursor_ = 0;
            moment_ = 0;
            pausedReplay_ = false;
        } else
            pausedReplay_ = !pausedReplay_;
    }
    // Co the keo truc thoi gian, hoac dung phim trai/phai de xem tung su kien.
    Rectangle rail{250, 780, 784, 43};
    float duration = max(.001f, tape.Duration());
    Vector2 mouse = UI::MousePosition();
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse, rail)) {
        cursor_ = clamp((mouse.x - rail.x) / rail.width, 0.f, 1.f) * tape.Duration();
        moment_ = tape.IndexAt(cursor_);
        pausedReplay_ = true;
    }
    UI::StatusBar({250, 797, 784, 8}, cursor_ / duration, PURPLE_NEON);
    DrawCircle(250 + int(784 * cursor_ / duration), 801, 9, WHITE_TEXT);
    UI::CenterText("DRAG TO SEEK    /    LEFT & RIGHT  :  STEP THROUGH EVENTS", 642, 818, 14,
                   MUTED_TEXT);
    for (int i = 0; i < 3; ++i) {
        float rate = i == 0 ? .5f : i == 1 ? 1 : 2;
        if (UI::Button({1068 + i * 112.f, 774, 101, 55},
                       i == 0   ? "0.5x"
                       : i == 1 ? "1x"
                                : "2x",
                       speed_ == rate ? TRAIL_NEON : MUTED_TEXT, true, 19))
            speed_ = rate;
        if (speed_ == rate) DrawRectangle(1087 + i * 112, 824, 64, 3, TRAIL_NEON);
    }
}

// Dung chung MazeBoard va MazeBounds voi man choi. Vi tri click khop voi o
// ke ca khi cua so da phong to hoac co vien den hai ben.
void Game::DrawCreator() {
    if (Header("CHALLENGE CREATOR    /    DESIGN MODE", "Build a sector", TRAIL_NEON))
        state_ = ScreenState::Menu;
    Color accent = UI::SectorColor(draftMaze_.Size());
    UI::Panel({46, 134, 829, 683}, accent);
    UI::Text("LEFT CLICK   /   PAINT", 83, 150, 16, accent);
    UI::Text("RIGHT CLICK   /   TOGGLE NEAREST WALL", 464, 150, 16, accent);
    UI::MazeBoard(draftMaze_, -1, -1, -1, -1, visualTime_, true);
    Vector2 mouse = UI::MousePosition();
    Rectangle board = UI::MazeBounds(draftMaze_.Size());
    int cell = UI::CellSize(draftMaze_.Size());
    if (CheckCollisionPointRec(mouse, board) && mouse.x < board.x + board.width &&
        mouse.y < board.y + board.height) {
        int r = int(mouse.y - board.y) / cell, c = int(mouse.x - board.x) / cell;
        float x = board.x + c * cell, y = board.y + r * cell;
        DrawRectangleLinesEx({x + 3, y + 3, float(cell - 6), float(cell - 6)}, 2, GOLD_NEON);
        float dx = mouse.x - x, dy = mouse.y - y;
        float distances[] = {dy, cell - dx, cell - dy, dx};
        int edge = int(min_element(distances, distances + 4) - distances);
        Vector2 corners[] = {{x, y}, {x + cell, y}, {x + cell, y + cell}, {x, y + cell}, {x, y}};
        DrawLineEx(corners[edge], corners[edge + 1], 5, GOLD_NEON);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            notice_ = draftMaze_.Paint(r, c, brush_) ? "Tile updated."
                                                     : "Protected tile. Choose another room.";
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
            notice_ = draftMaze_.ToggleWall(r, c, edge) ? "Wall updated. Route checked."
                                                        : "Blocked: border or disconnected rooms.";
    }
    UI::Text("S", 100, 240, 28, TRAIL_NEON);
    UI::Text("START", 83, 279, 15, MUTED_TEXT);
    UI::Text("E", 100, 583, 28, GOLD_NEON);
    UI::Text("EXIT", 89, 622, 15, MUTED_TEXT);
    UI::CenterText(notice_.c_str(), 458, 761, 18, GOLD_NEON);
    UI::Panel({900, 134, 494, 683}, TRAIL_NEON);
    UI::Text("01    /    GRID", 929, 155, 17, TRAIL_NEON);
    if (UI::Button({1168, 147, 194, 36}, "NEW LAYOUT", GOLD_NEON, true, 15))
        GenerateDraft(draft_.level);
    for (int i = 1; i <= 4; ++i) {
        float x = 930 + 110.f * (i - 1);
        if (UI::Button({x, 198, 102, 45}, TextFormat("%d x %d", 4 + 2 * i, 4 + 2 * i),
                       i == draft_.level ? accent : MUTED_TEXT, true, 16) &&
            i != draft_.level)
            GenerateDraft(i);
        if (draft_.level == i) DrawRectangle(int(x) + 16, 239, 70, 3, accent);
    }
    UI::Text("02    /    TILE BRUSH", 929, 266, 17, TRAIL_NEON);
    const int ids[] = {1, 2, 3, 4, 7, 0};
    const char* names[] = {"Trap", "Medkit", "Supply", "Checkpoint", "Signal", "Erase"};
    Color colors[] = {RED_NEON, TRAIL_NEON, GOLD_NEON, PURPLE_NEON, PURPLE_NEON, MUTED_TEXT};
    for (int i = 0; i < 6; ++i) {
        float x = 930 + 147.f * (i % 3), y = 300 + 55.f * (i / 3);
        if (UI::Button({x, y, 138, 45}, names[i], colors[i], i != 4 || draft_.level > 1, 17))
            brush_ = ids[i];
        if (brush_ == ids[i]) DrawRectangle(int(x) + 15, int(y) + 39, 108, 4, colors[i]);
    }
    UI::Text("03    /    QUIZ SETTINGS", 929, 427, 17, TRAIL_NEON);
    if (UI::Button({930, 460, 432, 43}, ("Source:   " + draft_.topic + "    >").c_str(), PURPLE_NEON,
                   true, 17)) {
        // Bo qua chu de chua co cau vua suc o level nay, ke ca bo tu soan rong.
        auto next = find(topics_.begin(), topics_.end(), draft_.topic);
        for (size_t i = 0; i < topics_.size(); ++i) {
            if (next == topics_.end() || ++next == topics_.end()) next = topics_.begin();
            draft_.topic = *next;
            if (!draft_.Deck(bank_).empty()) break;
        }
    }
    UI::CenterText(TextFormat("%d s  /  question", draft_.seconds), 1146, 529, 18);
    for (int k : {-1, 1})
        if (UI::Button({k < 0 ? 930.f : 1280.f, 517, 82, 45}, k < 0 ? "- 5" : "+ 5", GOLD_NEON, true,
                       17))
            draft_.seconds = clamp(draft_.seconds + 5 * k, 10, 90);
    int count = int(draft_.questions.size());
    if (UI::Button({930, 578, 202, 47}, TextFormat("+  NEW   %d / 20", count), CYAN_NEON, count < 20,
                   16))
        EditQuestion(count);
    if (UI::Button({1146, 578, 216, 47}, "EDIT QUESTIONS", CYAN_NEON, count > 0, 16)) EditQuestion(0);
    DrawLine(930, 648, 1362, 648, {63, 89, 109, 255});
    if (UI::Button({930, 670, 125, 44}, TextFormat("SLOT  %d  >", slot_), GOLD_NEON, true, 16))
        slot_ = slot_ % 3 + 1;
    string file = "challenge_" + to_string(slot_) + ".plm";
    if (UI::Button({1068, 670, 139, 44}, "LOAD", MUTED_TEXT, true, 16)) {
        if (draft_.Load(file, bank_)) {
            draftMaze_.Restore(draft_.level, draft_.layout);
            brush_ = 1;
            notice_ = "Loaded " + file;
        } else
            notice_ = "Empty slot or invalid map. Draft kept.";
    }
    bool save = UI::Button({1221, 670, 141, 44}, "SAVE", MUTED_TEXT, true, 16);
    bool play =
        UI::Button({930, 737, 432, 54}, "PLAYTEST    /    START CHALLENGE", TRAIL_NEON, true, 18);
    if (save || play) {
        draft_.layout = draftMaze_.Snapshot();
        if (!draftMaze_.CanEscape())
            notice_ = "Open a route to E first.";
        else if (save)
            notice_ = draft_.Save(file) ? "Saved " + file : "Cannot write this folder.";
        else
            StartPractice(draft_, false);
    }
}

void Game::DrawQuestionEditor() {
    int count = int(draft_.questions.size());
    bool adding = questionIndex_ == count;
    if (Header("CHALLENGE CREATOR    /    QUESTION BANK",
               TextFormat("Question %02d", questionIndex_ + 1), PURPLE_NEON)) {
        state_ = ScreenState::Creator;
        notice_ = "Editing cancelled.";
    }
    UI::Panel({46, 134, 1348, 683}, PURPLE_NEON);
    UI::Text("Click a field to type   /   TAB next   /   DEL clear field   /   English or Vietnamese "
             "without accents",
             83, 160, 18, MUTED_TEXT);
    const char* labels[] = {"PROMPT", "A", "B", "C", "D", "FORMULA", "EXPLANATION"};
    string* values[] = {&editing_.prompt,     &editing_.options[0], &editing_.options[1],
                        &editing_.options[2], &editing_.options[3], &editing_.formula,
                        &editing_.explanation};
    for (int i = 0; i < 7; ++i) {
        float y = 204.f + 63 * i;
        Rectangle box{277, y, i >= 1 && i <= 4 ? 852.f : 1076.f, 51};
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(UI::MousePosition(), box))
            field_ = i;
        Color color = i == field_ ? TRAIL_NEON : MUTED_TEXT;
        UI::Text(labels[i], 85, int(y) + 14, 18, color);
        DrawRectangleRec(box, i == field_ ? PANEL_HI : BG);
        DrawRectangleLinesEx(box, 1, Fade(color, i == field_ ? .9f : .27f));
        string value = *values[i];
        if (i == field_ && fmodf(visualTime_, 1) < .6f) value += "|";
        while (UI::Width(value.c_str(), 19) > box.width - 32)
            value.erase(0, 1);
        UI::Text(value.c_str(), 293, int(y) + 13, 19);
        if (i >= 1 && i <= 4) {
            bool correct = editing_.correctIndex == i - 1;
            if (UI::Button({1151, y, 202, 49}, correct ? "CORRECT" : "SET AS KEY",
                           correct ? TRAIL_NEON : MUTED_TEXT, true, 16))
                editing_.correctIndex = i - 1;
        }
    }
    UI::Text(notice_.c_str(), 85, 662, 17, GOLD_NEON);
    if (UI::Button({85, 728, 148, 54}, "PREVIOUS", MUTED_TEXT, !adding && questionIndex_ > 0, 16))
        EditQuestion(questionIndex_ - 1);
    if (UI::Button({250, 728, 148, 54}, "NEXT", MUTED_TEXT, questionIndex_ + 1 < count, 16))
        EditQuestion(questionIndex_ + 1);
    if (UI::Button({422, 728, 168, 54}, "REMOVE", RED_NEON, !adding, 16)) {
        draft_.questions.erase(draft_.questions.begin() + questionIndex_);
        if (draft_.questions.empty()) draft_.topic = "ALL";
        notice_ = "Question removed from draft.";
        state_ = ScreenState::Creator;
    }
    if (UI::Button({955, 728, 398, 54}, "APPLY TO DRAFT", TRAIL_NEON, true, 18)) {
        if (!Course::Valid(editing_)) {
            notice_ = "Fill all fields and use four distinct choices.";
            return;
        }
        if (adding)
            draft_.questions.push_back(editing_);
        else
            draft_.questions[questionIndex_] = editing_;
        draft_.topic = "MY QUESTIONS";
        notice_ = "Question applied. Save the map to keep it.";
        state_ = ScreenState::Creator;
    }
}
