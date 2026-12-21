// EnemyRobot.h - Robot dung BFS de truy duoi; toa do -1 bieu thi khong hoat dong.
#ifndef ENEMYROBOT_H
#define ENEMYROBOT_H
class Maze;
class EnemyRobot {
private:
    int row_ = -1; // hang hien tai
    int col_ = -1; // cot hien tai
    int spawnRow_ = -1; // hang xuat phat
    int spawnCol_ = -1; // cot xuat phat

public:
    // Tim o xuat phat. enabled = false thi robot khong xuat hien.
    void Reset(const Maze& maze, bool enabled);
    // BFS cho biet buoc tiep theo den vi tri nguoi choi.
    void Chase(const Maze& maze, int targetRow, int targetCol);
    void ReturnToSpawn();
    bool Active() const;
    int Row() const;
    int Col() const;
};

#endif // ENEMYROBOT_H
