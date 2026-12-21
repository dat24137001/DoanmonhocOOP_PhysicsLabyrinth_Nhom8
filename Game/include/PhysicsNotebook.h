#ifndef PHYSICS_NOTEBOOK_H
#define PHYSICS_NOTEBOOK_H

#include "QuestionBank.h"
#include <string>
#include <vector>

enum class StudyResult { Correct, Wrong, Timeout };

// Moi de bai chi co mot trang, gom so lan dung, so lan lo va ket qua gan nhat.
struct NotebookPage {
    Question question;
    int correct = 0;
    int missed = 0; // So lan tra loi sai hoac het gio.
    StudyResult latest = StudyResult::Correct;
};

class PhysicsNotebook {
  private:
    std::vector<NotebookPage> pages_;
    std::string path_;
    bool writeFailed_ = false;
    void UpdatePage(const Question& question, StudyResult result);

  public:
    PhysicsNotebook(const QuestionBank& bank, const std::string& path);
    void Record(const Question& question, StudyResult result);
    int Count() const;
    const NotebookPage& Page(int index) const;
    bool WriteFailed() const;
};

#endif
