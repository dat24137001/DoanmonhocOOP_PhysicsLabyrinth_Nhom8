// 11 ca C++ trong Phu luc D. Ca TC-PR-06 dung test_practice.gd.
// Chi chay trong thu muc tam vi game tao file luu va ban ghi Ghost.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include "Game.h"
#include "Renderer.h"
#include "rlgl.h"
#include <EGL/egl.h>
#include <cassert>
#include <cstdio>
#include <iostream>
extern "C" void LoadFontDefault();
extern "C" void UnloadFontDefault();
static Vector2 pos;
static int key = -1;
static bool click = false;
Vector2 GetMousePosition() { return pos; }
bool IsKeyPressed(int k) { return k == key; }
float GetFrameTime() { return .016f; }
bool IsMouseButtonPressed(int button) { return click && button == MOUSE_BUTTON_LEFT; }
bool IsMouseButtonDown(int button) { return false; }
static void render(Game &g, int x = -1, int y = -1, const char *file = nullptr, int w = 1440,
                   int h = 860) {
    const Rectangle a = UI::FitCanvas(w, h);
    pos = {a.x + x * a.width / 1440, a.y + y * a.height / 860};
    click = (x >= 0 && file == nullptr);
    UI::UpdateMouse(a);
    rlClearColor(3, 6, 12, 255);
    rlClearScreenBuffers();
    g.Draw();
    rlDrawRenderBatchActive();
    if (file) {
        auto *pixels = rlReadScreenPixels(1440, 860);
        Image im = {pixels, 1440, 860, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
        assert(ExportImage(im, file));
        UnloadImage(im);
    }
    click = false;
}
void press(Game &g, int k) {
    key = k;
    g.Update();
    key = -1;
}
#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
using namespace std;
using State = ScreenState;
using P = pair<int, int>;
struct ProtocolTest {
    static string walls(const Maze &m) {
        string out;
        for (int r = 0; r < m.Size(); ++r)
            for (int c = 0; c < m.Size(); ++c)
                for (bool v : m.At(r, c).wall)
                    out += v ? '1' : '0';
        return out;
    }
    static P first(Game &g) {
        return g.maze_.ShortestPath(0, 0, g.maze_.ExitRow(), g.maze_.ExitCol()).at(1);
    }
    static unsigned hit(int lv, bool want) {
        for (unsigned s = 0; s < 10000; ++s) {
            EncounterManager e;
            e.Configure(lv, s);
            if (e.ShouldAsk(true) && e.ShouldAsk(true) == want)
                return s;
        }
        abort();
    }
    static void grade(Game &g, bool right) {
        assert(g.state_ == State::Question && !g.quiz_.Answered());
        int a = g.quiz_.Current().correctIndex;
        press(g, KEY_ONE + ((a + !right) % 4));
        assert(g.quiz_.Answered());
        press(g, KEY_ENTER);
    }
    static void normal(Game &g) {
        if (g.state_ == State::RiskChoice)
            press(g, KEY_ONE);
        assert(g.state_ == State::Question && g.mode_ == QuizMode::Step);
    }
    static int answers(Game &g) {
        int n = 0;
        for (int r = 0; r < g.maze_.Size(); ++r)
            for (int c = 0; c < g.maze_.Size(); ++c)
                n += g.maze_.At(r, c).HasAnswer();
        return n;
    }
    // Dung seed de buoc man 2 chay ca hai nhanh hoi lai va di thang.
    static void timeout() {
        for (int l : {1, 2})
            for (bool again : {true, false}) {
                if (l == 1 && !again)
                    continue;
                Game g;
                g.StartNewRun(l);
                auto [r, c] = first(g);
                auto &t = g.maze_.At(r, c);
                delete t.event;
                t.event = nullptr;
                t.encounterZone = true;
                g.encounters_.Configure(l, hit(l, again));
                int k = r ? KEY_S : KEY_D;
                press(g, k);
                normal(g);
                int count = answers(g);
                for (int n = 0; n < 2200 && !g.quiz_.Answered(); ++n)
                    press(g, -1);
                assert(g.quiz_.Answered() && g.quiz_.Picked() < 0 && g.quiz_.Remaining() == 0);
                press(g, KEY_ENTER);
                assert(g.player_.HP() == 4 && g.player_.Steps() == 0 && t.IsNewForQuiz() &&
                       answers(g) == count);
                press(g, k);
                if (again) {
                    normal(g);
                    assert(g.player_.Steps() == 0);
                } else
                    assert(g.state_ == State::Playing && t.visited && g.player_.Steps() == 1);
                assert(answers(g) == count);
            }
        cout << "TC-MZ-06 PASS timeout: answered=0; L1 repeat, L2 repeat + direct move" << endl;
    }
    // Dat robot ngay tai E roi bam dung toa do chu GO, hoac gui phim.
    static void exitCheck() {
        int total = 0;
        for (int l = 1; l <= 4; l++)
            for (int how : {KEY_D, KEY_RIGHT, KEY_NULL}) {
                Game g;
                g.StartNewRun(l);
                auto &m = g.maze_;
                g.player_.SetPosition(m.ExitRow(), m.ExitCol());
                auto b = UI::MazeBounds(m.Size());
                int cell = UI::CellSize(m.Size());
                int x = b.x + b.width + 22, y = b.y + (m.Size() - 1) * cell + cell / 2;
                for (bool right : {false, true}) {
                    if (how)
                        press(g, how);
                    else
                        render(g, x, y - 27);
                    assert(g.state_ == State::Question && g.mode_ == QuizMode::Exit);
                    grade(g, right);
                    assert(g.state_ == State::Playing &&
                           m.IsExitCell(g.player_.Row(), g.player_.Col()));
                    assert(g.exitBreaking_ == right && m.ExitBroken() == right);
                    assert(g.player_.Score() == (right ? 120 : 0) && g.player_.HP() == 4);
                    total++;
                }
            }
        cout << "TC-MZ-09 PASS " << total
             << " answers via D, Right, GO; wrong: E, 4HP; right: exit +120 before sector bonus"
             << endl;
    }
    static int skip(Game &g) { return g.inventory_.Get(HelpType::Skip).Charges(); }
    static void boss() {
        Game m;
        m.StartNewRun(1);
        auto [r, c] = first(m);
        auto &cell = m.maze_.At(r, c);
        delete cell.event;
        cell.event = nullptr;
        m.player_.RecordAnswer(true);
        int n = skip(m);
        press(m, r ? KEY_S : KEY_D);
        normal(m);
        press(m, KEY_X);
        press(m, KEY_ENTER);
        assert(skip(m) == n - 1 && m.player_.Steps() == 1 && m.player_.Streak() == 0 &&
               cell.visited && m.player_.Score() == 0);
        for (bool shield : {false, true}) {
            Game g;
            g.StartNewRun(4);
            auto pos = g.maze_.BossPosition();
            g.player_.SetPosition(pos.first, pos.second);
            if (shield)
                press(g, KEY_B);
            press(g, KEY_E);
            assert(g.mode_ == QuizMode::Boss);
            grade(g, true);
            assert(g.bossStage_ == 1 && g.player_.Streak() == 1);
            string q = g.quiz_.Current().prompt;
            int score = g.player_.Score();
            n = skip(g);
            press(g, KEY_X);
            press(g, KEY_ENTER);
            assert(g.bossStage_ == 1 && g.player_.Streak() == 0 && g.player_.Score() == score &&
                   skip(g) == n - 1 && g.quiz_.Current().prompt != q);
            grade(g, false);
            assert(g.bossStage_ == 0 && g.player_.HP() == (shield ? 5 : 4) && !g.shield_ &&
                   !g.bossCleared_);
            press(g, KEY_ESCAPE);
            assert(g.state_ == State::Playing && !g.bossCleared_);
        }
        cout << "TC-IT-05 PASS Skip: normal +1 step, Boss changed question and kept round; both -1 "
                "Skip, streak=0"
             << endl;
        cout << "TC-L4-08 PASS round 1 correct, skip, wrong, Esc; 4 HP or shield consumed with 5 "
                "HP; back in maze"
             << endl;
    }
    static void portal() {
        Game g;
        press(g, KEY_T);
        auto &m = g.maze_;
        auto layout = walls(m);
        P B = m.OtherPortal(0, 1);
        auto [r, c] = B;
        auto [y, x] = m.ShortestPath(r, c, 0, 0).at(1);
        assert(m.PortalLabel(0, 1) == 'A' && m.PortalLabel(r, c) == 'B');
        g.TryMove(0, 1);
        g.UpdatePortal(2);
        m.Paint(y, x, 0);
        g.TryMove(y - r, x - c);
        g.TryMove(r - y, c - x);
        g.UpdatePortal(2);
        g.TryMove(0, -1);
        assert(g.successMoves_ == 4 && g.player_.Row() == 0 && g.player_.Col() == 0);
        g.TryMove(0, 1);
        assert(g.warpLeft_ > 0);
        g.UpdatePortal(2);
        assert(g.player_.Steps() == 5 && g.successMoves_ == 5 && g.player_.Row() == r &&
               g.player_.Col() == c);
        assert(m.OtherPortal(0, 1) == B && m.OtherPortal(r, c) == P(0, 1) && layout == walls(m) &&
               m.CanEscape(r, c));
        cout << "TC-PT-06 PASS step 5 A->B, +1 step, both portals and all walls fixed" << endl;
    }
    // Tach rieng Hunter khi kiem tra tuong, bat lai khi thu buoc thu tu.
    static void fixed() {
        for (int l : {3, 4}) {
            Game g;
            g.StartNewRun(l);
            g.enemy_.Reset(g.maze_, false);
            auto &m = g.maze_;
            auto w = walls(m);
            auto [r, c] = first(g);
            auto &t = m.At(r, c);
            delete t.event;
            t.event = nullptr;
            t.visited = true;
            for (int i = 1; i <= 25; ++i) {
                press(g, i % 2 ? (r ? KEY_S : KEY_D) : (r ? KEY_W : KEY_A));
                assert(g.successMoves_ == i && walls(m) == w);
                assert(m.CanMove(0, 0, r, c) && m.CanMove(r, c, 0, 0));
                assert(m.HasTrail(0, 0, r ? 2 : 1) && m.HasTrail(r, c, r ? 0 : 3));
                if (i % 5 == 0)
                    assert(m.CanEscape(g.player_.Row(), g.player_.Col()));
            }
        }
        cout << "TC-L4-01 PASS 25 moves each L3+L4; 10 checkpoints with route to E, walls unchanged"
             << endl;
        cout << "TC-L4-02 PASS corridor bidirectional incl steps 4-6 with both trail flags" << endl;
        Game g;
        g.StartNewRun(4);
        auto &m = g.maze_;
        auto path = m.ShortestPath(0, 0, m.ExitRow(), m.ExitCol());
        for (int i = 1; i <= 4; ++i) {
            auto [r, c] = path[i];
            auto &t = m.At(r, c);
            delete t.event;
            t.event = nullptr;
            t.encounterZone = i == 4;
            if (i == 4)
                g.encounters_.Configure(4, hit(4, true));
            g.TryMove(r - g.player_.Row(), c - g.player_.Col());
        }
        assert(g.player_.Steps() == 3 && g.enemy_.Active());
        P enemy{g.enemy_.Row(), g.enemy_.Col()};
        normal(g);
        grade(g, false);
        assert(g.successMoves_ == 3 && g.player_.Steps() == 3 &&
               P(g.enemy_.Row(), g.enemy_.Col()) == enemy);
        assert(g.player_.HP() == 4);
        cout << "TC-L4-03 PASS 3 steps, failed next quiz, Hunter stayed in place" << endl;
    }
    static void creator() {
        Game g;
        press(g, KEY_C);
        assert(g.state_ == State::Creator);
        for (int k : {-1, 1, -1})
            for (int i = 0; i < 18; ++i) {
                int t = g.draft_.seconds;
                render(g, k < 0 ? 960 : 1310, 540);
                assert(g.draft_.seconds == clamp(t + 5 * k, 10, 90));
            }
        assert(g.draft_.seconds == 10);
        for (int l = 1; l <= 4; ++l) {
            g.GenerateDraft(l);
            g.state_ = State::Creator;
            render(g, 1140, 479);
            for (int i = 0; i < 30 && g.draft_.topic != "ALL"; ++i)
                render(g, 1140, 479);
            assert(g.draft_.topic == "ALL");
            auto pool = g.draft_.Deck(g.bank_);
            render(g, 1140, 765);
            assert(g.practice_ && g.state_ == State::Playing &&
                   g.QuestionSeconds(QuizMode::Step) == 10);
            for (int i = 0; i < 5; ++i) {
                auto prompt = g.deck_.front().prompt;
                press(g, KEY_R);
                assert(g.deck_.size() == pool.size() && prompt != g.deck_.front().prompt);
                for (auto &q : g.deck_)
                    assert(q.difficulty <= l);
            }
        }
        press(g, KEY_ESCAPE);
        press(g, KEY_M);
        press(g, KEY_T);
        g.BeginQuiz(QuizMode::Step);
        assert(!g.run_.course.custom && g.level_ == 3 && g.quiz_.Duration() == 24);
        cout << "TC-CR-06 PASS 54 +/- clicks clamped to 10..90; ALL on 4 levels x 5 retries, "
                "portal 24s"
             << endl;
    }
    static array<int, 5> inv(Game &g) {
        return {g.player_.Score(), skip(g), g.inventory_.Get(HelpType::Fifty).Charges(),
                g.inventory_.Get(HelpType::Shield).Charges(),
                g.inventory_.Get(HelpType::Radar).Charges()};
    }
    static void watch() {
        Game g;
        g.StartNewRun(1);
        g.player_.AddScore(77);
        g.inventory_.Grant(HelpType::Skip);
        auto before = inv(g);
        press(g, KEY_ESCAPE);
        render(g, 700, 545);
        assert(g.state_ == State::Playback && g.fromReplay_ == State::Paused);
        render(g, 1147, 681);
        assert(g.state_ == State::Playback && !g.racing_);
        press(g, KEY_ESCAPE);
        assert(g.state_ == State::Paused && before == inv(g));
        press(g, KEY_ENTER);
        g.CompleteLevel();
        auto after = inv(g);
        assert(after[0] == 277);
        press(g, KEY_P);
        assert(g.state_ == State::Playback);
        g.StartPractice(g.saved_.course, true);
        assert(g.state_ == State::Playback && !g.racing_);
        render(g, 1147, 681);
        assert(g.state_ == State::LevelClear && after == inv(g) && !g.racing_);
        press(g, KEY_ENTER);
        assert(g.level_ == 2 && g.player_.Score() == 277 && skip(g) == before[1]);
        cout << "TC-CR-11 PASS Watch This Run and P: ghost inactive, score + inventory preserved, "
                "L2 opened"
             << endl;
    }
    static string file() {
        ifstream f("last_run.plr", ios::binary);
        return string(istreambuf_iterator<char>(f), {});
    }
    // Gan moc thoi gian de co the thu truong hop bang nhau. Doc lai tep sau moi luot.
    static void race() {
        Game g;
        g.StartNewRun(1);
        g.raceClock_ = 38;
        g.CompleteLevel();
        string old = file();
        auto map = g.saved_.course.layout;
        assert(!old.empty());
        auto check = [&](int n) {
            Replay r;
            assert(r.Load("last_run.plr", g.bank_) && r.Finished() && r.Duration() == n &&
                   r.course.layout == map && g.saved_.Duration() == n);
        };
        check(38);
        press(g, KEY_M);
        press(g, KEY_P);
        render(g, 1147, 681);
        assert(g.racing_ && g.run_.course.layout == map);
        g.raceClock_ = 1;
        press(g, KEY_ESCAPE);
        press(g, KEY_M);
        assert(g.state_ == State::Menu && file() == old);
        check(38);
        for (int t : {45, 38, 30, 34}) {
            press(g, KEY_P);
            render(g, 1147, 681);
            assert(g.racing_ && g.run_.course.layout == map);
            g.raceClock_ = t;
            g.player_.AddScore(45);
            g.CompleteLevel();
            check(t >= 38 ? 38 : 30);
            if (t == 30) {
                assert(file() != old);
                old = file();
            } else
                assert(file() == old);
            press(g, KEY_M);
        }
        cout << "TC-CR-13 PASS saved 38s, quit/45/38 unchanged, 30 replaces, 34 unchanged. Re-read "
                "last_run.plr each time"
             << endl;
    }
    static void run() {
        timeout();
        exitCheck();
        boss();
        portal();
        fixed();
        creator();
        watch();
        race();
    }
};
int main() {
    if (std::filesystem::exists("last_run.plr") ||
        std::filesystem::exists("physics_labyrinth_save.txt") ||
        std::filesystem::exists("physics_notebook.tsv")) {
        std::cerr << "Use an empty temporary working directory." << std::endl;
        return 2;
    }
    auto d = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    assert(eglInitialize(d, nullptr, nullptr));
    assert(eglBindAPI(EGL_OPENGL_API));
    const int cfg[] = {EGL_SURFACE_TYPE,
                       EGL_PBUFFER_BIT,
                       EGL_RENDERABLE_TYPE,
                       EGL_OPENGL_BIT,
                       EGL_RED_SIZE,
                       8,
                       EGL_BLUE_SIZE,
                       8,
                       EGL_GREEN_SIZE,
                       8,
                       EGL_NONE};
    EGLConfig c;
    int n = 0;
    assert(eglChooseConfig(d, cfg, &c, 1, &n) && n);
    const int attr[] = {EGL_WIDTH, 1440, EGL_HEIGHT, 860, EGL_NONE};
    auto s = eglCreatePbufferSurface(d, c, attr);
    auto ctx = eglCreateContext(d, c, EGL_NO_CONTEXT, nullptr);
    assert(eglMakeCurrent(d, s, s, ctx));
    rlLoadExtensions((void *)eglGetProcAddress);
    rlglInit(1440, 860);
    rlViewport(0, 0, 1440, 860);
    rlMatrixMode(RL_PROJECTION);
    rlLoadIdentity();
    rlOrtho(0, 1440, 860, 0, -1, 1);
    rlMatrixMode(RL_MODELVIEW);
    rlLoadIdentity();
    SetShapesTexture({rlGetTextureIdDefault(), 1, 1, 1, 7}, {0, 0, 1, 1});
    LoadFontDefault();
    UI::LoadFonts();
    ProtocolTest::run();
    UI::UnloadFonts();
    UnloadFontDefault();
    rlglClose();
}
