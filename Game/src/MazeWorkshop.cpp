#include "Maze.h"
#include <queue>

namespace {
const int dr[] = {-1, 0, 1, 0};
const int dc[] = {0, 1, 0, -1};

// Ma 0 la hanh lang, 1..6 giong TileKind. Ma 7 dung rieng cho vung tin hieu.
TileEvent* CreateEvent(int id) {
    switch (id) {
    case 1:
        return new TrapEvent();
    case 2:
        return new MedkitEvent();
    case 3:
        return new SupplyEvent();
    case 4:
        return new CheckpointEvent();
    case 5:
        return new PortalEvent();
    case 6:
        return new BossEvent();
    default:
        return nullptr;
    }
}
} // namespace

// Khong cho ve de len cong, boss, diem dau va dich.
// Chi Maze moi co quyen xoa va thay con tro su kien cua mot o.
bool Maze::Paint(int r, int c, int brush) {
    if (!Inside(r, c) || (r == 0 && c == 0) || IsExitCell(r, c)) return false;
    if ((brush < 0 || brush > 4) && !(brush == 7 && size_ > 6)) return false;
    auto& cell = At(r, c);
    if (cell.event &&
        (cell.event->Kind() == TileKind::Portal || cell.event->Kind() == TileKind::Boss))
        return false;
    delete cell.event;
    cell.event = CreateEvent(brush);
    cell.encounterZone = brush == 7;
    return true;
}

// BFS thu ca buoc dich chuyen bat buoc. Neu di vao A thi buoc tiep theo
// phai xet tu B. Chi dem so o lien thong hinh hoc co the bo sot ngo cut nay.
bool Maze::CanEscape(int row, int col) const {
    if (!Inside(row, col)) return false;
    bool seen[12][12] = {};
    std::queue<std::pair<int, int>> q;
    q.push({row, col});
    seen[row][col] = true;
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        if (IsExitCell(r, c)) return true;
        for (int d = 0; d < 4; ++d) {
            int y = r + dr[d], x = c + dc[d];
            if (!Inside(y, x) || At(r, c).wall[d]) continue;
            auto other = OtherPortal(y, x);
            if (Inside(other.first, other.second)) {
                y = other.first;
                x = other.second;
            }
            if (!seen[y][x]) {
                seen[y][x] = true;
                q.push({y, x});
            }
        }
    }
    return false;
}
bool Maze::ToggleWall(int r, int c, int d) {
    if (!Inside(r, c) || d < 0 || d > 3 || !Inside(r + dr[d], c + dc[d])) return false;
    if (At(r, c).wall[d])
        Open(r, c, d);
    else {
        Close(r, c, d);
        // Hoan tac neu viec dong tuong lam co phong bi co lap.
        if (ReachableCount() != size_ * size_ || !CanEscape()) {
            Open(r, c, d);
            return false;
        }
    }
    return true;
}

// Moi o gom 4 ky tu: tuong, duong da di, trang thai, loai su kien.
// Dung chu A..P de ghi 4 bit duoi dang van ban, khong ghi dia chi con tro.
std::string Maze::Snapshot() const {
    std::string data;
    data.reserve(4 * size_ * size_);
    for (int r = 0; r < size_; ++r)
        for (int c = 0; c < size_; ++c) {
            const auto& cell = At(r, c);
            int walls = 0, trail = 0;
            for (int d = 0; d < 4; ++d) {
                if (cell.wall[d]) walls |= 1 << d;
                if (cell.trail[d]) trail |= 1 << d;
            }
            data += char('A' + walls);
            data += char('A' + trail);
            data += char('A' + cell.seen + 2 * cell.visited + 4 * cell.HasAnswer() +
                         8 * cell.encounterZone);
            data += char('0' + (cell.event ? int(cell.event->Kind()) : 0));
        }
    return data;
}

// Doc vao mang tam truoc. Neu du lieu sai, ban do dang choi van nguyen ven.
// Van doc duoc ban ghi tu phien ban cu. Vet di phai doi xung o hai phia.
bool Maze::Restore(int level, const std::string& data, bool replay) {
    if (level < 1 || level > 4) return false;
    const int n = 4 + 2 * level;
    if (data.size() != static_cast<std::size_t>(4 * n * n)) return false;
    MazeCell decoded[12][12];
    int portals = 0, bosses = 0;
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            int i = 4 * (r * n + c);
            for (int j = 0; j < 3; ++j)
                if (data[i + j] < 'A' || data[i + j] > 'P') return false;
            int kind = data[i + 3] - '0', flags = data[i + 2] - 'A';
            const bool exit = r == n - 1 && c == n - 1;
            if (kind < 0 || kind > 6 || (kind && ((r == 0 && c == 0) || exit))) return false;
            if (kind == 5 && (level < 3 || ++portals > 2)) return false;
            if (kind == 6 && (level != 4 || ++bosses > 1)) return false;
            if (!replay && (data[i + 1] != 'A' || (flags & 6))) return false;
            auto& cell = decoded[r][c];
            cell.seen = flags & 1;
            cell.visited = flags & 2;
            cell.answeredAt = (flags & 4) ? 0.f : -1.f;
            cell.encounterZone = flags & 8;
            for (int d = 0; d < 4; ++d) {
                cell.wall[d] = (data[i] - 'A') & (1 << d);
                cell.trail[d] = (data[i + 1] - 'A') & (1 << d);
                int y = r + dr[d], x = c + dc[d];
                if (y < 0 || y >= n || x < 0 || x >= n) {
                    if (cell.trail[d]) return false;
                    if (!cell.wall[d] && !(replay && exit && d == 1)) return false;
                } else if (d == 0 || d == 3) {
                    const auto& other = decoded[y][x];
                    int opposite = (d + 2) % 4;
                    if (cell.wall[d] != other.wall[opposite] ||
                        cell.trail[d] != other.trail[opposite]) return false;
                }
            }
        }
    }
    if (portals == 1) return false;

    // Creator can kiem tra them duong thoat qua cong. Chi thu tren ban sao
    // de neu BFS that bai, cac su kien va duong di cu khong bi xoa.
    if (!replay) {
        Maze test;
        if (!test.Restore(level, data, true) || test.ReachableCount() != n * n ||
            !test.CanEscape()) return false;
    }

    ClearCells();
    size_ = n;
    ChooseExit();
    portalA_ = portalB_ = bossCell_ = {-1, -1};
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            auto& cell = At(r, c);
            cell = decoded[r][c];
            int kind = data[4 * (r * n + c) + 3] - '0';
            cell.event = CreateEvent(kind);
            if (kind == 5) {
                if (portalA_.first == -1)
                    portalA_ = {r, c};
                else
                    portalB_ = {r, c};
            }
            if (kind == 6) bossCell_ = {r, c};
        }
    }
    exitBroken_ = !At(exitRow_, exitCol_).wall[exitDirection_];
    return true;
}
