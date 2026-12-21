#include "PhysicsNotebook.h"
#include <fstream>

using namespace std;

// Moi dong luu ket qua va de bai. Khi mo lai, lay cong thuc tu QuestionBank.
PhysicsNotebook::PhysicsNotebook(const QuestionBank& bank, const string& path) : path_(path) {
    ifstream input(path_);
    string line;
    while (getline(input, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.size() < 3 || line[1] != '\t') {
            continue;
        }
        const Question* question = bank.FindByPrompt(line.substr(2));
        if (question == nullptr) {
            continue;
        }
        if (line[0] == 'C') {
            UpdatePage(*question, StudyResult::Correct);
        }
        if (line[0] == 'W') {
            UpdatePage(*question, StudyResult::Wrong);
        }
        if (line[0] == 'T') {
            UpdatePage(*question, StudyResult::Timeout);
        }
    }
}

void PhysicsNotebook::UpdatePage(const Question& question, StudyResult result) {
    // Chuyen trang vua gap xuong cuoi de khi mo so luon thay trang moi nhat.
    NotebookPage page;
    page.question = question;
    for (int i = 0; i < Count(); ++i) {
        if (pages_[i].question.prompt == question.prompt) {
            page = pages_[i];
            pages_.erase(pages_.begin() + i);
            break;
        }
    }
    page.latest = result;
    if (result == StudyResult::Correct) {
        ++page.correct;
    } else {
        ++page.missed;
    }
    pages_.push_back(page);
}

// Cap nhat so tay trong bo nho truoc, sau do ghi noi ket qua de doc lai lan sau.
void PhysicsNotebook::Record(const Question& question, StudyResult result) {
    UpdatePage(question, result);
    char mark = 'C';
    if (result == StudyResult::Wrong) {
        mark = 'W';
    }
    if (result == StudyResult::Timeout) {
        mark = 'T';
    }
    ofstream output(path_, ios::app);
    output << mark << '\t' << question.prompt << '\n';
    output.close();
    if (!output) {
        writeFailed_ = true;
    }
}

int PhysicsNotebook::Count() const {
    return static_cast<int>(pages_.size());
}
const NotebookPage& PhysicsNotebook::Page(int index) const {
    return pages_.at(index);
}
bool PhysicsNotebook::WriteFailed() const {
    return writeFailed_;
}
