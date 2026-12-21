#pragma once
#include "QuestionBank.h"
#include <iosfwd>

// Ban thiet ke chua co duong di va diem. Ban da choi duoc luu rieng trong Replay.
struct Course {
    int level = 1;
    unsigned seed = 42;
    bool custom = true;
    int seconds = 30;
    std::string layout;
    std::string topic = "ALL";
    std::vector<Question> questions;
    bool Write(std::ostream& out) const;
    bool Read(std::istream& in, const QuestionBank& bank);
    bool Save(const std::string& path) const;
    bool Load(const std::string& path, const QuestionBank& bank);
    static bool Valid(const Question& q);
    std::vector<Question> Deck(const QuestionBank& bank) const;
};

// Chi ghi khi co su kien, khong luu anh tung khung hinh.
struct Moment {
    float time = 0;
    int row = 0, col = 0, enemyRow = -1, enemyCol = -1;
    int hp = 5, score = 0, steps = 0;
    std::string note, map;
};
struct Replay {
    Course course;
    std::vector<Moment> log;
    // Tach thu tu de khoi seed tao me cung. So 0 danh cho chien dich va file cu.
    unsigned quizSeed = 0;
    // Suy ra khi doc file, khong them truong vao dinh dang PL_RUN_1.
    bool fixedWalls = true;
    bool Save(const std::string& path) const;
    bool Load(const std::string& path, const QuestionBank& bank);
    int IndexAt(float time) const;
    bool Finished() const { return !log.empty() && log.back().note == "Sector cleared"; }
    float Duration() const { return log.empty() ? 0 : log.back().time; }
};
