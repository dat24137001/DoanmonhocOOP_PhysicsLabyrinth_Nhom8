// QuestionBank.h - Question chua du lieu; QuestionBank chon cau hoi theo level.
#ifndef QUESTIONBANK_H
#define QUESTIONBANK_H
#include <random>
#include <string>
#include <vector>

struct Question {
    std::string prompt; // de bai
    std::string options[4]; // bon phuong an A, B, C, D
    int correctIndex = 0; // chi so dap an dung tu 0 den 3
    std::string topic; // chu de vat ly
    std::string formula; // cong thuc goi y
    std::string explanation; // loi giai hien sau khi tra loi
    int difficulty = 1; // do kho tu 1 den 4
};
class QuestionBank {
private:
    std::vector<Question> questions_; // vector chua toan bo cau hoi
    std::mt19937 rng_; // bo sinh so ngau nhien
    std::vector<int> used_; // chi so cac cau da chon trong chu ky

public:
    QuestionBank();
    // Chon mot cau co difficulty <= level va chua dung trong chu ky.
    Question Next(int level);
    void StartLevel(unsigned seed) { rng_.seed(seed); used_.clear(); }
    const Question* FindByPrompt(const std::string& prompt) const;
    int Count() const;
    const std::vector<Question>& All() const { return questions_; }
};

#endif // QUESTIONBANK_H
