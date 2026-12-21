// Player.cpp - Cai dat lop Player. Moi ham chi thay doi hoac doc trang thai nhan vat.
#include "Player.h"

// Dat lai diem, so buoc, so cau dung/sai khi bat dau luot choi moi.
void Player::NewGame() {
    score_ = 0;
    streak_ = 0;
    bestStreak_ = 0;
    steps_ = 0;
    correct_ = 0;
    wrong_ = 0;
    NewLevel();
}

// Dua nhan vat ve o (0,0) va hoi 5 HP; giu diem tich luy.
void Player::NewLevel() {
    row_ = 0;
    col_ = 0;
    hp_ = 5;
}

// Gan hang va cot moi sau khi Game da kiem tra duong di.
void Player::SetPosition(int row, int col) {
    row_ = row;
    col_ = col;
}

// Tang bo dem buoc di thanh cong.
void Player::Moved() {
    steps_ = steps_ + 1;
}

// Cong diem thuong vao tong diem hien tai.
void Player::AddScore(int amount) {
    score_ = score_ + amount;
}

// Hoi mau nhung khong vuot qua 5 HP va khong nho hon 0.
void Player::Heal(int amount) {
    hp_ = hp_ + amount;
    if (hp_ > 5) {
        hp_ = 5;
    }
    if (hp_ < 0) {
        hp_ = 0;
    }
}

// Tru mau va gioi han duoi bang 0.
void Player::Damage(int amount) {
    hp_ = hp_ - amount;
    if (hp_ < 0) {
        hp_ = 0;
    }
}

// Cap nhat bo dem cau dung hoac sai.
void Player::RecordAnswer(bool correct) {
    if (correct) {
        ++correct_;
        ++streak_;
        if (streak_ > bestStreak_) {
            bestStreak_ = streak_;
        }
        if (streak_ % COMBO_INTERVAL == 0) {
            AddScore(COMBO_BONUS);
        }
    }
    else {
        ++wrong_;
        BreakCombo();
    }
}

// Lay chi so hang hien tai (bat dau tu 0).
int Player::Row() const {
    return row_;
}

// Lay chi so cot hien tai (bat dau tu 0).
int Player::Col() const {
    return col_;
}

// Lay so mau con lai.
int Player::HP() const {
    return hp_;
}

// Lay tong diem tich luy.
int Player::Score() const {
    return score_;
}

// Lay tong so buoc da di.
int Player::Steps() const {
    return steps_;
}

// Lay so cau tra loi dung.
int Player::Correct() const {
    return correct_;
}

// Lay so cau tra loi sai.
int Player::Wrong() const {
    return wrong_;
}

// Nhan vat con song khi HP lon hon 0.
bool Player::Alive() const {
    return hp_ > 0;
}

int Player::Streak() const {
    return streak_;
}
int Player::BestStreak() const {
    return bestStreak_;
}
void Player::BreakCombo() {
    streak_ = 0;
}
