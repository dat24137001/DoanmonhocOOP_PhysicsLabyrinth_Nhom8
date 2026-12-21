// Kiem thu cac luat giao nhau. Du lieu luu nam trong mot thu muc tam rieng.
#include "Game.h"
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <filesystem>
#include <fstream>
#include <random>
#include <stdexcept>
#include <iostream>
#include <sstream>

using namespace std;

// Chi so sanh tuong. Vet di, tam nhin, vat pham va vi tri robot van duoc thay doi.
static string WallLayout(const Maze& maze) {
    string layout;
    for (int r = 0; r < maze.Size(); ++r) {
        for (int c = 0; c < maze.Size(); ++c) {
            for (bool wall : maze.At(r, c).wall) layout += wall ? '1' : '0';
        }
    }
    return layout;
}

struct ProtocolTest {
    // Di qua lai 25 buoc de kiem tra ca cac moc 5, 10, 15, 20 va 25.
    static void CheckFixedWalls(int level) {
        Game g;
        g.StartNewRun(level);
        // Tach anh huong cua Hunter, cau hoi va vat pham khoi phep thu nay.
        g.enemy_.Reset(g.maze_, false);
        auto [r, c] = g.maze_.ShortestPath(0, 0, g.maze_.ExitRow(), g.maze_.ExitCol()).at(1);
        auto& cell = g.maze_.At(r, c);
        delete cell.event;
        cell.event = nullptr;
        cell.visited = true;
        const auto initial = WallLayout(g.maze_);
        for (int step = 1; step <= 25; ++step) {
            int direction = (step % 2 == 1) ? 1 : -1;
            g.TryMove(direction * r, direction * c);
            assert(g.successMoves_ == step);
            assert(WallLayout(g.maze_) == initial);
            assert(g.maze_.HasTrail(0, 0, r ? 2 : 1));
        }
    }

    // Di qua cung luong cham va hoan tat cau hoi nhu khi bam dap an trong game.
    static void Grade(Game& g, bool correct) {
        int answer = g.quiz_.Current().correctIndex;
        if (!correct) {
            answer = (answer + 1) % 4;
        }
        g.quiz_.Answer(answer);
        g.RecordQuizResult();
        g.FinishQuiz();
    }

    // Thu ca tra loi dung va sai, roi di lui va quay vao cung toa do.
    static void Revisit(int level, bool correct) {
        Game g;
        g.StartNewRun();
        g.LoadLevel(level);
        auto [r, c] = g.maze_.ShortestPath(0, 0, g.maze_.ExitRow(), g.maze_.ExitCol()).at(1);
        MazeCell& tile = g.maze_.At(r, c);
        delete tile.event;
        tile.event = nullptr;
        tile.encounterZone = true;
        g.StartStepQuiz(r, c);
        g.BeginQuiz(QuizMode::Overload);
        g.quiz_.Update(g.quiz_.Duration() + 1);
        g.FinishQuiz();
        assert(!tile.visited && !tile.HasAnswer() && tile.encounterZone);
        g.StartStepQuiz(r, c);
        g.BeginQuiz(QuizMode::Step);
        Grade(g, correct);
        assert(tile.HasAnswer() && !tile.encounterZone);
        if (!correct) {
            assert(!tile.visited && g.player_.Row() == 0 && g.player_.Col() == 0);
            g.TryMove(r, c);
        }
        assert(g.state_ == ScreenState::Playing && g.player_.Row() == r && g.player_.Col() == c);
        const int asked = g.stepQuizCount_;
        const int score = g.player_.Score();
        const int combo = g.player_.Streak();
        g.TryMove(-r, -c);
        assert(g.player_.Row() == 0 && g.player_.Col() == 0);
        g.TryMove(r, c);
        assert(g.state_ == ScreenState::Playing && g.stepQuizCount_ == asked);
        assert(g.player_.Row() == r && g.player_.Col() == c);
        assert(g.player_.Score() == score && g.player_.Streak() == combo);
        g.LoadLevel(level);
        assert(!g.maze_.At(r, c).HasAnswer());
    }

    // Chon hat giong sao cho lan dau khong gap cau hoi, lan ke tiep chac chan gap.
    // Nho vay, neu tu level 2 den 4 gieo lai khi quay ve, kiem thu se phat hien.
    static unsigned int MissThenHitSeed(int level) {
        EncounterManager encounters;
        for (unsigned int seed = 0; seed < 1000; ++seed) {
            encounters.Configure(level, seed);
            if (!encounters.ShouldAsk(true) && encounters.ShouldAsk(true)) {
                return seed;
            }
        }
        throw std::logic_error("No suitable seed found");
    }

    // O da buoc vao bang Skip hoac khong gap cau hoi van phai duoc ghi nho.
    static void ReturnWithoutAnswer(int level, bool useSkip) {
        Game g;
        g.StartNewRun(level);
        auto [r, c] = g.maze_.ShortestPath(0, 0, g.maze_.ExitRow(), g.maze_.ExitCol()).at(1);
        MazeCell& room = g.maze_.At(r, c);
        delete room.event;
        room.event = nullptr;
        room.encounterZone = true;
        assert(!room.visited && !room.HasAnswer());

        if (useSkip) {
            g.StartStepQuiz(r, c);
            g.BeginQuiz(QuizMode::Step);
            g.UseHelp(HelpType::Skip);
            g.FinishQuiz();
            // Lan gieo tiep theo se hoi neu o cu bi nhan nham la o moi.
            if (level > 1) {
                g.encounters_.Configure(level, MissThenHitSeed(level));
                assert(!g.encounters_.ShouldAsk(true));
            }
        } else {
            g.encounters_.Configure(level, MissThenHitSeed(level));
            g.TryMove(r, c);
            assert(g.stepQuizCount_ == 0);
        }
        assert(room.visited && !room.HasAnswer());
        assert(g.player_.Row() == r && g.player_.Col() == c);
        int asked = g.stepQuizCount_;
        g.TryMove(-r, -c);
        assert(g.player_.Row() == 0 && g.player_.Col() == 0);
        g.TryMove(r, c);
        assert(g.player_.Row() == r && g.player_.Col() == c);
        assert(g.state_ == ScreenState::Playing && g.stepQuizCount_ == asked);
        g.LoadLevel(level);
        assert(!g.maze_.At(r, c).visited && !g.maze_.At(r, c).HasAnswer());
    }

    // Di vao cong that tren ban do va kiem tra ca hai dau deu duoc ghi la da den.
    // Di tu A sang B, ra khoi B, roi vao lai. Moi cong chi tinh mot buoc.
    static void CheckPortalDemo() {
        Game g;
        g.PortalDemo();
        const auto initialWalls = WallLayout(g.maze_);
        assert(g.practice_ && g.level_ == 3 && g.maze_.PortalLabel(0,1) == 'A');
        auto [r,c] = g.maze_.OtherPortal(0,1);
        assert(g.maze_.PortalLabel(r,c) == 'B');
        g.TryMove(0,1);
        assert(g.warpLeft_ > 0 && g.player_.Steps() == 1);
        assert(!g.HelpAllowed(HelpType::Shield) && !g.HelpAllowed(HelpType::Radar));
        auto [y,x] = g.maze_.ShortestPath(r,c,0,0).at(1);
        g.TryMove(y-r,x-c);
        assert(g.player_.Steps() == 1);
        g.UpdatePortal(3);
        assert(g.banner_.find("ARRIVED AT PORTAL B") != string::npos);
        g.maze_.Paint(y,x,0);
        g.TryMove(y-r,x-c);
        g.TryMove(r-y,c-x);
        assert(g.banner_.find("B -> A") != string::npos);
        assert(g.player_.Row() == 0 && g.player_.Col() == 1 && g.player_.Steps() == 3);
        g.UpdatePortal(3);
        assert(g.warpLeft_ == 0 && g.stepQuizCount_ == 0);
        g.TryMove(0,-1);
        g.TryMove(0,1);
        assert(g.successMoves_ == 5 && g.warpLeft_ > 0);
        g.UpdatePortal(2);
        assert(WallLayout(g.maze_) == initialWalls);
        assert(g.maze_.CanEscape(r,c));
        auto n = g.run_.log.size();
        g.UpdatePortal(2);
        assert(n == g.run_.log.size());
        g.StartNewRun(1);
        assert(g.warpLeft_ == 0 && !g.maze_.PortalLabel(0,1));
    }

    static void CheckPortalVisit(int level) {
        Game g;
        g.StartNewRun(level);
        for (int row = 0; row < g.maze_.Size(); ++row) {
            for (int col = 0; col < g.maze_.Size(); ++col) {
                const auto* event = g.maze_.At(row, col).event;
                if (!event || event->Kind() != TileKind::Portal) continue;
                auto adjacent = g.maze_.ShortestPath(row, col, 0, 0).at(1);
                auto target = g.maze_.OtherPortal(row, col);
                Maze copy;
                bool ok = copy.Restore(level, g.maze_.Snapshot(), true);
                assert(ok && copy.PortalLabel(row,col) == 'A');
                assert(g.maze_.PortalLabel(row,col) == copy.PortalLabel(row,col));
                assert(copy.PortalLabel(target.first,target.second) == 'B');
                g.enemy_.Reset(g.maze_, false); // Co lap phep thu khoi robot dich o level 4.
                g.player_.SetPosition(adjacent.first, adjacent.second);
                g.TryMove(row - adjacent.first, col - adjacent.second);
                assert(g.player_.Row() == target.first && g.player_.Col() == target.second);
                assert(g.maze_.At(row, col).visited && !g.maze_.At(row, col).IsNewForQuiz());
                assert(g.maze_.At(target.first, target.second).visited);
                assert(!g.maze_.At(target.first, target.second).IsNewForQuiz());
                assert(g.state_ == ScreenState::Playing && g.stepQuizCount_ == 0);
                return;
            }
        }
        throw std::logic_error("Portal missing");
    }

    // Ep va cham dung luot duoi khi checkpoint cach vi tri robot mot buoc.
    // Neu robot duoc di tiep sau khi bat nguoi, no se tan cong lan thu hai.
    static void CheckSingleRobotHit(bool withShield) {
        Game g;
        g.StartNewRun(4);
        int row = g.enemy_.Row();
        int col = g.enemy_.Col();
        auto checkpoint = g.maze_.ShortestPath(row, col, 0, 0).at(1);
        g.checkpointRow_ = checkpoint.first;
        g.checkpointCol_ = checkpoint.second;
        g.player_.SetPosition(row, col);
        g.successMoves_ = 4;
        g.shield_ = withShield;
        int hp = g.player_.HP();
        g.RobotTurn();
        assert(!g.shield_ && g.player_.HP() == hp - (withShield ? 0 : 1));
        assert(g.player_.Row() == checkpoint.first && g.player_.Col() == checkpoint.second);
        assert(g.enemy_.Row() == row && g.enemy_.Col() == col);

        // Bien o xa nhat thanh checkpoint de buoc robot chon noi xuat phat khac.
        MazeCell& cell = g.maze_.At(row, col);
        delete cell.event;
        cell.event = new CheckpointEvent();
        g.enemy_.Reset(g.maze_, true);
        assert(g.enemy_.Active() && (g.enemy_.Row() != row || g.enemy_.Col() != col));
    }

    // Kiem tra diem, la chan, boss, hoi sinh va kha nang doc lai so tay.
    static void Run() {
        // Khi bay lay mat HP cuoi, khung hinh cuoi cua Replay phai dung nhu luc thua.
        {
            Game last;
            last.StartNewRun(1);
            last.emergencyReady_ = false;
            last.player_.Damage(4);
            last.player_.SetPosition(1, 1);
            assert(last.maze_.Paint(1, 1, 1));
            last.TriggerTile();
            assert(last.state_ == ScreenState::GameOver && !last.saved_.log.empty());
            assert(last.saved_.log.back().map == last.maze_.Snapshot());
        }
        ofstream("physics_labyrinth_save.txt") << "4";
        Game partial;
        assert(partial.unlocked_ == 1 && partial.highScore_ == 0);
        ofstream("physics_labyrinth_save.txt") << "3 400\n"; // dinh dang ban cu
        Game g;
        assert(g.unlocked_ == 3 && g.highScore_ == 400);
        g.StartNewRun();
        auto goal = g.maze_.ShortestPath(0, 0, 5, 5).at(1);
        MazeCell& cell = g.maze_.At(goal.first, goal.second);
        delete cell.event;
        cell.event = nullptr;
        g.TryMove(-1, 0);
        assert(g.stepQuizCount_ == 0 && g.state_ == ScreenState::Playing);
        g.TryMove(goal.first, goal.second);
        assert(g.state_ == ScreenState::RiskChoice && g.player_.Steps() == 0);
        g.BeginQuiz(QuizMode::Overload);
        assert(g.quiz_.Duration() == 16 && !g.HelpAllowed(HelpType::Skip));
        g.quiz_.Answer(g.quiz_.Current().correctIndex);
        g.RecordQuizResult();
        g.RecordQuizResult();
        assert(g.player_.Score() == 60 && g.player_.Streak() == 1 && g.notebook_.Count() == 1);
        g.FinishQuiz();
        g.FinishQuiz();
        assert(g.player_.Steps() == 1 && g.player_.Score() == 60);
        g.StartStepQuiz(0, 0);
        assert(g.mode_ == QuizMode::Step && g.quiz_.Duration() == 32);
        Grade(g, true);
        g.StartStepQuiz(goal.first, goal.second);
        Grade(g, true);
        assert(g.player_.Streak() == 3 && g.player_.Score() == 115);
        g.StartStepQuiz(0, 0);
        assert(g.state_ == ScreenState::RiskChoice);
        g.BeginQuiz(QuizMode::Overload);
        g.UseHelp(HelpType::Shield);
        g.quiz_.Update(16);
        g.FinishQuiz();
        assert(g.player_.HP() == 5 && !g.shield_ && g.player_.Streak() == 0);
        assert(g.notebook_.Page(g.notebook_.Count() - 1).latest == StudyResult::Timeout);
        g.BeginQuiz(QuizMode::Overload);
        Grade(g, false);
        assert(g.player_.HP() == 3);
        g.BeginQuiz(QuizMode::Step);
        Grade(g, true);
        g.BeginQuiz(QuizMode::Step);
        int before = g.notebook_.Count();
        int score = g.player_.Score();
        g.UseHelp(HelpType::Skip);
        g.FinishQuiz();
        assert(g.player_.Streak() == 0 && g.player_.Score() == score &&
               g.notebook_.Count() == before);
        assert(g.player_.BestStreak() == 3);
        g.player_.Damage(g.player_.HP() - 1);
        g.checkpointRow_ = goal.first;
        g.checkpointCol_ = goal.second;
        g.BeginQuiz(QuizMode::Overload);
        int steps = g.player_.Steps();
        Grade(g, false);
        assert(g.state_ == ScreenState::Question && g.mode_ == QuizMode::Emergency);
        assert(!g.emergencyReady_ && g.player_.HP() == 0 && g.quiz_.Duration() == 18);
        assert(g.pendingRow_ == -1 && g.pendingCol_ == -1);
        assert(!g.HelpAllowed(HelpType::Fifty) && !g.HelpAllowed(HelpType::Skip) &&
               !g.HelpAllowed(HelpType::Shield));
        score = g.player_.Score();
        Grade(g, true);
        assert(g.state_ == ScreenState::Playing && g.player_.HP() == 2 && g.player_.Steps() == steps);
        assert(g.player_.Row() == goal.first && g.player_.Col() == goal.second &&
               g.player_.Score() == score);
        g.LoadLevel(2);
        assert(!g.emergencyReady_);
        g.Damage(5);
        assert(g.state_ == ScreenState::GameOver);
        g.OpenNotebook();
        assert(g.notebookReturn_ == ScreenState::GameOver);
        g.StartNewRun(4);
        assert(g.emergencyReady_ && g.player_.BestStreak() == 0);
        // Mot bay gay sat thuong chi mang phai duoc go ngay ca khi man cuu ho vua mo.
        MazeCell& trap = g.maze_.At(0, 0);
        delete trap.event;
        trap.event = new TrapEvent();
        g.player_.Damage(4);
        g.TriggerTile();
        assert(!trap.event && g.mode_ == QuizMode::Emergency);
        g.quiz_.Update(100);
        g.FinishQuiz();
        assert(g.state_ == ScreenState::GameOver);
        // Robot bat duoc nguoi choi o lan va cham dau tien trong luot duoi.
        g.StartNewRun(4);
        g.player_.SetPosition(g.enemy_.Row(), g.enemy_.Col());
        g.player_.Damage(4);
        g.RobotTurn();
        assert(g.mode_ == QuizMode::Emergency && g.player_.HP() == 0 && !g.emergencyReady_);
        Grade(g, true);
        assert(g.player_.Row() == 0 && g.player_.Col() == 0);
        // Pha tuong va boss theo luong cu, tach biet voi lua chon rui ro.
        g.BeginQuiz(QuizMode::Boss);
        Grade(g, true);
        Grade(g, true);
        Grade(g, true);
        assert(g.bossCleared_ && g.state_ == ScreenState::Playing);
        g.player_.SetPosition(11, 11);
        g.TryMove(0, 1);
        assert(g.mode_ == QuizMode::Exit && !g.HelpAllowed(HelpType::Skip));
        Grade(g, true);
        assert(g.exitBreaking_ && g.maze_.ExitBroken());
        g.CompleteLevel();
        assert(g.state_ == ScreenState::Victory);
        PhysicsNotebook restored(g.bank_, "physics_notebook.tsv");
        assert(restored.Count() == g.notebook_.Count());
        for (int i = 0; i < restored.Count(); ++i) {
            const NotebookPage& a = restored.Page(i);
            const NotebookPage& b = g.notebook_.Page(i);
            assert(a.question.prompt == b.question.prompt && a.correct == b.correct &&
                   a.missed == b.missed);
            assert(a.latest == b.latest);
        }
        Question q = g.bank_.Next(1);
        PhysicsNotebook notes(g.bank_, "fresh.tsv");
        notes.Record(q, StudyResult::Wrong);
        notes.Record(q, StudyResult::Correct);
        ofstream("fresh.tsv", ios::app) << "broken line\nW\tunknown prompt\n";
        PhysicsNotebook reopened(g.bank_, "fresh.tsv");
        assert(reopened.Count() == 1 && reopened.Page(0).correct == 1 &&
               reopened.Page(0).missed == 1);
        PhysicsNotebook unwritable(g.bank_, "absent-folder/notes.tsv");
        unwritable.Record(q, StudyResult::Correct);
        assert(unwritable.Count() == 1 && unwritable.WriteFailed());
    }

    // Doc lai dung ban do, ke ca tren hai level co cong dich chuyen.
    static void RoundTrip() {
        Maze maze, copy;
        // Doc ban do hong khong duoc lam mat me cung dang choi.
        copy.Generate(3, 42);
        const string keep = copy.Snapshot();
        string broken = maze.Snapshot();
        broken.back() = '9';
        assert(!copy.Restore(1, broken) && copy.Snapshot() == keep);
        broken = maze.Snapshot();
        broken[1] = 'C'; // Canh dong co vet di, nhung o ben phai khong co vet ve.
        assert(!copy.Restore(1, broken, true) && copy.Snapshot() == keep);
        broken.clear();
        for (int i = 0; i < 36; ++i) broken += "PAA0";
        assert(!copy.Restore(1, broken) && copy.Snapshot() == keep);
        for (int level = 1; level <= 4; ++level) {
            for (unsigned seed = 1; seed <= 100; ++seed) {
                maze.Generate(level, seed);
                assert(maze.CanEscape());
                assert(copy.Restore(level, maze.Snapshot()));
                assert(maze.Snapshot() == copy.Snapshot());
                assert(!copy.Paint(0, 0, 1) && !copy.Paint(copy.ExitRow(), copy.ExitCol(), 4));
                assert(!copy.ToggleWall(0, 0, 0));
                for (int d = 0; d < 4; d++) {
                    auto before = copy.Snapshot();
                    if (!copy.ToggleWall(1, 1, d)) assert(before == copy.Snapshot());
                    assert(copy.CanEscape() && copy.ReachableCount() == copy.Size() * copy.Size());
                }
                // Rap lai ca suong mu, dau tra loi va buc tuong ngoai vua pha.
                maze.At(1, 1).answeredAt = 4;
                maze.At(1, 1).visited = true;
                maze.BreakExitWall();
                auto snap = maze.Snapshot();
                assert(!copy.Restore(level, snap));
                assert(copy.Restore(level, snap, true) && copy.Snapshot() == snap);
                assert(copy.ExitBroken() && !copy.At(1, 1).IsNewForQuiz());
            }
        }
    }

    // Chay sai truoc, sau do chinh dung, kiem tra qua thuong khong cap lan hai.
    static void SolveLab(Game& g, int i) {
        if (i == 1) g.experiment_->Adjust(0, 2);
        if (i == 2) g.experiment_->Adjust(0, 4);
        if (i == 3) g.experiment_->Adjust(0, 1);
        if (i == 4) {
            g.experiment_->Adjust(0, 3);
            assert(!g.experiment_->Solved() && g.enemy_.Active());
            g.experiment_->Adjust(1, 1);
        }
        g.TestExperiment();
        g.UpdateExperiment(.2f);
        assert(!g.rewarded_ && g.receipt_.empty());
        g.UpdateExperiment(2);
        assert(g.rewarded_);
    }
    static void Labs() {
        Game g;
        auto uses = [&](HelpType t) { return g.inventory_.Get(t).Charges(); };
        for (int i = 1; i <= 4; i++) {
            g.StartNewRun(i);
            int skip = uses(HelpType::Skip), shield = uses(HelpType::Shield);
            int radar = uses(HelpType::Radar), fifty = uses(HelpType::Fifty);
            auto before = g.maze_.Snapshot();
            g.TestExperiment();
            g.UpdateExperiment(3);
            assert(!g.rewarded_ && g.receipt_.empty() && !g.shield_);
            assert(uses(HelpType::Skip) == skip && uses(HelpType::Shield) == shield);
            assert(uses(HelpType::Radar) == radar && uses(HelpType::Fifty) == fifty);
            assert(g.maze_.Snapshot() == before);
            SolveLab(g, i);
            assert(g.receipt_.size() == (i == 4 ? 3u : i == 3 ? 1u : 2u));
            if (i == 1) {
                assert(g.shield_);
                g.Damage(1);
                assert(!g.shield_ && g.player_.HP() == 5);
            }
            if (i == 4) assert(!g.enemy_.Active() && !g.shield_ && !g.bossCleared_);
            if (i == 3) {
                // Mo toan bo phai cho cung ket qua nhu Reveal, ke ca cac o bay.
                Maze expected;
                assert(expected.Restore(3, before, true));
                expected.Reveal(0, 0, 24);
                assert(expected.Snapshot() == g.maze_.Snapshot());
            } else
                assert(before == g.maze_.Snapshot());
            auto checkStock = [&]() {
                assert(uses(HelpType::Skip) == skip + (i == 1));
                assert(uses(HelpType::Radar) == radar + (i == 2));
                assert(uses(HelpType::Fifty) == fifty + (i == 2 || i == 4));
                assert(uses(HelpType::Shield) == shield + (i == 4));
            };
            checkStock();
            auto count = g.run_.log.size();
            g.TestExperiment();
            g.UpdateExperiment(4);
            assert(count == g.run_.log.size() && !g.shield_);
            checkStock();
            // Nhan R tao lai me cung nhung giu kho do, khong nhan them luot.
            g.LoadLevel(i);
            SolveLab(g, i);
            checkStock();
        }
        // Kho do tich luy qua cac level. Bat khien truoc khi giai van nhan Skip.
        g.StartNewRun(1);
        g.UseHelp(HelpType::Shield);
        int shields = uses(HelpType::Shield);
        SolveLab(g, 1);
        assert(g.shield_ && uses(HelpType::Shield) == shields && uses(HelpType::Skip) == 2);
        g.LoadLevel(2);
        SolveLab(g, 2);
        assert(uses(HelpType::Radar) == 4 && uses(HelpType::Fifty) == 4);
        g.LoadLevel(3);
        SolveLab(g, 3);
        g.LoadLevel(4);
        SolveLab(g, 4);
        assert(uses(HelpType::Fifty) == 5 && uses(HelpType::Shield) == shields + 1);
        assert(uses(HelpType::Skip) == 2 && uses(HelpType::Radar) == 4);
    }
    // BUG-01: rut truoc khi chon khong mat HP. Rut sau khi chon khong duoc ne phat.
    static void BossBack() {
        Game g;
        g.StartNewRun(4);
        g.BeginQuiz(QuizMode::Boss);
        g.LeaveBoss();
        assert(g.state_ == ScreenState::Playing && !g.bossCleared_ && g.player_.HP() == 5);
        g.BeginQuiz(QuizMode::Boss);
        Grade(g, false);
        assert(g.player_.HP() == 4 && g.mode_ == QuizMode::Boss);
        g.LeaveBoss();
        assert(g.state_ == ScreenState::Playing && g.bossStage_ == 0);
        g.BeginQuiz(QuizMode::Boss);
        g.quiz_.Answer((g.quiz_.Current().correctIndex + 1) % 4);
        g.RecordQuizResult();
        g.LeaveBoss();
        assert(g.player_.HP() == 3 && g.state_ == ScreenState::Playing);
        g.BeginQuiz(QuizMode::Boss);
        g.shield_ = true;
        g.quiz_.Update(100);
        g.LeaveBoss();
        assert(!g.shield_ && g.player_.HP() == 3 && g.state_ == ScreenState::Playing);
        g.player_.Damage(2);
        g.BeginQuiz(QuizMode::Boss);
        g.quiz_.Update(100);
        g.LeaveBoss();
        assert(g.state_ == ScreenState::Question && g.mode_ == QuizMode::Emergency);
        g.LeaveBoss();
        assert(g.state_ == ScreenState::Question && !g.player_.Alive());
        Grade(g, true);
        g.BeginQuiz(QuizMode::Boss);
        Grade(g, true);
        Grade(g, true);
        // Da dung hai cau thi Skip chi doi de. Phai tu tra loi cau thu ba moi thang.
        int points = g.player_.Score(), hp = g.player_.HP();
        assert(g.bossStage_ == 2 && g.HelpAllowed(HelpType::Skip));
        g.UseHelp(HelpType::Skip);
        g.FinishQuiz();
        assert(!g.bossCleared_ && g.bossStage_ == 2 && !g.quiz_.Answered());
        assert(g.player_.Score() == points && g.player_.HP() == hp);
        g.quiz_.Answer(g.quiz_.Current().correctIndex);
        g.LeaveBoss();
        assert(g.bossCleared_ && g.state_ == ScreenState::Playing);
    }

    // BUG-02: doi de nhung giu ban do, dong ho va nguon cau hoi.
    static void PracticeDeck() {
        Game g;
        for (int lv = 1; lv <= 4; ++lv) {
            g.GenerateDraft(lv);
            g.draft_.layout = g.draftMaze_.Snapshot();
            for (const auto& topic : g.topics_) {
                g.draft_.topic = topic;
                auto pool = g.draft_.Deck(g.bank_);
                if (pool.empty()) continue;
                g.StartPractice(g.draft_, false);
                for (const auto& q : g.deck_) {
                    assert(q.difficulty <= lv);
                    assert(topic == "ALL" || topic == q.topic);
                }
                string first = g.deck_.front().prompt;
                string layout = g.maze_.Snapshot();
                for (int n = 0; n < 5; ++n) {
                    g.Retry();
                    assert(g.deck_.size() == pool.size() && g.maze_.Snapshot() == layout);
                    if (pool.size() > 1) assert(first != g.deck_.front().prompt);
                    first = g.deck_.front().prompt;
                }
            }
            g.draft_.topic = "ALL";
        }
        g.PortalDemo();
        assert(!g.run_.course.custom && g.QuestionSeconds(QuizMode::Step) == 24);
        assert(g.QuestionSeconds(QuizMode::Overload) == 12 && !g.deck_.empty());
        for (const auto& q : g.deck_) assert(q.difficulty <= 3);
        string opening = g.deck_.front().prompt;
        g.Retry();
        assert(opening != g.deck_.front().prompt && g.maze_.PortalLabel(0, 1) == 'A');
        auto deck = g.deck_;
        for (const auto& q : deck) {
            g.BeginQuiz(QuizMode::Step);
            assert(g.quiz_.Current().prompt == q.prompt);
        }
        assert(g.deck_.front().prompt != deck.back().prompt);
        g.Archive("Returned to menu");
        Game next;
        next.StartPractice(next.saved_.course, true);
        assert(next.deck_.size() == deck.size());
        for (size_t i = 0; i < deck.size(); ++i)
            assert(next.deck_[i].prompt == deck[i].prompt);
    }

    // BUG-03, BUG-04: doc lai file that sau tung lan de phat hien ghi de tren dia.
    static void SavedRun() {
        Game g;
        g.StartNewRun(1);
        g.raceClock_ = 38;
        g.CompleteLevel();
        assert(g.state_ == ScreenState::LevelClear);
        const auto points = g.player_.Score();
        auto skip = g.inventory_.Get(HelpType::Skip).Charges();
        g.OpenReplay();
        g.StartPractice(g.saved_.course, true);
        assert(!g.practice_ && g.state_ == ScreenState::Playback);
        assert(g.fromReplay_ == ScreenState::LevelClear && g.player_.Score() == points);
        g.state_ = g.fromReplay_;
        g.LoadLevel(2);
        assert(g.level_ == 2 && g.player_.Score() == points);
        assert(g.inventory_.Get(HelpType::Skip).Charges() == skip);

        auto checkFile = [&](float seconds) {
            Replay file;
            assert(file.Load("last_run.plr", g.bank_));
            assert(file.Finished() && file.Duration() == seconds);
            assert(g.saved_.Finished() && g.saved_.Duration() == seconds);
        };
        g.state_ = ScreenState::Menu;
        g.StartPractice(g.saved_.course, true);
        g.raceClock_ = 1;
        g.Capture("Step");
        g.SaveOnClose();
        checkFile(38);
        g.state_ = ScreenState::Paused;
        g.LeavePausedRun();
        checkFile(38);
        g.StartPractice(g.saved_.course, true);
        g.emergencyReady_ = false;
        g.Damage(5);
        assert(g.state_ == ScreenState::GameOver);
        checkFile(38);
        for (int time : {45, 38, 30, 34}) {
            g.Retry();
            g.raceClock_ = float(time);
            g.CompleteLevel();
            checkFile(time >= 38 ? 38 : 30);
        }
        assert(g.ghost_.Duration() == 38);

        // Dong cua so khi hieu ung pha cua E chua xong. Mo lai de kiem tra file.
        Game win;
        win.unlocked_ = 1;
        win.StartNewRun(1);
        win.SaveProgress();
        win.player_.SetPosition(win.maze_.ExitRow(), win.maze_.ExitCol());
        win.TryMove(0, 1);
        assert(win.mode_ == QuizMode::Exit);
        Grade(win, true);
        assert(win.exitBreaking_ && win.maze_.ExitBroken());
        const int beforeBonus = win.player_.Score();
        win.SaveOnClose();
        win.SaveOnClose();
        Game reopened;
        assert(reopened.unlocked_ == 2 && reopened.saved_.Finished());
        assert(reopened.saved_.log.back().score == beforeBonus + 200);
        assert(reopened.saved_.fixedWalls);
        reopened.StartPractice(reopened.saved_.course, true);
        assert(reopened.racing_);

        // Tao ban ghi cu co mot vach ngan thay doi roi tro lai nhu cu.
        // Chi so anh dau va anh cuoi se bo sot thay doi o giua.
        Game old;
        old.StartNewRun(3);
        Maze changed;
        assert(changed.Restore(3, old.run_.course.layout));
        bool opened = false;
        for (int r = 0; r < changed.Size() && !opened; ++r)
            for (int c = 0; c + 1 < changed.Size() && !opened; ++c)
                if (changed.At(r, c).wall[1]) opened = changed.ToggleWall(r, c, 1);
        if (!opened) {
            for (int r = 0; r + 1 < changed.Size() && !opened; ++r)
                for (int c = 0; c < changed.Size() && !opened; ++c)
                    if (changed.At(r, c).wall[2]) opened = changed.ToggleWall(r, c, 2);
        }
        assert(opened);
        old.Capture("Map change");
        old.run_.log.back().map = changed.Snapshot();
        old.Capture("Sector cleared");
        assert(old.run_.Save("legacy.plr"));
        assert(old.saved_.Load("legacy.plr", old.bank_));
        assert(!old.saved_.fixedWalls && old.saved_.Finished());
        old.state_ = ScreenState::Menu;
        old.OpenReplay();
        assert(old.state_ == ScreenState::Playback);
        old.StartPractice(old.saved_.course, true);
        assert(!old.racing_ && old.state_ == ScreenState::Playback);
    }

    static void CreatorRace() {
        Game g;
        g.GenerateDraft(1);
        assert(g.draftMaze_.Paint(2, 3, 4));
        assert(!g.draftMaze_.Paint(2, 3, 7));
        g.draft_.layout = g.draftMaze_.Snapshot();
        Question q = {"Find \"a\" with F=20 N and m=10 kg",
                      {"1", "2", "3", "4"},
                      1,
                      "CUSTOM",
                      "F / m",
                      "20 / 10 = 2",
                      1};
        assert(Course::Valid(q));
        Question padded = q;
        padded.options[0] = "  2 ";
        assert(!Course::Valid(padded));
        g.draft_.questions = {q};
        q.options[0] = "2";
        assert(!Course::Valid(q));
        g.draft_.topic = "MY QUESTIONS";
        g.draft_.seconds = 45;
        assert(g.draft_.Save("slot.plm"));
        Course copy;
        assert(copy.Load("slot.plm", g.bank_));
        assert(copy.questions[0].prompt == g.draft_.questions[0].prompt);
        ofstream("bad.plm") << "PL_MAP_1 99";
        assert(!copy.Load("bad.plm", g.bank_) && copy.level == 1);
        istringstream partial("PL_MAP_1 4 42 1 30");
        assert(!copy.Read(partial, g.bank_) && copy.level == 1 && copy.seconds == 45);
        ofstream("slot.plm", ios::app) << "EXTRA";
        assert(!copy.Load("slot.plm", g.bank_) && copy.questions.size() == 1);
        g.StartPractice(copy, false);
        auto original = g.maze_.Snapshot();
        auto [r, c] = g.maze_.ShortestPath(0, 0, 5, 5).at(1);
        g.raceClock_ = 1;
        g.TryMove(r, c);
        assert(g.state_ == ScreenState::RiskChoice);
        g.BeginQuiz(QuizMode::Step);
        assert(g.quiz_.Current().correctIndex == 1 && g.quiz_.Duration() == 45);
        assert(g.QuestionSeconds(QuizMode::Overload) == 22.5f);
        g.raceClock_ = 4;
        Grade(g, false);
        assert(g.player_.HP() == 4 && g.maze_.At(r, c).HasAnswer());
        g.raceClock_ = 6;
        g.TryMove(r, c);
        g.raceClock_ = 7;
        g.TryMove(-r, -c);
        assert(g.stepQuizCount_ == 1);
        g.Archive("Returned to menu");
        Replay tape;
        assert(tape.Load("last_run.plr", g.bank_));
        assert(tape.log[tape.IndexAt(3)].hp == 5);
        assert(tape.log[tape.IndexAt(4)].hp == 4);
        assert(tape.log[tape.IndexAt(6)].row == r && tape.log[tape.IndexAt(6)].col == c);
        assert(tape.log.back().map == g.maze_.Snapshot());
        assert(!tape.Load("bad.plm", g.bank_) && tape.Duration() == 7);
        assert(tape.Save("extra.plr"));
        ofstream("extra.plr", ios::app) << "EXTRA";
        assert(!tape.Load("extra.plr", g.bank_) && tape.Duration() == 7);
        g.StartPractice(g.saved_.course, true);
        assert(g.maze_.Snapshot() == original && g.racing_ && g.ghost_.Duration() == 7);
        auto oldHigh = g.highScore_, oldLevel = g.unlocked_;
        g.player_.AddScore(50000);
        g.CompleteLevel();
        assert(g.highScore_ == oldHigh && g.unlocked_ == oldLevel &&
               g.state_ == ScreenState::Victory);
        g.Retry();
        assert(g.racing_ && g.ghost_.Duration() == 7 && g.player_.Score() == 0);
        g.StartNewRun();
        assert(!g.practice_ && !g.racing_ && g.deck_.empty());
    }
};

int main(int argc, char** argv) {
    namespace fs = std::filesystem;
    const fs::path previous = fs::current_path();
    fs::path scratch;
    do {
        scratch = fs::temp_directory_path() / ("labyrinth-test-" + to_string(random_device{}()));
    } while (!fs::create_directory(scratch));
    fs::current_path(scratch);
    if (argc > 1 && string(argv[1]) == "workshop") {
        ProtocolTest::RoundTrip();
        ProtocolTest::Labs();
        ProtocolTest::CreatorRace();
        ProtocolTest::BossBack();
        ProtocolTest::PracticeDeck();
        ProtocolTest::SavedRun();
        fs::current_path(previous);
        fs::remove_all(scratch);
        cout << "PASS: experiments, editor, replay, ghost, BUG-01 to BUG-04.\n";
        return 0;
    }
    ProtocolTest::Run();
    ProtocolTest::CheckPortalDemo();
    ProtocolTest::CheckSingleRobotHit(false);
    ProtocolTest::CheckSingleRobotHit(true);
    for (int level = 1; level <= 4; ++level) {
        ProtocolTest::CheckFixedWalls(level);
        ProtocolTest::Revisit(level, true);
        ProtocolTest::Revisit(level, false);
        ProtocolTest::ReturnWithoutAnswer(level, true);
        if (level >= 2) ProtocolTest::ReturnWithoutAnswer(level, false);
        if (level >= 3) ProtocolTest::CheckPortalVisit(level);
    }
    fs::current_path(previous);
    fs::remove_all(scratch);
    cout << "PASS: fixed walls, portals, protocols, scoring, checkpoints and notebook persistence.\n";
}
