// GameScreens.cpp - Hien thi tung man hinh game; cac nut click hien tai cung duoc xu ly tai day.
#include "Game.h"
#include "Config.h"
#include "Renderer.h"
#include "GameText.h"
#include <algorithm>
#include <cmath>

// Chon man hinh de ve theo enum ScreenState; main quan ly khung hinh.
void Game::Draw() {
    bool isMenu = state_ == ScreenState::Menu;
    UI::Background(visualTime_, isMenu);
    // Chon man hinh theo trang thai. Modal ve man choi phia sau.
    switch (state_) {
    case ScreenState::Experiment:
        DrawExperiment();
        break;
    case ScreenState::Creator:
        DrawCreator();
        break;
    case ScreenState::WriteQuestion:
        DrawQuestionEditor();
        break;
    case ScreenState::Playback:
        DrawReplay();
        break;
    case ScreenState::Menu:
        DrawMenu();
        break;
    case ScreenState::LevelSelect:
        DrawLevelSelect();
        break;
    case ScreenState::HowTo:
        DrawHowTo();
        break;
    case ScreenState::Playing:
        DrawPlaying();
        break;
    case ScreenState::RiskChoice:
        DrawPlayBehindModal();
        DrawRiskChoice();
        break;
    case ScreenState::Notebook:
        DrawNotebook();
        break;
    case ScreenState::Question:
        DrawPlayBehindModal();
        DrawQuestion();
        break;
    case ScreenState::Paused:
        DrawPlayBehindModal();
        // DrawPlayBehindModal da phu nen toi. Moi lua chon co vung nhan chuot rieng.
        UI::Panel({430, 232, 580, 396}, Cfg::PURPLE_NEON);
        UI::CenterText("SYSTEM PAUSED", 720, 270, 39, Cfg::CYAN_NEON);
        UI::CenterText(TextFormat("SECTOR  0%d     /     %02d:%02d", level_, int(elapsed_) / 60,
                                  int(elapsed_) % 60), 720, 320, 17, Cfg::MUTED_TEXT);
        if (UI::Button({497, 365, 446, 59}, "RESUME     [ENTER / ESC]", Cfg::CYAN_NEON, true, 20))
            state_ = ScreenState::Playing;
        if (UI::Button({497, 440, 446, 59}, "MAIN MENU     [M]", Cfg::PURPLE_NEON, true, 20))
            LeavePausedRun();
        if (UI::Button({497, 515, 446, 59}, "WATCH THIS RUN     [P]", Cfg::GOLD_NEON, true, 20))
            OpenReplay();
        if (racing_)
            UI::CenterText("Leaving now keeps the saved ghost.", 720, 589, 16, Cfg::MUTED_TEXT);
        break;
    case ScreenState::LevelClear:
        DrawLevelClear(false);
        break;
    case ScreenState::Victory:
        DrawLevelClear(true);
        break;
    case ScreenState::GameOver:
        DrawGameOver();
        break;
    }
}

// Ve 4 the level; chi cho chon level da mo khoa.
void Game::DrawLevelSelect() {
    UI::CenterText("SELECT THE SECTOR", 720, 71, 45, Cfg::CYAN_NEON);
    UI::CenterText("Four mazes. One escape. Answer physics questions to move.", 720, 131, 21,
                   Cfg::MUTED_TEXT);
    // Kich thuoc 4 level, nut chi bat khi level da mo khoa.
    const int sizes[4] = {6, 8, 10, 12};
    // Duyet bon phan tu (level, tro giup hoac dap an tuy man hinh).
    for (int i = 0; i < 4; i++) {
        Rectangle bounds{145.0f + (i % 2) * 585, 222.0f + (i / 2) * 250, 545, 214};
        bool open = i + 1 <= unlocked_;
        Color panelColor = Cfg::MUTED_TEXT;
        Color titleColor = Cfg::MUTED_TEXT;
        Color buttonColor = Cfg::MUTED_TEXT;
        const char* buttonLabel = "LOCKED: COMPLETE PREVIOUS LEVEL";
        if (open) {
            panelColor = UI::SectorColor(sizes[i]);
            titleColor = panelColor;
            buttonColor = Cfg::GREEN_NEON;
            if (i == 3) {
                panelColor = Cfg::GOLD_NEON;
            }
        }
        UI::Panel(bounds, panelColor);
        UI::Text(TextFormat("0%d / %dx%d MAZE", i + 1, sizes[i], sizes[i]), (int)bounds.x + 25,
                 (int)bounds.y + 25, 22, titleColor);
        UI::Text(GameText::LEVEL_NAMES[i], (int)bounds.x + 25, (int)bounds.y + 73, 27);
        UI::Text(GameText::LEVEL_TAGS[i], (int)bounds.x + 25, (int)bounds.y + 113, 18,
                 Cfg::MUTED_TEXT);
        Rectangle buttonBounds{bounds.x + 25, bounds.y + 157, bounds.width - 50, 40};
        // TextFormat dung bo dem tam; tao lai nhan ngay truoc khi ve nut.
        if (open) {
            buttonLabel = TextFormat("PLAY LEVEL %d  [ %d ]", i + 1, i + 1);
        }
        if (UI::Button(buttonBounds, buttonLabel, buttonColor, open, 17)) {
            StartNewRun(i + 1);
        }
    }
    if (UI::Button({570, 762, 300, 52}, "BACK TO MENU", Cfg::PURPLE_NEON)) {
        state_ = ScreenState::Menu;
    }
}

// Ve bang huong dan luat choi va phim dieu khien.
void Game::DrawHowTo() {
    UI::Panel({155, 101, 1130, 671}, Cfg::PURPLE_NEON);
    UI::CenterText("MISSION MANUAL", 720, 135, 44, Cfg::CYAN_NEON);
    const char* lines[] = {
        "Move with WASD / arrows. Reach [E] at (N,N), then press D / Right and solve the exit "
        "quiz.",
        "Step quizzes only in new rooms. Walking through or answering a room once makes return trips "
        "free.",
        "On step quizzes 1, 4, 7... choose Standard or Overload before seeing the question.",
        "Overload: +60 points for a correct answer, 2 HP at stake, half the time. Skip is locked.",
        "Each 3 consecutive correct answers earn +15. Wrong, timeout or Skip breaks the streak.",
        "N opens the notebook. Campaign answers are recorded here. L opens the sector lab.",
        "At 0 HP, one emergency quiz per run can restore 2 HP at your last checkpoint. No items.",
        "F: 50:50   B: Shield   X: Skip   V: Radar (Lv2+)   1-4: Answer   Enter: Continue",
        "R: restart sector   Esc: pause or leave boss   F11: full screen   E: boss at red star",
        "C: creator from menu   P: replay from menu, pause or results. Start a ghost race from a "
        "saved run.",
        "Portal A and B are linked. Walk off a gate and enter it again to return. T opens a demo from the menu."};
    for (int i = 0; i < 11; i++) {
        if (i % 2 == 0) {
            DrawRectangle(201, 213 + i * 44, 1037, 40, {28, 49, 79, 110});
        }
        Color lineColor = Cfg::MUTED_TEXT;
        if (i < 4) {
            lineColor = Cfg::WHITE_TEXT;
        }
        if (i == 8) {
            lineColor = Cfg::GOLD_NEON;
        }
        UI::Text(lines[i], 221, 222 + i * 44, 18, lineColor);
    }
    if (UI::Button({568, 707, 305, 50}, "BACK  /  ENTER", Cfg::CYAN_NEON)) {
        state_ = ScreenState::Menu;
    }
}

// Ve nut tro giup va bat/tat theo level, so luot va trang thai quiz.
void Game::DrawHelpButtons(bool quizModal) {
    // Level 1 an Radar hoan toan. Level 2+ bo sung Radar x3.
    // Chi so nut dang hien; bo qua Radar o Level 1.
    int visibleIndex = 0;
    // Duyet bon phan tu (level, tro giup hoac dap an tuy man hinh).
    for (int i = 0; i < 4; i++) {
        HelpType helpType = static_cast<HelpType>(i);
        if (helpType == HelpType::Radar && level_ < 2) {
            continue;
        }
        // Tham chieu chi doc den tro giup, khong sao chep doi tuong.
        const HelpItem& item = inventory_.Get(helpType);
        Rectangle bounds;
        if (quizModal) {
            bounds = {(float)(218 + visibleIndex * 255), 699, 240, 48};
        } else {
            bounds = {(float)(Cfg::SIDE_X + 24 + (visibleIndex % 2) * 215),
                      (float)(455 + (visibleIndex / 2) * 77), 200, 56};
        }
        // Kiem tra so luot va trang thai truoc khi bat nut.
        bool allowed = HelpAllowed(helpType);
        // Khoa cac nut cua ban do khi dang ve phia sau hop thoai.
        if (!quizModal && state_ != ScreenState::Playing) {
            allowed = false;
        }
        const char* title =
            TextFormat("[%s] %s x%d", GameText::HELP_KEYS[i], item.Name(), item.Charges());
        if (UI::Button(bounds, title, GameText::HELP_COLORS[i], allowed, 17)) {
            UseHelp(helpType);
        }
        visibleIndex = visibleIndex + 1;
    }
}

// Ve me cung, HUD, vat pham, chu giai va nhan click di chuyen.
void Game::DrawPlaying() {
    // Phan 1: tieu de va thong tin level o dau man hinh.
    const int mazeSize = maze_.Size();
    const Color sectorColor = UI::SectorColor(mazeSize);
    // Ve so thu tu, ten man va bon vach the hien tien do.
    DrawRectangleGradientH(40, 12, 1348, 72, {34, 53, 92, 255}, {11, 24, 39, 255});
    DrawRectangle(40, 12, 7, 72, sectorColor);
    UI::CenterText(TextFormat("%02d", level_), 100, 16, 52, sectorColor);
    UI::Text("PHYSICS LABYRINTH   /   ESCAPE PROTOCOL", 165, 18, 16, sectorColor);
    UI::Text(GameText::LEVEL_NAMES[level_ - 1], 162, 36, 38, Cfg::WHITE_TEXT);
    UI::Text(TextFormat("%d x %d   /   SECTOR %d OF 4", mazeSize, mazeSize, level_), 1100, 24, 20);
    for (int stage = 0; stage < 4; ++stage) {
        DrawRectangle(1100 + stage * 66, 60, 58, 5,
                      stage < level_ ? sectorColor : Color{54, 67, 89, 255});
    }
    UI::Panel({40, 97, 848, 703}, sectorColor);
    const char* mapTitle = "SECTOR MAP / SIGNAL ZONES = RANDOM QUIZ";
    if (level_ == 1) {
        mapTitle = "SECTOR MAP / ANSWER ONCE PER ROOM";
    }
    UI::Text(mapTitle, 71, 116, 19, Cfg::MUTED_TEXT);
    UI::Text(TextFormat("START (1,1)  ->  FINISH (%d,%d)  [E]", maze_.Size(), maze_.Size()), 71, 147,
             18, Cfg::GOLD_NEON);
    float exitProgress = 0.0f;
    // Khi dang pha tuong, tinh/ve tien do hieu ung thay vi nhan buoc di moi.
    if (exitBreaking_) {
        exitProgress = exitBreakTime_ / 1.15f;
    }
    // Ve ma tran bang du lieu Maze, toa do Player va EnemyRobot.
    int playerRow = player_.Row();
    int playerCol = player_.Col();
    int robotRow = enemy_.Row();
    int robotCol = enemy_.Col();
    bool showAll = level_ == 1;
    UI::MazeBoard(maze_, warpLeft_ > 0 ? -1 : playerRow, playerCol, robotRow, robotCol, visualTime_, showAll,
                  exitProgress);
    DrawExtras();
    if (warpLeft_ > 0) DrawPortal();
    // Chu giai bo sung trong khoang trong ben trai me cung.
    UI::Text("TILE KEY", 68, 225, 15, Cfg::MUTED_TEXT);
    UI::Text("HEALTH KIT", 68, 255, 15, Cfg::GREEN_NEON);
    UI::Text("CHECKPOINT", 68, 282, 15, Cfg::PURPLE_NEON);
    if (level_ >= 3) {
        UI::Text("A", 68, 308, 17, Cfg::CYAN_NEON);
        UI::Text("<->", 85, 308, 16, Cfg::MUTED_TEXT);
        UI::Text("B", 116, 308, 17, Cfg::PURPLE_NEON);
        UI::Text("PORTAL", 134, 310, 13, Cfg::WHITE_TEXT);
    }
    if (level_ == 4) {
        UI::Text("*  BOSS", 68, 336, 14, Cfg::RED_NEON);
    }
    // Chu giai duong di: minh hoa dung mau cua net trong ma tran.
    UI::Text("NEON TRAIL", 68, 385, 15, Cfg::TRAIL_NEON);
    Vector2 legendStart = {69.0f, 412.0f};
    Vector2 legendEnd = {111.0f, 412.0f};
    DrawLineEx(legendStart, legendEnd, 9.0f, {83, 255, 204, 60});
    DrawLineEx(legendStart, legendEnd, 3.0f, Cfg::TRAIL_NEON);
    UI::Text("WALKED PATH", 68, 421, 15, Cfg::MUTED_TEXT);
    legendStart.y = 451.0f;
    legendEnd.y = 451.0f;
    DrawLineEx(legendStart, legendEnd, 9.0f, {83, 255, 204, 150});
    DrawLineEx(legendStart, legendEnd, 3.0f, Cfg::TRAIL_LATEST);
    DrawCircleLines(90, 451, 5.0f, Cfg::TRAIL_LATEST);
    UI::Text("LATEST STEP", 68, 460, 15, Cfg::MUTED_TEXT);
    UI::Text(">  OPEN DOOR", 68, 505, 14, Cfg::WHITE_TEXT);
    int answeredRooms = 0;
    for (int r = 0; r < mazeSize; ++r) {
        for (int c = 0; c < mazeSize; ++c) {
            if (maze_.At(r, c).HasAnswer()) ++answeredRooms;
        }
    }
    DrawRectangleRounded({67, 560, 116, 75}, .15f, 6, {15, 51, 54, 255});
    DrawRectangle(67, 571, 3, 50, Cfg::TRAIL_NEON);
    UI::Text("ANSWERED", 81, 569, 16, Cfg::TRAIL_NEON);
    UI::Text(TextFormat("%02d", answeredRooms), 80, 587, 34, Cfg::WHITE_TEXT);
    if (!exitBreaking_) {
        UI::Text("S  START", 80, 736, 15, Cfg::GREEN_NEON);
        UI::Text("E  EXIT", 202, 736, 15, Cfg::GOLD_NEON);
        UI::Text("SUPPLY CRATE", 318, 736, 15, Cfg::GOLD_NEON);
        UI::Text("!  TRAP", 475, 736, 15, Cfg::RED_NEON);
        if (level_ >= 2) {
            UI::Text("?  SIGNAL ZONE", 597, 736, 15, Cfg::PURPLE_NEON);
        }
    }
    // Phan 2: HUD ben phai hien mau, diem, thoi gian va vi tri.
    UI::Panel({Cfg::SIDE_X, 97, Cfg::SIDE_W, 285}, sectorColor);
    UI::Text("MISSION STATUS", Cfg::SIDE_X + 26, 118, 25, sectorColor);
    int hp = player_.HP();
    UI::Text(TextFormat("HP     %d / 5", hp), Cfg::SIDE_X + 26, 164, 21);
    // 5 khoi mau, moi khoi tuong ung 1 HP. Duyet for thay vi tinh ti le phuc tap.
    for (int i = 0; i < 5; i++) {
        Rectangle healthCell = {1096.0f + i * 53, 168, 46, 22};
        Color healthColor = {37, 53, 78, 255};
        if (i < hp) {
            healthColor = Cfg::RED_NEON;
        }
        DrawRectangleRounded(healthCell, 0.2f, 5, healthColor);
        DrawRectangleRoundedLinesEx(healthCell, 0.2f, 5, 1.0f, {255, 120, 145, 120});
    }
    DrawRectangleGradientH(942, 200, 420, 58, {78, 54, 42, 255}, {32, 30, 45, 255});
    DrawRectangle(942, 200, 4, 58, Cfg::GOLD_NEON);
    UI::Text("SCORE", 964, 219, 21, Cfg::GOLD_NEON);
    UI::Text(TextFormat("%d", player_.Score()), 1080, 200, 46, Cfg::WHITE_TEXT);
    UI::Text(TextFormat("GOAL: ROOM (%d,%d) -> BREAK WALL", maze_.Size(), maze_.Size()),
             Cfg::SIDE_X + 26, 261, 19, Cfg::GREEN_NEON);
    UI::Text(TextFormat("STEPS %d", player_.Steps()), Cfg::SIDE_X + 26, 301, 19, Cfg::MUTED_TEXT);
    UI::Text(TextFormat("TIME %02d:%02d", (int)elapsed_ / 60, (int)elapsed_ % 60), Cfg::SIDE_X + 248,
             301, 19, Cfg::MUTED_TEXT);
    UI::Text(TextFormat("POS (%d,%d)", player_.Row() + 1, player_.Col() + 1), Cfg::SIDE_X + 26, 338,
             18);
    if (enemy_.Active()) {
        UI::Text("AI HUNTING", Cfg::SIDE_X + 245, 338, 18, Cfg::RED_NEON);
    }
    // Phan 3: danh sach tro giup va so luot con lai.
    UI::Panel({Cfg::SIDE_X, 395, Cfg::SIDE_W, 239}, Cfg::PURPLE_NEON);
    UI::Text("HELP ITEMS  /  POWER UPS", Cfg::SIDE_X + 26, 407, 22, Cfg::PURPLE_NEON);
    DrawHelpButtons(false);
    DrawComboPanel();
    if (shield_) {
        UI::Text("SHIELD READY", Cfg::SIDE_X + 265, 361, 14, Cfg::GREEN_NEON);
    }
    if (maze_.IsExitCell(player_.Row(), player_.Col())) {
        UI::Text("EXIT: PRESS D / RIGHT", Cfg::SIDE_X + 26, 359, 16, Cfg::GOLD_NEON);
    }
    if (bannerTime_ > 0) {
        DrawRectangleRounded({150, 762, 635, 35}, .18f, 8, {10, 28, 49, 237});
        // Banner o rieng ben duoi, khong che luoi me cung.
        UI::CenterText(banner_.c_str(), 469, 770, 15, Cfg::GOLD_NEON);
    }
    // Khi dang pha tuong, tinh/ve tien do hieu ung thay vi nhan buoc di moi.
    if (exitBreaking_) {
        UI::CenterText("BREAKING THE OUTER WALL!", 465, 735, 25, Cfg::GREEN_NEON);
        int cell = UI::CellSize(mazeSize);
        Rectangle board = UI::MazeBounds(mazeSize);
        int edge = static_cast<int>(board.width);
        int boardLeft = static_cast<int>(board.x);
        int boardTop = static_cast<int>(board.y);
        int wallX = boardLeft + maze_.ExitCol() * cell + cell / 2;
        int wallY = boardTop + maze_.ExitRow() * cell + cell / 2;
        if (maze_.ExitDirection() == 1) {
            wallX = boardLeft + edge;
        } else {
            wallY = boardTop + edge;
        }
        for (int i = 0; i < 18; i++) {
            float progress = exitBreakTime_ / 1.15f;
            if (progress > 1.0f) {
                progress = 1.0f;
            }
            // Moi hat bay ra tu tuong; progress tang tu 0 toi 1.
            float particleDistance = 12.0f + i * 3.0f;
            float particleAngle = i * 2.4f;
            float distance = progress * particleDistance;
            float particleX = wallX + std::cos(particleAngle) * distance;
            float particleY = wallY + std::sin(particleAngle) * distance;
            Color particleColor = Cfg::CYAN_NEON;
            if (i % 2 != 0) {
                particleColor = Cfg::GOLD_NEON;
            }
            DrawRectangle(static_cast<int>(particleX), static_cast<int>(particleY), 5, 5,
                          particleColor);
        }
    }
    // Click vao phong lien ke: chi chon neu o duoc ket noi, phai tra loi nhu ban phim.
    if (state_ == ScreenState::Playing && !exitBreaking_ && warpLeft_ <= 0 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        int cell = UI::CellSize(mazeSize);
        Rectangle board = UI::MazeBounds(mazeSize);
        int edge = static_cast<int>(board.width);
        int boardLeft = static_cast<int>(board.x);
        int boardTop = static_cast<int>(board.y);
        Vector2 mouse = UI::MousePosition();
        bool insideBoard = CheckCollisionPointRec(mouse, board);
        if (insideBoard && mouse.x < boardLeft + edge && mouse.y < boardTop + edge) {
            // Tru goc trai tren cua map, chia cho kich thuoc o de tinh chi so hang/cot.
            int nextRow = (int)(mouse.y - boardTop) / cell;
            int nextCol = (int)(mouse.x - boardLeft) / cell;
            // Do lech hang/cot cho biet huong di chuyen.
            int rowChange = nextRow - player_.Row();
            int colChange = nextCol - player_.Col();
            int distance = std::abs(rowChange) + std::abs(colChange);
            // Chi chap nhan 4 o ke canh, khong di cheo hay nhay o.
            if (distance == 1) {
                TryMove(rowChange, colChange);
            }
        } else if (maze_.IsExitCell(player_.Row(), player_.Col())) {
            // Cho phep bam vao mui ten ngoai bien thay vi nhan phim.
            int exitRow = maze_.ExitRow();
            int exitCol = maze_.ExitCol();
            // Tam o E tren man hinh; dung de kiem tra mui ten thoat.
            int exitCenterX = boardLeft + exitCol * cell + cell / 2;
            int exitCenterY = boardTop + exitRow * cell + cell / 2;
            if (maze_.ExitDirection() == 1 && mouse.x >= boardLeft + edge &&
                mouse.x <= boardLeft + edge + 46 && std::abs(mouse.y - exitCenterY) < cell * .46f) {
                TryMove(0, 1);
            }
            if (maze_.ExitDirection() == 2 && mouse.y >= boardTop + edge &&
                mouse.y <= boardTop + edge + 46 && std::abs(mouse.x - exitCenterX) < cell * .46f) {
                TryMove(1, 0);
            }
        }
    }
}

// Ve man choi phia sau popup va phu lop mau toi.
void Game::DrawPlayBehindModal() {
    DrawPlaying();
    DrawRectangle(0, 0, Cfg::WINDOW_W, Cfg::WINDOW_H, {2, 6, 20, 210});
}

// Ve cau hoi, dong ho, dap an, ket qua va xu ly click.
void Game::DrawQuestion() {
    // Tham chieu const: doc Question hien tai, khong tao ban sao moi frame.
    const Question& question = quiz_.Current();
    Color panelColor = Cfg::CYAN_NEON;
    Color titleColor = Cfg::CYAN_NEON;
    const char* title = "PHYSICS SECURITY QUESTION";
    if (mode_ == QuizMode::Boss) {
        panelColor = Cfg::RED_NEON;
        titleColor = Cfg::RED_NEON;
        title = "SECURITY AI / BONUS BOSS";
    }
    if (mode_ == QuizMode::Exit) {
        titleColor = Cfg::GOLD_NEON;
        title = "FINAL QUIZ - BREAK THE OUTER WALL!";
    }
    if (mode_ == QuizMode::Overload) {
        title = "OVERLOAD / HIGH STAKES";
        panelColor = titleColor = Cfg::GOLD_NEON;
    }
    if (mode_ == QuizMode::Emergency) {
        title = "EMERGENCY PROTOCOL";
        panelColor = titleColor = Cfg::RED_NEON;
    }
    UI::Panel({168, 99, 1104, 681}, panelColor, 1);
    UI::CenterText(title, 720, 126, 31, titleColor);
    UI::Text(TextFormat("LEVEL %d   |   TOPIC: %s", level_, question.topic.c_str()), 209, 192, 19,
             Cfg::PURPLE_NEON);
    if (mode_ == QuizMode::Boss) {
        UI::Text(TextFormat("ROUND %d / 3", bossStage_ + 1), 1034, 192, 18, Cfg::GOLD_NEON);
        if (UI::Button({1010, 119, 222, 46}, "LEAVE BOSS   [ESC]", Cfg::GOLD_NEON, true, 17)) {
            LeaveBoss();
            return;
        }
    }
    // Ty le thoi gian con lai / tong thoi gian de ve thanh dem nguoc.
    float remaining = quiz_.Remaining();
    float duration = quiz_.Duration();
    float timeRatio = remaining / duration;
    Color timerColor = Cfg::GOLD_NEON;
    if (remaining <= 5.0f) {
        timerColor = Cfg::RED_NEON;
    }
    UI::StatusBar({208, 231, 1020, 15}, timeRatio, timerColor);
    UI::Text(TextFormat("TIME: %02d SEC", static_cast<int>(std::ceil(remaining))), 1050, 252, 17,
             Cfg::GOLD_NEON);
    if (mode_ == QuizMode::Emergency) {
        UI::Text("LAST CHANCE   /   CORRECT: REVIVE AT CHECKPOINT WITH 2 HP", 215, 254, 17,
                 Cfg::RED_NEON);
    } else if (mode_ == QuizMode::Overload) {
        UI::Text("CORRECT  +60 POINTS     /     MISS  2 HP", 215, 254, 17, Cfg::GOLD_NEON);
    }
    UI::WrapText(question.prompt, 216, 281, 26, 1008, Cfg::WHITE_TEXT, 11);
    // Duyet bon phan tu (level, tro giup hoac dap an tuy man hinh).
    for (int i = 0; i < 4; i++) {
        Rectangle bounds{224.0f + (i % 2) * 509, 402.0f + (i / 2) * 89, 487, 70};
        bool visible = !quiz_.Hidden(i);
        // Mau dap an thay doi theo ket qua cham, khong thay doi noi dung cau hoi.
        Color answerColor = Cfg::CYAN_NEON;
        if (quiz_.Answered() && quiz_.Picked() == i) {
            if (quiz_.Result() == QuizResult::Correct) {
                answerColor = Cfg::GREEN_NEON;
            } else {
                answerColor = Cfg::RED_NEON;
            }
        }
        if (quiz_.Answered() && i == question.correctIndex) {
            answerColor = Cfg::GREEN_NEON;
        }
        const char* label = "-- REMOVED BY 50:50 --";
        if (visible) {
            label = TextFormat("%c. %s", 'A' + i, question.options[i].c_str());
        }
        if (UI::Button(bounds, label, answerColor, visible && !quiz_.Answered(), 19)) {
            quiz_.Answer(i);
        }
        if (quiz_.Answered() && !quiz_.Skipped() &&
            (i == question.correctIndex || i == quiz_.Picked())) {
            DrawRectangleRoundedLinesEx(bounds, .16f, 10, 3, answerColor);
        }
    }
    RecordQuizResult();
    // Sau khi cham: hien ket qua va loi giai, cho tiep tuc.
    if (quiz_.Answered()) {
        DrawRectangleRounded({213, 585, 1015, 101}, .08f, 8, {19, 44, 64, 255});
        bool correct = quiz_.Result() == QuizResult::Correct;
        Color resultColor = correct ? Cfg::GREEN_NEON : Cfg::RED_NEON;
        std::string status;
        if (quiz_.Skipped()) {
            status = mode_ == QuizMode::Boss ? "SKIPPED  /  SAME BOSS ROUND"
                                              : "SKIPPED  /  COMBO RESET";
        } else if (mode_ == QuizMode::Emergency) {
            status = correct ? "RECOVERY APPROVED  /  RETURN WITH 2 HP" : "RECOVERY FAILED";
        } else if (correct) {
            status = "CORRECT  +" + std::to_string(BasePoints()) + " POINTS";
            if (player_.Streak() % Player::COMBO_INTERVAL == 0) {
                status += "   /   COMBO BONUS +" + std::to_string(Player::COMBO_BONUS);
            }
        } else {
            status = quiz_.Picked() < 0 ? "TIME EXPIRED" : "INCORRECT";
            if (shield_) {
                status += "  /  SHIELD ABSORBS HIT";
            } else if (mode_ == QuizMode::Overload) {
                status += "  /  2 HP DAMAGE";
            } else {
                status += "  /  1 HP DAMAGE";
            }
        }
        UI::Text(status.c_str(), 235, 599, 22, resultColor);
        if (!quiz_.Skipped()) {
            UI::Text(TextFormat("Answer: %s", question.options[question.correctIndex].c_str()), 235,
                     628, 18);
        }
        UI::WrapText(question.explanation, 235, 654, 17, 950, Cfg::WHITE_TEXT, 5);
        if (run_.course.custom && !quiz_.Skipped())
            UI::Text(TextFormat("Formula: %s", question.formula.c_str()), 235, 727, 16,
                     Cfg::TRAIL_NEON);
        Rectangle continueButton = {930, 718, 293, 48};
        if (UI::Button(continueButton, "CONTINUE  /  ENTER", resultColor, true, 19)) {
            FinishQuiz();
            return;
        }
    } else {
        if (mode_ == QuizMode::Emergency) {
            Rectangle strip{223, 596, 996, 57};
            DrawRectangleRec(strip, {53, 31, 45, 255});
            DrawRectangle(223, 596, 4, 57, Cfg::RED_NEON);
            // Ky hieu dien tam do di cung tin hieu cuu ho, doc duoc ca khi tat mau.
            const Vector2 signal[] = {{245, 624}, {280, 624}, {288, 616}, {295, 634},
                                      {303, 607}, {311, 624}, {342, 624}};
            for (int i = 1; i < 7; ++i) {
                DrawLineEx(signal[i - 1], signal[i], 2.5f, Cfg::RED_NEON);
            }
            UI::Text(TextFormat("RECOVERY TARGET   /   CHECKPOINT (%d, %d)", checkpointRow_ + 1,
                                checkpointCol_ + 1),
                     365, 614, 20, Cfg::WHITE_TEXT);
            UI::CenterText("Answer with 1 - 4 or click. No power ups during recovery.", 720, 696, 20,
                           Cfg::MUTED_TEXT);
        } else {
            UI::Text("USE POWER UPS OR PRESS 1 / 2 / 3 / 4 TO ANSWER", 287, 654, 18, Cfg::MUTED_TEXT);
            DrawHelpButtons(true);
        }
    }
}

// Hien thong ke khi qua man hoac thang game; nut tiep tuc.
void Game::DrawLevelClear(bool victory) {
    UI::Glow({720.0f, 332.0f}, 360, {55, 222, 252, 56}, {55, 222, 252, 0});
    Color resultColor = Cfg::GREEN_NEON;
    const char* title = "SECTOR CLEARED!";
    const char* subtitle = "OUTER WALL DESTROYED - NEXT SECTOR";
    const char* buttonLabel = "CONTINUE TO NEXT LEVEL";
    const char* controlLabel = "ENTER: NEXT LEVEL   /   M: MENU";
    if (victory) {
        resultColor = Cfg::GOLD_NEON;
        title = "MISSION ACCOMPLISHED!";
        subtitle = "YOU BROKE THE OUTER WALL AND ESCAPED!";
        buttonLabel = "BACK TO MAIN MENU";
        controlLabel = "ENTER: MENU   /   R: NEW RUN";
    }
    if (practice_) {
        title = racing_ ? "GHOST RUN COMPLETE" : "CHALLENGE COMPLETE";
        subtitle = !racing_ && !run_.course.custom ? "PORTAL DEMO   /   LEVEL 3"
                                                  : "TRAINING   /   PERSONAL BEST UNCHANGED";
        controlLabel = "ENTER: MENU   /   R: RETRY";
    }
    // Bang tong ket: diem, so cau dung/sai va so buoc da di.
    UI::Panel({279, 141, 882, 591}, resultColor, 1);
    UI::CenterText(title, 720, 201, 51, resultColor);
    UI::CenterText(subtitle, 720, 274, 23, Cfg::MUTED_TEXT);
    if (racing_) {
        // Mot ban ghi dung giua chung chi la moc tham chieu, khong tinh la chien thang.
        bool finished = ghost_.Finished();
        UI::CenterText(
            TextFormat("YOU   %.1f s      /      GHOST   %.1f s", raceClock_, ghost_.Duration()), 720,
            324, 27, Cfg::GOLD_NEON);
        const char* result = !finished                        ? "Ghost did not finish this sector"
                             : raceClock_ < ghost_.Duration() ? "You beat the ghost!"
                             : raceClock_ > ghost_.Duration() ? "Ghost finished first"
                                                              : "Tied";
        UI::CenterText(result, 720, 365, 20, Cfg::TRAIL_NEON);
    } else
        UI::CenterText("*   *   *", 720, 320, 50, Cfg::GOLD_NEON);
    UI::CenterText(TextFormat("TOTAL SCORE: %d", player_.Score()), 720, 416, 32, Cfg::CYAN_NEON);
    UI::CenterText(TextFormat("CORRECT %d   |   WRONG %d   |   STEPS %d", player_.Correct(),
                              player_.Wrong(), player_.Steps()),
                   720, 477, 21);
    UI::CenterText(TextFormat("ELAPSED: %02d:%02d", (int)elapsed_ / 60, (int)elapsed_ % 60), 720, 514,
                   22, Cfg::MUTED_TEXT);
    UI::CenterText(TextFormat("BEST COMBO  %d     /     [N]  REVIEW NOTEBOOK", player_.BestStreak()),
                   720, 552, 18, Cfg::TRAIL_NEON);
    if (UI::Button({444, 588, 553, 63}, buttonLabel, Cfg::GREEN_NEON)) {
        if (victory) {
            state_ = ScreenState::Menu;
        } else {
            LoadLevel(level_ + 1);
        }
    }
    const char* replayLabel = victory ? "REPLAY   /   RACE GHOST   [P]" : "WATCH THIS SECTOR   [P]";
    if (UI::Button({495, 750, 450, 54}, replayLabel, Cfg::PURPLE_NEON, true, 19))
        OpenReplay();
    UI::CenterText(controlLabel, 720, 685, 17, Cfg::MUTED_TEXT);
}

// Hien diem khi het HP va nut choi lai.
void Game::DrawGameOver() {
    UI::Panel({306, 180, 830, 502}, Cfg::RED_NEON);
    UI::CenterText("MISSION FAILED", 720, 237, 55, Cfg::RED_NEON);
    UI::CenterText("YOUR HP REACHED ZERO", 720, 328, 24, Cfg::MUTED_TEXT);
    UI::CenterText(TextFormat("TOTAL SCORE: %d", player_.Score()), 720, 420, 32, Cfg::GOLD_NEON);
    UI::CenterText(TextFormat("BEST COMBO  %d     /     [N]  REVIEW NOTEBOOK", player_.BestStreak()),
                   720, 477, 18, Cfg::TRAIL_NEON);
    if (UI::Button({495, 714, 450, 54}, "REPLAY   /   RACE GHOST   [P]", Cfg::PURPLE_NEON, true, 19))
        OpenReplay();
    if (UI::Button({420, 530, 600, 64}, practice_ ? "RETRY CHALLENGE" : "RETRY FROM LEVEL 1",
                   Cfg::CYAN_NEON)) {
        Retry();
    }
    UI::CenterText("R: RETRY  /  ENTER: MENU", 720, 636, 18);
}

// Hieu ung chi ve tren ban do. Cac o nam duoi vet sang khong tinh la da di.
void Game::DrawPortal() const {
    using namespace Cfg;
    int cell = UI::CellSize(maze_.Size());
    Rectangle board = UI::MazeBounds(maze_.Size());
    auto center = [&](int r, int c) {
        return Vector2{board.x + (c + .5f) * cell, board.y + (r + .5f) * cell};
    };
    Vector2 a = center(entryRow_, entryCol_), b = center(player_.Row(), player_.Col());
    char from = maze_.PortalLabel(entryRow_, entryCol_);
    char to = maze_.PortalLabel(player_.Row(), player_.Col());
    Color start = from == 'A' ? CYAN_NEON : PURPLE_NEON;
    Color end = to == 'A' ? CYAN_NEON : PURPLE_NEON;
    float t = 1 - warpLeft_ / warpDuration;
    // Lam toi nen de thay ro hai dau cong tren ca ban do da mo het.
    DrawRectangleRec(board, Fade(BLACK, .48f * sinf(t * PI)));
    auto gate = [&](Vector2 p, char label, Color tint, float phase) {
        float wave = 1 - phase;
        float r = cell * (.41f + .35f * wave);
        UI::Glow(p, cell * 1.5f, Fade(tint, .65f), Fade(tint, 0));
        DrawRing(p, r - 2, r, 0, 360, 60, Fade(tint, phase));
        for (int k = 0; k < 28; ++k) {
            float angle = phase * 6 + k * 2.4f;
            float radius = cell * (.4f + wave * (.45f + k % 6 * .1f));
            Vector2 point{p.x + radius * cosf(angle), p.y + radius * sinf(angle)};
            DrawCircleV(point, k % 3 == 0 ? 2.7f : 1.6f, Fade(tint, .4f + .6f * phase));
        }
        DrawCircleV(p, cell * .37f, BG);
        DrawRing(p, cell * .32f, cell * .38f, 0, 360, 48, tint);
        UI::CenterText(TextFormat("%c", label), int(p.x), int(p.y) - 12, 24, WHITE);
    };
    // Diem dieu khien keo duong cong ve phia trong de khong cat qua bang diem.
    Vector2 mid{(a.x + b.x) * .5f, (a.y + b.y) * .5f};
    float sx = mid.x < board.x + board.width/2 ? 1.f : -1.f;
    float sy = mid.y < board.y + board.height/2 ? 1.f : -1.f;
    auto point = [&](float u) {
        float bend = u * (1 - u) * .68f;
        return Vector2{a.x + (b.x - a.x)*u + sx * std::abs(b.y-a.y)*bend,
                       a.y + (b.y - a.y)*u + sy * std::abs(b.x-a.x)*bend};
    };
    float u = std::clamp((t - .18f) / .64f, 0.f, 1.f);
    u = u*u*(3-2*u);
    for (int i=1; i<=72; ++i) {
        float v = i/72.f;
        Vector2 p = point(v-1/72.f), q = point(v);
        Color c = v < .5f ? start : end;
        float glow = std::max(0.f, 1 - std::abs(v-u)*3);
        DrawLineEx(p,q,13,Fade(c, .09f + .2f*glow));
        DrawLineEx(p,q,4,Fade(c, v<=u ? .94f : .34f));
        DrawLineEx(p,q,2,Fade(WHITE, glow));
    }
    gate(a,from,start,1-t);
    gate(b,to,end,t);
    Vector2 bot = point(u);
    UI::Glow(bot, cell, Fade(CYAN_NEON,.48f), Fade(CYAN_NEON,0));
    int size = int(cell * (.72f + .34f * sinf(PI*t) - .38f * sinf(2*PI*t)*sinf(2*PI*t)));
    UI::TinyRobot(int(bot.x),int(bot.y),size, u < .5f ? start : end, visualTime_);
    // Tieu de thay the vung mo ta ban do, khong che cac o khi cong nam sat mep.
    DrawRectangle(60,108,808,61,{10,23,44,255});
    UI::Text("TELEPORTING",83,123,29,WHITE);
    UI::Text(TextFormat("PORTAL %c",from),370,123,28,start);
    UI::Text(">>>",563,123,28,GOLD_NEON);
    UI::Text(TextFormat("PORTAL %c",to),671,123,28,end);
}
