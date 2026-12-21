// EnemyRobot.cpp - Dieu khien robot level 4 bang duong di ngan nhat BFS.
#include "EnemyRobot.h"
#include "Maze.h"
#include <cstdlib>

// Tim o xa nhat theo so buoc tu o bat dau, tranh Start, Exit va Boss.
void EnemyRobot::Reset(const Maze& maze, bool enabled) {
    row_ = -1;
    col_ = -1;
    spawnRow_ = -1;
    spawnCol_ = -1;
    if (!enabled) {
        return;
    }
    // Chon diem bat dau xa nguoi choi, khong trung cong thoat va boss.
    int longestPath = -1;
    int mazeSize = maze.Size();
    std::pair<int, int> bossCell = maze.BossPosition();
    for (int row = 0; row < mazeSize; row++) {
        for (int col = 0; col < mazeSize; col++) {
            if (maze.IsExitCell(row, col)) {
                continue;
            }
            if (row == 0 && col == 0) {
                continue;
            }
            if (row == bossCell.first && col == bossCell.second) {
                continue;
            }
            // Diem hoi sinh phai an toan ca khi robot tro ve vi tri xuat phat.
            const TileEvent* event = maze.At(row, col).event;
            if (event && event->Kind() == TileKind::Checkpoint) {
                continue;
            }
            std::vector<std::pair<int, int>> path = maze.ShortestPath(0, 0, row, col);
            int pathLength = static_cast<int>(path.size());
            if (pathLength > longestPath) {
                longestPath = pathLength;
                spawnRow_ = row;
                spawnCol_ = col;
            }
        }
    }
    ReturnToSpawn();
}

// Tim duong tu robot toi nguoi choi; chi di sang o tiep theo.
void EnemyRobot::Chase(const Maze& maze, int targetRow, int targetCol) {
    if (!Active()) {
        return;
    }
    // BFS tra vector toa do gom ca o robot dang dung.
    std::vector<std::pair<int, int>> path = maze.ShortestPath(row_, col_, targetRow, targetCol);
    // path[0] la o hien tai, path[1] la o tiep theo. Chi di mot o moi luot.
    if (path.size() > 1) {
        row_ = path[1].first;
        col_ = path[1].second;
    }
}

// Khoi phuc toa do xuat phat cua robot.
void EnemyRobot::ReturnToSpawn() {
    row_ = spawnRow_;
    col_ = spawnCol_;
}

// Hang am cho biet robot chua duoc kich hoat.
bool EnemyRobot::Active() const {
    return row_ >= 0;
}

// Tra ve hang cua robot.
int EnemyRobot::Row() const {
    return row_;
}

// Tra ve cot cua robot.
int EnemyRobot::Col() const {
    return col_;
}
