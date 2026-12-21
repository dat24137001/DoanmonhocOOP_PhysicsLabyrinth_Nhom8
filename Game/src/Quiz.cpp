// Quiz.cpp - Quan ly mot cau hoi dang dien ra va thoi gian tra loi.
#include "Quiz.h"
#include <random>

// Sao chep cau hoi, reset dong ho, dap an an va ket qua.
void Quiz::Start(const Question& question, float seconds) {
    // Luu ban sao cau hoi, tranh phu thuoc vong doi bien truyen vao.
    question_ = question;
    remaining_ = seconds;
    duration_ = seconds;
    result_ = QuizResult::Pending;
    for (int i = 0; i < 4; i++) {
        // Moi cau hoi moi co du 4 dap an.
        hidden_[i] = false;
    }
    picked_ = -1;
    skipped_ = false;
}

// Tru thoi gian moi frame; het gio thi danh dau sai.
void Quiz::Update(float deltaTime) {
    if (Answered()) {
        return;
    }
    // Dong ho dem nguoc tinh bang giay.
    remaining_ = remaining_ - deltaTime;
    if (remaining_ < 0.0f) {
        remaining_ = 0.0f;
    }
    if (remaining_ <= 0.0f) {
        result_ = QuizResult::Wrong;
    }
}

// Kiem tra chi so, trang thai va dap an an truoc khi cham.
void Quiz::Answer(int index) {
    if (Answered()) {
        return;
    }
    // Kiem tra chi so truoc khi doc mang hidden_.
    if (index < 0 || index >= 4) {
        return;
    }
    if (hidden_[index]) {
        return;
    }
    // Luu dap an de giao dien to mau sau khi cham.
    picked_ = index;
    if (index == question_.correctIndex) {
        result_ = QuizResult::Correct;
    }
    else {
        result_ = QuizResult::Wrong;
    }
}

// Chi an hai dap an sai, moi cau chi dung mot lan.
bool Quiz::FiftyFifty() {
    if (Answered()) {
        return false;
    }
    // Mot cau hoi chi duoc dung 50:50 mot lan.
    for (int i = 0; i < 4; i++) {
        if (hidden_[i]) {
            return false;
        }
    }
    // Chon ngau nhien mot dap an sai de giu lai cung dap an dung.
    // Neu luon an hai cau sai dau tien thi nguoi choi de doan theo vi tri.
    if (question_.correctIndex < 0 || question_.correctIndex > 3) return false;
    static std::mt19937 random(std::random_device{}());
    int other = std::uniform_int_distribution<int>(0, 2)(random);
    if (other >= question_.correctIndex) ++other;
    for (int i = 0; i < 4; ++i)
        hidden_[i] = i != question_.correctIndex && i != other;
    return true;
}

// Danh dau da bo qua va cho phep di chuyen; Game chan Skip o cau hoi cuoi.
bool Quiz::Skip() {
    if (Answered()) {
        return false;
    }
    skipped_ = true;
    result_ = QuizResult::Correct;
    return true;
}

// Tra tham chieu chi doc den cau hoi hien tai.
const Question& Quiz::Current() const {
    return question_;
}

// Kiem tra dap an da bi an; chi so ngoai 0..3 khong hop le.
bool Quiz::Hidden(int index) const {
    if (index < 0 || index >= 4) {
        return true;
    }
    return hidden_[index];
}

// Ket qua khac Pending nghia la da ket thuc cau hoi.
bool Quiz::Answered() const {
    return result_ != QuizResult::Pending;
}

// Cho biet cau hoi duoc bo qua thay vi tra loi.
bool Quiz::Skipped() const {
    return skipped_;
}

// Lay ket qua Pending, Correct hoac Wrong.
QuizResult Quiz::Result() const {
    return result_;
}

// Lay so giay con lai.
float Quiz::Remaining() const {
    return remaining_;
}

// Lay tong thoi gian ban dau.
float Quiz::Duration() const {
    return duration_;
}

// Lay chi so dap an da chon; -1 neu chua chon.
int Quiz::Picked() const {
    return picked_;
}
