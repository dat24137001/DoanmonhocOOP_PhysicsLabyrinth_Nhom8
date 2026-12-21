// Quiz.h - Quiz quan ly mot cau hoi; QuestionBank cung cap du lieu.
#ifndef QUIZ_H
#define QUIZ_H
#include "QuestionBank.h"

enum class QuizResult { Pending, Correct, Wrong };
class Quiz {
private:
    Question question_; // noi dung cau hoi hien tai
    float remaining_ = 25.0f; // so giay con lai
    float duration_ = 25.0f; // thoi gian ban dau
    QuizResult result_ = QuizResult::Pending;
    bool hidden_[4] = {false, false, false, false}; // dap an bi 50:50 an di
    int picked_ = -1; // chi so dap an da chon, -1 neu chua chon
    bool skipped_ = false; // da dung Skip

public:
    // Nhom ham thay doi trang thai cau hoi.
    void Start(const Question& question, float seconds);
    void Update(float deltaTime);
    void Answer(int index);
    bool FiftyFifty();
    bool Skip();
    // Getter const: chi doc trang thai, khong thay doi doi tuong.
    const Question& Current() const;
    bool Hidden(int index) const;
    bool Answered() const;
    bool Skipped() const;
    QuizResult Result() const;
    float Remaining() const;
    float Duration() const;
    int Picked() const;
};

#endif // QUIZ_H
