#include "Workshop.h"
#include "Maze.h"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <string_view>
using namespace std;

namespace {
// Ghi file tam truoc. Neu het dung luong thi ban truoc van con nguyen.
bool Commit(ofstream& out, const string& path) {
    out.close();
    error_code error;
    if (out) filesystem::rename(path + ".tmp", path, error);
    if (out && !error) return true;
    filesystem::remove(path + ".tmp", error);
    return false;
}
bool Printable(const string& s, size_t limit) {
    if (s.size() > limit || s.find_first_not_of(' ') == string::npos) return false;
    for (unsigned char ch : s)
        if (ch < 32 || ch > 126) return false;
    return true;
}
// Hai dap an chi khac khoang trang o dau va cuoi van la mot.
string_view Trim(string_view s) {
    auto start = s.find_first_not_of(' ');
    if (start == string_view::npos) return {};
    return s.substr(start, s.find_last_not_of(' ') - start + 1);
}
} // namespace
bool Course::Valid(const Question& q) {
    if (q.correctIndex < 0 || q.correctIndex > 3 || !Printable(q.prompt, 90) ||
        !Printable(q.explanation, 54) || !Printable(q.formula, 36))
        return false;
    for (int i = 0; i < 4; ++i) {
        if (!Printable(q.options[i], 24)) return false;
        for (int j = 0; j < i; ++j)
            if (Trim(q.options[i]) == Trim(q.options[j])) return false;
    }
    return true;
}
// De tu soan co bo cau hoi rieng. Doi nguon khong xoa cau da soan.
vector<Question> Course::Deck(const QuestionBank& bank) const {
    if (topic == "MY QUESTIONS") return questions;
    vector<Question> selected;
    for (const auto& q : bank.All())
        if (q.difficulty <= level && (topic == "ALL" || q.topic == topic))
            selected.push_back(q);
    return selected;
}
bool Course::Write(ostream& out) const {
    out << "PL_MAP_1 " << level << ' ' << seed << ' ' << custom << ' ' << seconds << ' '
        << quoted(topic) << '\n';
    out << layout << '\n' << questions.size() << '\n';
    for (const auto& q : questions) {
        out << quoted(q.prompt);
        for (const auto& a : q.options)
            out << ' ' << quoted(a);
        out << ' ' << q.correctIndex << ' ' << quoted(q.formula) << ' ' << quoted(q.explanation)
            << '\n';
    }
    return bool(out);
}
bool Course::Read(istream& in, const QuestionBank& bank) {
    // Replay doc tiep tu cung luong, nen chi kiem tra cuoi file trong Load.
    Course draft;
    string tag;
    int count;
    if (!(in >> tag >> draft.level >> draft.seed >> draft.custom >> draft.seconds >>
          quoted(draft.topic) >> draft.layout >> count) || tag != "PL_MAP_1" ||
        draft.level < 1 || draft.level > 4 || draft.seconds < 10 || draft.seconds > 90 ||
        count < 0 || count > 20) return false;
    Maze check;
    if (!check.Restore(draft.level, draft.layout)) return false;
    draft.questions.resize(count);
    for (auto& q : draft.questions) {
        in >> quoted(q.prompt);
        for (auto& a : q.options)
            in >> quoted(a);
        in >> q.correctIndex >> quoted(q.formula) >> quoted(q.explanation);
        q.topic = "CUSTOM";
        if (!in || !Valid(q)) return false;
    }
    if (draft.Deck(bank).empty()) {
        // Mot so slot cu luu chu de qua kho so voi level da chon.
        if (draft.topic == "MY QUESTIONS") return false;
        bool known = false;
        for (const auto& q : bank.All())
            if (q.topic == draft.topic) known = true;
        if (!known) return false;
        draft.topic = "ALL";
    }
    *this = std::move(draft);
    return true;
}
bool Course::Save(const string& path) const {
    ofstream out(path + ".tmp");
    Write(out);
    return Commit(out, path);
}
bool Course::Load(const string& path, const QuestionBank& bank) {
    ifstream in(path, ios::ate);
    if (!in || in.tellg() > 65536) return false;
    in.seekg(0);
    Course temp;
    if (!temp.Read(in, bank) || !temp.custom || !(in >> ws).eof()) return false;
    *this = std::move(temp);
    return true;
}

// Ghi ca ban do ban dau de nguoi choi van dua voi Ghost neu sau do da sua slot.
bool Replay::Save(const string& path) const {
    if (log.empty()) return false;
    ofstream out(path + ".tmp");
    course.Write(out);
    out << "PL_RUN_1 " << log.size() << '\n' << setprecision(9);
    for (const auto& m : log) {
        out << m.time << ' ' << m.row << ' ' << m.col << ' ' << m.enemyRow << ' ' << m.enemyCol << ' '
            << m.hp << ' ' << m.score << ' ' << m.steps << ' ' << quoted(m.note) << ' ' << m.map
            << '\n';
    }
    // Ghi them o cuoi de ban game cu van doc duoc phan hanh trinh.
    if (quizSeed != 0) out << "QUIZ_SEED " << quizSeed << '\n';
    return Commit(out, path);
}
bool Replay::Load(const string& path, const QuestionBank& bank) {
    ifstream in(path, ios::ate);
    if (!in || in.tellg() > 16 * 1024 * 1024) return false;
    in.seekg(0);
    Replay temp;
    string tag;
    int count;
    if (!temp.course.Read(in, bank) || !(in >> tag >> count) || tag != "PL_RUN_1" || count < 1 ||
        count > 16000)
        return false;
    Maze check;
    for (int i = 0; i < count; ++i) {
        Moment m;
        if (!(in >> m.time >> m.row >> m.col >> m.enemyRow >> m.enemyCol >> m.hp >> m.score >>
              m.steps >> quoted(m.note) >> m.map))
            return false;
        if (!isfinite(m.time) || m.time < temp.Duration() || m.time > 10000000 || m.hp < 0 ||
            m.hp > 5 || m.score < 0 || m.steps < 0 || !Printable(m.note, 160) ||
            !check.Restore(temp.course.level, m.map, true) || !check.Inside(m.row, m.col) ||
            (!check.Inside(m.enemyRow, m.enemyCol) && !(m.enemyRow == -1 && m.enemyCol == -1)))
            return false;
        // Hai ban do da qua Restore nen cung kich thuoc. Ky tu dau cua
        // moi nhom 4 ky tu ghi tuong. Khong so vet di, vat pham va tam nhin.
        // O cuoi duoc phep mo tuong phia dong (bit 1) de thoat qua cua E.
        if (temp.fixedWalls) {
            for (size_t j = 0; j < m.map.size(); j += 4) {
                int changed = (m.map[j] - 'A') ^ (temp.course.layout[j] - 'A');
                if (j + 4 == m.map.size()) changed &= ~(1 << 1);
                if (changed != 0) {
                    temp.fixedWalls = false;
                    break;
                }
            }
        }
        temp.log.push_back(std::move(m));
    }
    // Tep PL_RUN_1 tao tu ban truoc khong co dong nay.
    if (!(in >> ws).eof()) {
        if (!(in >> tag) || tag != "QUIZ_SEED" || !(in >> temp.quizSeed) ||
            temp.quizSeed == 0 || !(in >> ws).eof()) return false;
    }
    *this = std::move(temp);
    return true;
}
// Mot so su kien xay ra cung luc. Khi tua toi, lay trang thai sau cung tai moc do.
int Replay::IndexAt(float time) const {
    auto next = upper_bound(log.begin(), log.end(), time,
                            [](float t, const Moment& m) { return t < m.time; });
    return max(0, int(next - log.begin()) - 1);
}
