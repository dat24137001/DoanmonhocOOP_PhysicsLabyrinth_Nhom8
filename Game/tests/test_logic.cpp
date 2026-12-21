// test_logic.cpp - Kiem thu tu dong bang assert; khong can mo cua so do hoa.
#include "Maze.h"
#include "EncounterManager.h"
#include "Player.h"
#include "HelpItem.h"
#include "QuestionBank.h"
#include "Quiz.h"
// Giu assert hoat dong ngay ca khi build Release.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <iostream>

// Chay 1000 me cung va kiem tra luat choi, tro giup, cau hoi.
int main() {
    // Cau dau cua vong moi khong duoc trung cau cuoi cua vong truoc.
    QuestionBank cycle;
    for (int level = 1; level <= 4; ++level) {
        int count = 0;
        for (const auto& q : cycle.All()) count += q.difficulty <= level;
        assert(count > 1);
        for (unsigned seed = 1; seed <= 128; ++seed) {
            cycle.StartLevel(seed);
            for (int i = 1; i < count; ++i) cycle.Next(level);
            auto last = cycle.Next(level).prompt;
            assert(last != cycle.Next(level).prompt);
        }
    }
    // Dau vet chi duoc ghi khi di qua hai o ke nhau co loi di mo.
    // Thu ca bon level va viec tao lai cung mot doi tuong Maze.
    Maze trailMaze;
    for (int level = 1; level <= 4; level++) {
        trailMaze.Generate(level, 730 + level);
        int size = trailMaze.Size();
        for (int row = 0; row < size; row++) {
            for (int col = 0; col < size; col++) {
                for (int direction = 0; direction < 4; direction++) {
                    assert(!trailMaze.HasTrail(row, col, direction));
                    assert(!trailMaze.IsLatestTrail(row, col, direction));
                }
            }
        }
        // Buoc khong hop le, tuong ngoai, nhay xa, cung mot o.
        assert(!trailMaze.RecordStep(0, 0, -1, 0));
        assert(!trailMaze.RecordStep(0, 0, 0, -1));
        assert(!trailMaze.RecordStep(0, 0, 2, 2));
        assert(!trailMaze.RecordStep(0, 0, 0, 0));
        assert(!trailMaze.HasTrail(0, 0, 4));
        assert(!trailMaze.HasTrail(-1, 0, 0));

        // Di dung theo BFS de kiem tra dau vet tren nhieu huong.
        std::vector<std::pair<int, int>> path = trailMaze.ShortestPath(0, 0, size - 1, size - 1);
        assert(path.size() > 2);
        const int rowChange[4] = {-1, 0, 1, 0};
        const int colChange[4] = {0, 1, 0, -1};
        const int opposite[4] = {2, 3, 0, 1};
        for (size_t index = 1; index < path.size(); index++) {
            int oldRow = path[index - 1].first;
            int oldCol = path[index - 1].second;
            int newRow = path[index].first;
            int newCol = path[index].second;
            assert(trailMaze.RecordStep(oldRow, oldCol, newRow, newCol));
            for (int direction = 0; direction < 4; direction++) {
                if (oldRow + rowChange[direction] == newRow && oldCol + colChange[direction] == newCol) {
                    assert(trailMaze.HasTrail(oldRow, oldCol, direction));
                    assert(trailMaze.HasTrail(newRow, newCol, opposite[direction]));
                    assert(trailMaze.IsLatestTrail(oldRow, oldCol, direction));
                    assert(trailMaze.IsLatestTrail(newRow, newCol, opposite[direction]));
                }
            }
        }
        // Di lui khong xoa duong cu; luon chi co 1 canh gan nhat (2 phia).
        int lastIndex = static_cast<int>(path.size()) - 1;
        assert(trailMaze.RecordStep(path[lastIndex].first, path[lastIndex].second,
                                    path[lastIndex - 1].first, path[lastIndex - 1].second));
        int latestSides = 0;
        int trailSides = 0;
        for (int row = 0; row < size; row++) {
            for (int col = 0; col < size; col++) {
                for (int direction = 0; direction < 4; direction++) {
                    if (trailMaze.HasTrail(row, col, direction)) {
                        trailSides = trailSides + 1;
                    }
                    if (trailMaze.IsLatestTrail(row, col, direction)) {
                        latestSides = latestSides + 1;
                    }
                }
            }
        }
        assert(latestSides == 2);
        assert(trailSides == lastIndex * 2);
        // Tuong dong khong duoc ghi them, ke ca khi hai o ke nhau.
        for (int row = 0; row < size; row++) {
            for (int col = 0; col < size; col++) {
                for (int direction = 0; direction < 4; direction++) {
                    int nextRow = row + rowChange[direction];
                    int nextCol = col + colChange[direction];
                    if (trailMaze.At(row, col).wall[direction]) {
                        assert(!trailMaze.RecordStep(row, col, nextRow, nextCol));
                        assert(!trailMaze.HasTrail(row, col, direction));
                    }
                }
            }
        }
        // Dich chuyen khong duoc tao duong noi xuyen qua nhieu o.
        assert(!trailMaze.RecordStep(0, 0, size - 1, size - 1));
        // Tao level moi (hoac nhan R) xoa het lich su.
        trailMaze.Generate(level, 831 + level);
        for (int row = 0; row < size; row++) {
            for (int col = 0; col < size; col++) {
                for (int direction = 0; direction < 4; direction++) {
                    assert(!trailMaze.HasTrail(row, col, direction));
                    assert(!trailMaze.IsLatestTrail(row, col, direction));
                }
            }
        }
    }
    std::cout << "PASS: trail recording, backtracking, invalid movement and level reset.\n";

    const int sizes[] = {6, 8, 10, 12};
    // Moi level thu 250 seed, tong cong 1000 me cung.
    for (int level = 1; level <= 4; level++) {
        for (unsigned int seed = 0; seed < 250; seed++) {
            Maze maze;
            maze.Generate(level, seed + level * 1000);
            const int n = sizes[level - 1];
            assert(maze.Size() == n);
            // Kiem tra moi o co the den tu Start.
            assert(maze.ReachableCount() == n * n);
            assert(maze.Inside(maze.ExitRow(), maze.ExitCol()));
            // vi tri bat dau (0,0) = o (1,1) tren UI,
            // vi tri ket thuc (n-1,n-1) = o (n,n) tren UI.
            assert(maze.StartRow() == 0 && maze.StartCol() == 0);
            assert(maze.ExitRow() == n - 1 && maze.ExitCol() == n - 1);
            assert(maze.IsExitCell(n - 1, n - 1));
            assert(!maze.IsExitCell(0, 0));
            assert(maze.ExitDirection() == 1); // EAST wall of bottom-right room
            assert(!maze.At(0, 0).event);
            assert(!maze.At(n - 1, n - 1).event);
            // Kiem tra BFS tim duoc duong va cac cap o ke nhau.
            std::vector<std::pair<int, int>> validPath = maze.ShortestPath(0, 0, n - 1, n - 1);
            assert(!validPath.empty());
            assert((validPath.front() == std::pair<int, int>(0, 0)));
            assert((validPath.back() == std::pair<int, int>(n - 1, n - 1)));
            for (size_t k = 1; k < validPath.size(); k++) {
                assert(maze.CanMove(validPath[k - 1].first, validPath[k - 1].second,
                                    validPath[k].first, validPath[k].second));
            }
            assert(!maze.ExitBroken());
            assert(maze.At(maze.ExitRow(), maze.ExitCol()).wall[maze.ExitDirection()]);
            assert(!maze.ShortestPath(0, 0, maze.ExitRow(), maze.ExitCol()).empty());
            assert(!maze.IsExitAttempt(0, 0, 0, 1));
            assert(!maze.IsExitAttempt(0, 0, 1, 0));
            int eventCount = 0;
            int signalCount = 0;
            int standardCount = 0;
            for (int r = 0; r < n; r++) {
                for (int c = 0; c < n; c++) {
                    const MazeCell& cell = maze.At(r, c);
                    if (cell.event) {
                        eventCount = eventCount + 1;
                    }
                    if (r != 0 || c != 0) {
                        if (!maze.IsExitCell(r, c) && !cell.event) {
                            standardCount = standardCount + 1;
                            if (cell.encounterZone) {
                                signalCount = signalCount + 1;
                            }
                        }
                    }
                    if (level == 1) {
                        assert(!cell.encounterZone);
                    }
                    if (cell.encounterZone) {
                        assert(!cell.event && !maze.IsExitCell(r, c));
                    }
                    if (c + 1 < n) {
                        assert(cell.wall[1] == maze.At(r, c + 1).wall[3]);
                    }
                    if (r + 1 < n) {
                        assert(cell.wall[2] == maze.At(r + 1, c).wall[0]);
                    }
                }
            }
            assert(eventCount > 0);
            if (level >= 2) {
                assert(signalCount > 0);
                assert(signalCount == standardCount * 65 / 100);
            }
            if (level == 4) {
                assert(maze.Inside(maze.BossPosition().first, maze.BossPosition().second));
            }
            // Duong ra phai kha thi ngay ca khi tinh den hai cong dich chuyen.
            assert(maze.CanEscape());
            assert(maze.At(maze.ExitRow(), maze.ExitCol()).wall[maze.ExitDirection()]);
            int dr = 0;
            int dc = 1;
            assert(maze.IsExitAttempt(n - 1, n - 1, 0, 1));
            assert(!maze.IsExitAttempt(n - 1, n - 1, 1, 0));
            assert(!maze.IsExitAttempt(n - 2, n - 1, 0, 1));
            assert(maze.IsExitAttempt(maze.ExitRow(), maze.ExitCol(), dr, dc));
            assert(!maze.CanMove(maze.ExitRow(), maze.ExitCol(), maze.ExitRow() + dr,
                                 maze.ExitCol() + dc));
            assert(maze.BreakExitWall());
            assert(maze.ExitBroken());
            assert(!maze.At(maze.ExitRow(), maze.ExitCol()).wall[maze.ExitDirection()]);
            assert(!maze.IsExitAttempt(maze.ExitRow(), maze.ExitCol(), dr, dc));
            assert(!maze.BreakExitWall());
        }
    }

    // Tao lai nhieu level tren cung mot Maze: kiem tra ClearCells va vong doi event.
    {
        Maze reusedMaze;
        for (int round = 0; round < 40; round++) {
            int level = round % 4 + 1;
            reusedMaze.Generate(level, round + 500);
            assert(reusedMaze.ReachableCount() == sizes[level - 1] * sizes[level - 1]);
        }
        HelpInventory reusedInventory;
        for (int round = 0; round < 40; round++) {
            reusedInventory.UnlockRadar();
            reusedInventory.Reset();
            assert(reusedInventory.Get(HelpType::Radar).Charges() == 0);
            assert(reusedInventory.Get(HelpType::Fifty).Charges() == 3);
        }
    }

    // BFS: o dau trung o dich thi duong di chi co mot o; toa do sai tra vector rong.
    Maze smallMaze;
    std::vector<std::pair<int, int>> sameCellPath = smallMaze.ShortestPath(0, 0, 0, 0);
    assert(sameCellPath.size() == 1);
    assert(sameCellPath[0].first == 0);
    assert(sameCellPath[0].second == 0);
    std::vector<std::pair<int, int>> invalidPath = smallMaze.ShortestPath(-1, 0, 0, 0);
    assert(invalidPath.empty());

    // Kiem tra HP, diem, toa do va so buoc.
    Player p;
    p.NewGame();
    assert(p.HP() == 5 && p.Score() == 0 && p.Steps() == 0);
    assert(p.Row() == 0 && p.Col() == 0); // (1,1) UI
    p.SetPosition(3, 3);
    p.NewLevel();
    assert(p.Row() == 0 && p.Col() == 0);

    p.Moved();
    p.AddScore(45);
    p.Damage(2);
    p.Heal(1);
    assert(p.HP() == 4 && p.Steps() == 1 && p.Score() == 45);
    // Thu xac suat tren 10000 luot cho moi level sau.
    EncounterManager encounter;
    encounter.Configure(1, 42);
    for (int i = 0; i < 200; i++) {
        assert(encounter.ShouldAsk(false));
    }
    for (int level = 2; level <= 4; level++) {
        encounter.Configure(level, 42);
        int hits = 0;
        for (int i = 0; i < 10000; i++) {
            assert(!encounter.ShouldAsk(false));
            if (encounter.ShouldAsk(true)) {
                hits = hits + 1;
            }
        }
        // Ket qua mau 10000 luot phai gan 40%-50% tren o co tin hieu.
        assert(hits >= 3500 && hits <= 5500);
    }
    // Kiem tra so luot ban dau, Radar va reset vat pham.
    HelpInventory inventory;
    assert(inventory.Get(HelpType::Fifty).Charges() == 3);
    assert(inventory.Get(HelpType::Shield).Charges() == 2);
    assert(inventory.Get(HelpType::Skip).Charges() == 1);
    assert(inventory.Get(HelpType::Radar).Charges() == 0); // level 1 khong co
    Maze radarMaze;
    radarMaze.Generate(2, 996);
    HelpContext radarContext{nullptr, nullptr, &radarMaze, 0, 0};
    assert(!inventory.Activate(HelpType::Radar, radarContext));
    inventory.UnlockRadar();
    assert(inventory.Get(HelpType::Radar).Charges() == 3);
    int seenBefore = 0;
    int seenAfter = 0;
    for (int r = 0; r < radarMaze.Size(); r++) {
        for (int c = 0; c < radarMaze.Size(); c++) {
            if (radarMaze.At(r, c).seen) {
                seenBefore = seenBefore + 1;
            }
        }
    }
    assert(inventory.Activate(HelpType::Radar, radarContext));
    for (int r = 0; r < radarMaze.Size(); r++) {
        for (int c = 0; c < radarMaze.Size(); c++) {
            if (radarMaze.At(r, c).seen) {
                seenAfter = seenAfter + 1;
            }
        }
    }
    assert(seenAfter > seenBefore);
    assert(inventory.Get(HelpType::Radar).Charges() == 2);
    // Dung Radar hai lan ma khong di chuyen thi khong mat luot thu hai.
    bool scannedAgain = inventory.Activate(HelpType::Radar, radarContext);
    assert(!scannedAgain && inventory.Get(HelpType::Radar).Charges() == 2);
    MedkitEvent kit;
    auto heal = kit.OnEnter(p);
    assert(p.HP() == 5 && heal.message == "MEDKIT FOUND: +1 HP");
    auto full = kit.OnEnter(p);
    assert(p.HP() == 5 && full.message == "MEDKIT FOUND: HP ALREADY FULL");
    HelpContext invalidRadarContext;
    assert(!inventory.Activate(HelpType::Radar, invalidRadarContext));
    QuestionBank bank;
    assert(bank.Count() >= 60);
    // Kiem tra 50:50, Shield, Skip, het gio va tra loi dung.
    Quiz quiz;
    quiz.Start(bank.Next(1), 30.0f);
    bool shield = false;
    HelpContext context{&quiz, &shield};
    assert(inventory.Activate(HelpType::Fifty, context));
    int visible = 0;
    for (int i = 0; i < 4; i++) {
        if (!quiz.Hidden(i)) {
            visible = visible + 1;
        }
    }
    assert(visible == 2 && !quiz.Hidden(quiz.Current().correctIndex));
    // Thu du ca bon vi tri cua dap an dung, va thu bam vao dap an da an.
    for (int correct = 0; correct < 4; ++correct) {
        Question q = bank.Next(1);
        q.correctIndex = correct;
        Quiz trial;
        trial.Start(q, 30);
        assert(trial.FiftyFifty() && !trial.Hidden(correct));
        int hidden = 0;
        for (int i = 0; i < 4; ++i) {
            if (!trial.Hidden(i)) continue;
            ++hidden;
            trial.Answer(i);
            assert(!trial.Answered());
        }
        assert(hidden == 2 && !trial.FiftyFifty());
        trial.Answer(correct);
        assert(trial.Result() == QuizResult::Correct);
    }
    assert(!inventory.Activate(HelpType::Fifty, context));
    int visibleAfterRetry = 0;
    for (int i = 0; i < 4; i++) {
        if (!quiz.Hidden(i)) {
            visibleAfterRetry = visibleAfterRetry + 1;
        }
    }
    assert(visibleAfterRetry == 2);
    assert(inventory.Activate(HelpType::Shield, context) && shield);
    assert(!inventory.Activate(HelpType::Shield, context));
    assert(inventory.Activate(HelpType::Skip, context));
    assert(quiz.Skipped() && quiz.Result() == QuizResult::Correct);
    assert(!inventory.Activate(HelpType::Skip, context));
    Quiz other;
    Question question = bank.Next(2);
    other.Start(question, 1.0f);
    other.Update(2.0f);
    assert(other.Result() == QuizResult::Wrong);
    Quiz third;
    third.Start(question, 30);
    third.Answer(question.correctIndex);
    assert(third.Result() == QuizResult::Correct);
    std::cout << "PASS: 1000 mazes, corner goal N,N, east wall breach, encounters, Radar.\n";
}
