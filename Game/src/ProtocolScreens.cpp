// Man hinh va hinh minh hoa cua ban nang cap, chi dung cac hinh 2D cua Raylib.
#include "Game.h"
#include "GameText.h"
#include "Renderer.h"
#include <algorithm>
#include <cmath>

using namespace std;

namespace {
const Color INK{28, 50, 58, 255};
const Color PAPER{239, 235, 218, 255};
const Color AMBER{255, 183, 89, 255};

// Chieu toa do hang, cot va chieu cao cua sa ban len mat phang man hinh.
Vector2 Project(float col, float row, float height = 0) {
    return {1009 + (col - row) * 46, 266 + (col + row) * 22 - height};
}

// Bon goc luon theo cung mot chieu, ve hai tam giac de tao mot mat.
void Face(Vector2 a, Vector2 b, Vector2 c, Vector2 d, Color color) {
    if ((b.x - a.x) * (c.y - a.y) > (b.y - a.y) * (c.x - a.x)) {
        swap(b, d);
    }
    DrawTriangle(a, b, c, color);
    DrawTriangle(a, c, d, color);
}

// Chieu bon dinh roi ve ba mat thay duoc cua mot khoi tren sa ban.
void Block(float x, float y, float width, float depth, float h, Color top, Color left, Color right) {
    Vector2 a = Project(x, y, h);
    Vector2 b = Project(x + width, y, h);
    Vector2 c = Project(x + width, y + depth, h);
    Vector2 d = Project(x, y + depth, h);
    Face(b, Project(x + width, y), Project(x + width, y + depth), c, right);
    Face(d, c, Project(x + width, y + depth), Project(x, y + depth), left);
    Face(a, b, c, d, top);
}

// Sa ban minh hoa tren menu. Me cung that van sinh rieng khi nhan Start.
void DrawLabModel(float time) {
    UI::Glow({1009, 414}, 312, {32, 181, 157, 47}, {32, 181, 157, 0});
    for (int i = -1; i <= 7; ++i) {
        DrawLineEx(Project(i, -1), Project(i, 7), 1, {57, 96, 105, 80});
        DrawLineEx(Project(-1, i), Project(7, i), 1, {57, 96, 105, 80});
    }
    // Ba tang de giup nhin thay chieu day cua mo hinh.
    for (int k = 19; k >= 1; --k) {
        Face(Project(0, 0, -k), Project(6, 0, -k), Project(6, 6, -k), Project(0, 6, -k),
             k == 13 ? Cfg::CYAN_NEON : Color{19, 54, 63, 255});
    }
    const char* layout[] = {"....#.", ".##.#.", "...#..", ".#.#.#", ".#...#", "...#.."};
    for (int row = 0; row < 6; ++row) {
        for (int col = 0; col < 6; ++col) {
            bool block = layout[row][col] == '#';
            Color floor = (row + col) % 2 ? Color{25, 68, 75, 255} : Color{32, 82, 87, 255};
            Block(col, row, .96f, .96f, block ? 34 : 3, block ? Color{121, 197, 185, 255} : floor,
                  {32, 100, 107, 255}, {22, 78, 90, 255});
            if (!block && (row == 0 && col < 3)) {
                Vector2 a = Project(col + .18f, row + .48f, 5);
                DrawLineEx(a, Project(col + .85f, row + .48f, 5), 4, Cfg::TRAIL_NEON);
            }
        }
    }
    Vector2 robot = Project(2.5f, .5f, 22 + sinf(time * 2) * 3);
    UI::TinyRobot(static_cast<int>(robot.x), static_cast<int>(robot.y), 49, Cfg::TRAIL_NEON, time);
    Vector2 gate = Project(5.45f, 5.45f, 5);
    DrawEllipse(static_cast<int>(gate.x), static_cast<int>(gate.y), 24, 10, {236, 171, 83, 170});
    DrawLineEx({gate.x - 15, gate.y}, {gate.x - 15, gate.y - 36}, 4, AMBER);
    DrawLineEx({gate.x + 15, gate.y}, {gate.x + 15, gate.y - 36}, 4, AMBER);
    DrawLineEx({gate.x - 15, gate.y - 36}, {gate.x + 15, gate.y - 36}, 4, AMBER);
}

// Ve song theo thoi gian; pha tron hai tan so cho che do qua tai.
void DrawWave(int x, int y, int width, Color color, bool overload, float time) {
    for (int i = 0; i < width; i += 20) {
        DrawLine(x + i, y - 27, x + i, y + 27, {50, 77, 86, 130});
    }
    DrawLine(x, y, x + width, y, {82, 108, 112, 180});
    Vector2 previous{static_cast<float>(x), static_cast<float>(y)};
    for (int i = 0; i <= width; i += 3) {
        float phase = i * .027f - time * 1.5f;
        float height = 10 * sinf(phase);
        if (overload) {
            height = 16 * sinf(2 * phase) + 6 * sinf(5 * phase);
        }
        Vector2 next{static_cast<float>(x + i), y - height};
        if (i > 0) {
            DrawLineEx(previous, next, 2.4f, color);
        }
        previous = next;
    }
}
} // namespace

// Ve menu va dung chung toa do nut voi phan xu ly thao tac chuot.
void Game::DrawMenu() {
    UI::Text("Physics Labyrinth", 85, 50, 25, Cfg::WHITE_TEXT);
    DrawLine(86, 100, 1354, 100, {64, 98, 105, 210});
    if (UI::Button({795, 36, 270, 48}, "PORTAL DEMO   [T]", Cfg::CYAN_NEON, true, 18))
        PortalDemo();
    UI::Text("F11   FULL SCREEN", 1140, 58, 17, Cfg::MUTED_TEXT);
    UI::Text("ESCAPE", 83, 145, 102, Cfg::WHITE_TEXT);
    UI::Text("PROTOCOL", 81, 240, 100, Cfg::TRAIL_NEON);
    UI::Text("Solve physics questions to reach the exit.", 88, 356, 23, Cfg::MUTED_TEXT);
    DrawLabModel(visualTime_);
    UI::Text("START", 741, 279, 15, Cfg::TRAIL_NEON);
    DrawLine(804, 288, 945, 288, {83, 172, 151, 185});
    UI::Text("EXIT", 1151, 540, 16, AMBER);
    DrawLine(1035, 548, 1139, 548, {192, 141, 76, 210});
    UI::Text("LAB TOOLS", 699, 607, 17, Cfg::PURPLE_NEON);
    UI::Text(saved_.log.empty() ? "Finish a run or pause to replay"
                                : (savedOk_ ? "Last run available" : "Last run in memory only"),
             945, 607, 16, Cfg::MUTED_TEXT);
    if (UI::Button({697, 644, 312, 66}, "CHALLENGE CREATOR   [C]", Cfg::PURPLE_NEON, true, 19))
        state_ = ScreenState::Creator;
    if (UI::Button({1027, 644, 308, 66}, "REPLAY  +  GHOST   [P]", AMBER, !saved_.log.empty(), 19))
        OpenReplay();
    if (UI::Button(GameText::MENU_BUTTONS[0], "START MISSION   [ENTER]", Cfg::TRAIL_NEON)) {
        StartNewRun();
    }
    if (UI::Button(GameText::MENU_BUTTONS[1], "LEVEL SELECT", Cfg::CYAN_NEON)) {
        state_ = ScreenState::LevelSelect;
    }
    if (UI::Button(GameText::MENU_BUTTONS[2], "HOW TO PLAY", Cfg::CYAN_NEON)) {
        state_ = ScreenState::HowTo;
    }
    if (UI::Button(GameText::MENU_BUTTONS[3], "PHYSICS NOTEBOOK   [N]", AMBER)) {
        OpenNotebook();
    }
    DrawLine(86, 756, 1354, 756, {64, 98, 105, 210});
    UI::Text(TextFormat("PERSONAL BEST   %d", highScore_), 88, 783, 19, AMBER);
    if (UI::Button({1160, 770, 190, 47}, "EXIT   [ESC]", Cfg::MUTED_TEXT, true, 16)) {
        running_ = false;
    }
}

// Cho nguoi choi chon muc rui ro truoc khi bat dau tinh gio.
void Game::DrawRiskChoice() {
    UI::Panel({160, 112, 1120, 629}, Cfg::TRAIL_NEON, .35f);
    UI::Text("RISK & REWARD", 210, 151, 49);
    UI::Text("Choose before the question is revealed.", 213, 218, 22, Cfg::MUTED_TEXT);
    for (int i = 0; i < 2; ++i) {
        bool risk = i == 1;
        int x = 212 + i * 528;
        QuizMode mode = risk ? QuizMode::Overload : QuizMode::Step;
        Color color = risk ? AMBER : Cfg::TRAIL_NEON;
        DrawRectangle(x, 289, 486, 321, {13, 36, 47, 255});
        DrawRectangle(x, 289, 486, 4, color);
        UI::Text(risk ? "OVERLOAD" : "STANDARD", x + 24, 312, 30, color);
        DrawWave(x + 24, 401, 436, color, risk, visualTime_);
        UI::Text(TextFormat("+%d points  /  correct", risk ? RISK_SCORE : STEP_SCORE), x + 24, 459,
                 25);
        UI::Text(TextFormat("Wrong or timeout: %d HP damage", risk ? RISK_DAMAGE : 1), x + 24, 509,
                 19);
        UI::Text(TextFormat("%g seconds   |   %s", QuestionSeconds(mode),
                            risk ? "Skip locked" : "Skip available if charged"),
                 x + 24, 550, 18, Cfg::MUTED_TEXT);
        if (UI::Button({static_cast<float>(x), 628, 486, 58},
                       risk ? "[2]   TAKE THE RISK" : "[1]   PLAY STANDARD", color)) {
            BeginQuiz(mode);
        }
    }
}

// Ve chuoi tra loi dung va so cau con thieu de nhan thuong.
void Game::DrawComboPanel() {
    int x = Cfg::SIDE_X;
    UI::Panel({static_cast<float>(x), 647, Cfg::SIDE_W, 153}, Cfg::TRAIL_NEON);
    UI::Text(TextFormat("COMBO   %d", player_.Streak()), x + 25, 663, 24, Cfg::TRAIL_NEON);
    UI::Text(TextFormat("BEST  %d", player_.BestStreak()), x + 330, 669, 17, Cfg::MUTED_TEXT);
    int progress = player_.Streak() % Player::COMBO_INTERVAL;
    for (int i = 0; i < Player::COMBO_INTERVAL; ++i) {
        DrawRectangle(x + 26 + i * 143, 705, 131, 7,
                      i < progress ? Cfg::TRAIL_NEON : Color{48, 78, 89, 255});
    }
    UI::Text(
        TextFormat("%d more for +%d points", Player::COMBO_INTERVAL - progress, Player::COMBO_BONUS),
        x + 26, 720, 17, Cfg::MUTED_TEXT);
    UI::Text(emergencyReady_ ? "Rescue available" : "Rescue used", x + 26, 760, 18,
             emergencyReady_ ? Cfg::GOLD_NEON : Cfg::MUTED_TEXT);
    if (UI::Button({1160, 748, 204, 41}, "NOTEBOOK  [N]", Cfg::CYAN_NEON,
                   state_ == ScreenState::Playing && !exitBreaking_ && warpLeft_ <= 0, 16)) {
        OpenNotebook();
    }
}

// Hien ket qua, cong thuc va loi giai cua trang duoc chon trong so tay.
void Game::DrawNotebook() {
    Color muted{68, 92, 98, 255};
    UI::Text("PHYSICS NOTEBOOK", 105, 65, 49, Cfg::WHITE_TEXT);
    UI::Text(TextFormat("%d / %d questions recorded", notebook_.Count(), bank_.Count()), 108, 133, 21,
             Cfg::TRAIL_NEON);
    DrawRectangleRounded({107, 200, 1226, 495}, .035f, 12, {13, 31, 40, 255});
    DrawRectangleRounded({100, 190, 1232, 494}, .035f, 12, PAPER);
    DrawRectangle(134, 190, 3, 494, {211, 141, 120, 255});
    for (int y = 223; y < 670; y += 47) {
        DrawCircle(117, y, 4, muted);
    }
    if (notebook_.Count() == 0) {
        UI::Text("Your first page", 175, 252, 39, INK);
        UI::WrapText("Answer a physics question to collect its formula and worked solution here.",
                     177, 337, 25, 870, muted);
    } else {
        const NotebookPage& page = notebook_.Page(pageIndex_);
        const Question& q = page.question;
        UI::Text(q.topic.c_str(), 173, 219, 20, muted);
        UI::Text(TextFormat("PAGE %02d / %02d", pageIndex_ + 1, notebook_.Count()), 1076, 220, 18,
                 muted);
        UI::WrapText(q.prompt, 172, 275, 29, 1060, INK, 6);
        DrawRectangle(170, 363, 1090, 70, {214, 225, 207, 255});
        UI::Text("FORMULA", 190, 389, 16, muted);
        UI::Text(q.formula.c_str(), 315, 382, 25, INK);
        UI::Text("ANSWER", 175, 461, 16, muted);
        UI::Text(q.options[q.correctIndex].c_str(), 315, 453, 24, INK);
        UI::WrapText(q.explanation, 175, 514, 23, 1050, INK, 6);
        DrawLine(175, 594, 1260, 594, {166, 184, 177, 255});
        const char* last = "correct";
        if (page.latest == StudyResult::Wrong) {
            last = "incorrect";
        }
        if (page.latest == StudyResult::Timeout) {
            last = "timed out";
        }
        UI::Text(TextFormat("Correct %d   /   Missed %d   /   Last attempt: %s", page.correct,
                            page.missed, last),
                 175, 620, 19, muted);
    }
    if (UI::Button({102, 724, 252, 55}, "PREVIOUS  [LEFT]", Cfg::CYAN_NEON, pageIndex_ > 0, 18)) {
        --pageIndex_;
    }
    if (UI::Button({371, 724, 252, 55}, "NEXT  [RIGHT]", Cfg::CYAN_NEON,
                   pageIndex_ + 1 < notebook_.Count(), 18)) {
        ++pageIndex_;
    }
    if (UI::Button({1075, 724, 255, 55}, "CLOSE  [N / ESC]", Cfg::GOLD_NEON, true, 18)) {
        state_ = notebookReturn_;
    }
    if (notebook_.WriteFailed()) {
        UI::Text("Some notes could only be kept in this session.", 105, 809, 17, Cfg::GOLD_NEON);
    }
}
