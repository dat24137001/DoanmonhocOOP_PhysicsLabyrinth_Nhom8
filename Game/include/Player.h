// Player.h - Lop Player: dong goi du lieu nhan vat. Getter co const chi doc, setter thay doi du lieu.
#ifndef PLAYER_H
#define PLAYER_H

// Dong goi trang thai nguoi choi. Khong con he thong nhat loi nang luong.
class Player {
private:
    int row_ = 0; // hang noi bo (0..N-1)
    int col_ = 0; // cot noi bo (0..N-1)
    int hp_ = 5; // mau hien tai, toi da 5
    int score_ = 0; // diem tich luy qua cac level
    int steps_ = 0; // so buoc da di thanh cong
    int streak_ = 0;
    int bestStreak_ = 0;
    int correct_ = 0; // so cau tra loi dung
    int wrong_ = 0; // so cau tra loi sai

public:
    // Cac ham thay doi du lieu private theo luat choi.
    // NewGame xoa thong ke; NewLevel chi reset vi tri va HP.
    void NewGame();
    void NewLevel();
    void SetPosition(int row, int col);
    void Moved();
    void AddScore(int amount);
    void Heal(int amount);
    void Damage(int amount);
    static const int COMBO_INTERVAL = 3;
    static const int COMBO_BONUS = 15;
    int Streak() const;
    int BestStreak() const;
    void BreakCombo();
    void RecordAnswer(bool correct);
    // Getter const: doc thong tin, khong sua du lieu private.
    int Row() const;
    int Col() const;
    int HP() const;
    int Score() const;
    int Steps() const;
    int Correct() const;
    int Wrong() const;
    bool Alive() const;
};

#endif // PLAYER_H
