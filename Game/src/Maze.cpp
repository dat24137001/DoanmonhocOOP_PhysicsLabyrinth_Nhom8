// Maze.cpp - Sinh me cung DFS, tim duong BFS, quan ly ma tran va su kien dong.
#include "Maze.h"
#include <algorithm>
#include <queue>
#include <stdexcept>
#include <cstdlib>

namespace {
// Mang do doi hang theo 4 huong N,E,S,W; COL_CHANGE tuong ung.
constexpr int ROW_CHANGE[4] = {-1, 0, 1, 0};
constexpr int COL_CHANGE[4] = {0, 1, 0, -1};
constexpr int OPPOSITE[4] = {2, 3, 0, 1};
} // namespace

// Constructor tao me cung mac dinh 6x6 voi seed 42.
Maze::Maze() {
    Generate(1, 42);
}

// Destructor giai phong tat ca TileEvent do Maze so huu.
Maze::~Maze() {
    ClearCells();
}

// Giai phong cac su kien truoc khi tao me cung moi.
// Xoa su kien cu va khoi phuc tat ca o trong ma tran toi da 12x12.
void Maze::ClearCells() {
    // Xoa buoc gan nhat moi khi tao lai ban do.
    lastTrailRow_ = -1;
    lastTrailCol_ = -1;
    lastTrailDirection_ = -1;
    for (int row = 0; row < 12; row++) {
        for (int col = 0; col < 12; col++) {
            // delete nullptr la hop le; sau delete phai xoa dia chi cu.
            delete cells_[row][col].event;
            cells_[row][col].event = nullptr;
            for (int direction = 0; direction < 4; direction++) {
                cells_[row][col].wall[direction] = true;
                cells_[row][col].trail[direction] = false;
            }
            cells_[row][col].seen = false;
            cells_[row][col].visited = false;
            cells_[row][col].answeredAt = -1.0f;
            cells_[row][col].encounterZone = false;
        }
    }
}
// Kiem tra toa do truoc khi truy cap ma tran, tranh vuot chi so.
bool Maze::Inside(int cellRow, int cellCol) const {
    if (cellRow < 0 || cellCol < 0) {
        return false;
    }
    if (cellRow >= size_ || cellCol >= size_) {
        return false;
    }
    return true;
}
// Tra tham chieu o trong ma tran; bao loi neu toa do khong hop le.
const MazeCell& Maze::At(int cellRow, int cellCol) const {
    if (!Inside(cellRow, cellCol)) {
        throw std::out_of_range("Maze cell is outside the board");
    }
    return cells_[cellRow][cellCol];
}

// Tra tham chieu o trong ma tran; bao loi neu toa do khong hop le.
MazeCell& Maze::At(int cellRow, int cellCol) {
    if (!Inside(cellRow, cellCol)) {
        throw std::out_of_range("Maze cell is outside the board");
    }
    return cells_[cellRow][cellCol];
}

// Mo loi di hai chieu: bo tuong o hien tai va tuong doi dien o ke.
void Maze::Open(int cellRow, int cellCol, int direction) {
    int nextRow = cellRow + ROW_CHANGE[direction];
    int nextCol = cellCol + COL_CHANGE[direction];
    if (!Inside(cellRow, cellCol) || !Inside(nextRow, nextCol)) {
        return;
    }
    // Tuong chung cua 2 o phai cap nhat o ca hai phia.
    int oppositeDirection = OPPOSITE[direction];
    cells_[cellRow][cellCol].wall[direction] = false;
    cells_[nextRow][nextCol].wall[oppositeDirection] = false;
}

// Dong loi di hai chieu de du lieu tuong hai o luon dong bo.
void Maze::Close(int cellRow, int cellCol, int direction) {
    int nextRow = cellRow + ROW_CHANGE[direction];
    int nextCol = cellCol + COL_CHANGE[direction];
    if (!Inside(cellRow, cellCol) || !Inside(nextRow, nextCol)) {
        return;
    }
    int oppositeDirection = OPPOSITE[direction];
    cells_[cellRow][cellCol].wall[direction] = true;
    cells_[nextRow][nextCol].wall[oppositeDirection] = true;
}
// Hai o phai nam trong map, ke nhau va khong co tuong chan.
bool Maze::CanMove(int cellRow, int cellCol, int nextRow, int nextCol) const {
    if (!Inside(cellRow, cellCol) || !Inside(nextRow, nextCol)) {
        return false;
    }
    for (int direction = 0; direction < 4; direction++) {
        int neighborRow = cellRow + ROW_CHANGE[direction];
        int neighborCol = cellCol + COL_CHANGE[direction];
        if (neighborRow == nextRow && neighborCol == nextCol) {
            bool hasWall = At(cellRow, cellCol).wall[direction];
            if (hasWall) {
                return false;
            }
            return true;
        }
    }
    return false;
}

// Ghi mot buoc di that su: chi chap nhan hai o ke nhau co loi di mo.
// Vi moi canh duoc luu tai hai o, danh dau ca hai huong doi dien.
bool Maze::RecordStep(int row, int col, int nextRow, int nextCol) {
    if (!CanMove(row, col, nextRow, nextCol)) {
        return false;
    }

    // Tim huong di tu o cu den o moi (Bac, Dong, Nam hoac Tay).
    for (int direction = 0; direction < 4; direction++) {
        int neighborRow = row + ROW_CHANGE[direction];
        int neighborCol = col + COL_CHANGE[direction];
        if (neighborRow == nextRow && neighborCol == nextCol) {
            int oppositeDirection = OPPOSITE[direction];
            cells_[row][col].trail[direction] = true;
            cells_[nextRow][nextCol].trail[oppositeDirection] = true;

            // Chi mot canh duoc xem la buoc gan nhat.
            lastTrailRow_ = row;
            lastTrailCol_ = col;
            lastTrailDirection_ = direction;
            return true;
        }
    }
    return false;
}

// Doc dau vet lich su, kiem tra chi so truoc khi truy cap mang.
bool Maze::HasTrail(int row, int col, int direction) const {
    if (!Inside(row, col)) {
        return false;
    }
    if (direction < 0 || direction >= 4) {
        return false;
    }
    return cells_[row][col].trail[direction];
}

// Hai o co the cung mo ta mot canh, nen kiem tra ca huong di va huong nguoc.
bool Maze::IsLatestTrail(int row, int col, int direction) const {
    if (!HasTrail(row, col, direction)) {
        return false;
    }
    if (lastTrailDirection_ < 0) {
        return false;
    }
    if (row == lastTrailRow_ && col == lastTrailCol_ && direction == lastTrailDirection_) {
        return true;
    }

    // Toa do dau con lai cua canh vua di qua.
    int endRow = lastTrailRow_ + ROW_CHANGE[lastTrailDirection_];
    int endCol = lastTrailCol_ + COL_CHANGE[lastTrailDirection_];
    int reverseDirection = OPPOSITE[lastTrailDirection_];
    if (row == endRow && col == endCol && direction == reverseDirection) {
        return true;
    }
    return false;
}

// Tao me cung lien thong bang DFS ngau nhien, sau do them su kien.
void Maze::Generate(int level, unsigned int seed) {
    const int sizes[] = {6, 8, 10, 12};
    if (level < 1) {
        level = 1;
    }
    if (level > 4) {
        level = 4;
    }
    size_ = sizes[level - 1];
    rng_.seed(seed);
    ClearCells();
    portalA_ = std::pair<int, int>(-1, -1);
    portalB_ = std::pair<int, int>(-1, -1);
    bossCell_ = std::pair<int, int>(-1, -1);
    exitRow_ = -1;
    exitCol_ = -1;
    exitDirection_ = 1;
    exitBroken_ = false;

    // Tao duong di bang DFS: tat ca cac o deu lien thong.
    // DFS: mang danh dau o da tham, ban dau toan false.
    bool used[12][12] = {};
    // Stack luu toa do duong dang duyet; back() la dinh stack.
    std::vector<std::pair<int, int>> stack;
    stack.push_back(std::pair<int, int>(0, 0));
    used[0][0] = true;
    while (!stack.empty()) {
        int cellRow = stack.back().first;
        int cellCol = stack.back().second;
        // Tim cac huong den o ke chua tham de chon ngau nhien.
        int directions[4];
        int directionCount = 0; // Toi da bon o lan can.
        for (int direction = 0; direction < 4; direction++) {
            int nextRow = cellRow + ROW_CHANGE[direction];
            int nextCol = cellCol + COL_CHANGE[direction];
            if (!Inside(nextRow, nextCol)) {
                continue;
            }
            if (used[nextRow][nextCol]) {
                continue;
            }
            directions[directionCount] = direction;
            directionCount = directionCount + 1;
        }
        // Khong con duong moi: quay lui bang pop_back().
        if (directionCount == 0) {
            stack.pop_back();
            continue;
        }
        // Chon mot phan tu trong danh sach huong hop le.
        int lastIndex = directionCount - 1;
        std::uniform_int_distribution<int> pick(0, lastIndex);
        int randomIndex = pick(rng_);
        int direction = directions[randomIndex];
        Open(cellRow, cellCol, direction);
        cellRow = cellRow + ROW_CHANGE[direction];
        cellCol = cellCol + COL_CHANGE[direction];
        used[cellRow][cellCol] = true;
        std::pair<int, int> nextCell(cellRow, cellCol);
        stack.push_back(nextCell);
    }
    // Mo mot so vong de robot va nguoi choi co nhieu lua chon.
    int loops = size_ * size_ / 8;
    if (level == 1) {
        loops = 3;
    }
    std::uniform_int_distribution<int> cellPick(0, size_ - 1);
    for (int i = 0; i < loops * 5; i++) {
        int cellRow = cellPick(rng_);
        int cellCol = cellPick(rng_);
        std::uniform_int_distribution<int> directionPick(0, 3);
        int direction = directionPick(rng_);
        int nextRow = cellRow + ROW_CHANGE[direction];
        int nextCol = cellCol + COL_CHANGE[direction];
        bool neighborExists = Inside(nextRow, nextCol);
        bool hasWall = At(cellRow, cellCol).wall[direction];
        if (neighborExists && hasWall) {
            Open(cellRow, cellCol, direction);
            loops = loops - 1;
            if (loops <= 0) {
                break;
            }
        }
    }
    At(0, 0).seen = true;
    int radius = 1;
    if (level == 1) {
        radius = 2;
    }
    Reveal(0, 0, radius);
    ChooseExit();
    PlaceEvents(level);
    PlaceEncounterZones(level);
    // Thu mo them loi canh portal neu cap cong lam dut duong den dich.
    if (!CanEscape()) {
        for (auto p : {portalA_, portalB_}) {
            for (int d = 0; d < 4 && !CanEscape(); ++d)
                Open(p.first, p.second, d);
        }
        // Duong di cu van duoc bao toan khi bo cap cong trong truong hop dac biet.
        if (!CanEscape()) {
            for (auto p : {portalA_, portalB_}) {
                auto& cell = At(p.first, p.second);
                delete cell.event;
                cell.event = nullptr;
            }
            portalA_ = portalB_ = {-1, -1};
        }
    }
}
// Lay danh sach o trong; loai Start, Exit va o da co su kien.
std::vector<std::pair<int, int>> Maze::AvailableCells() const {
    std::vector<std::pair<int, int>> result;
    for (int cellRow = 0; cellRow < size_; cellRow++) {
        for (int cellCol = 0; cellCol < size_; cellCol++) {
            if ((cellRow == 0 && cellCol == 0) || IsExitCell(cellRow, cellCol)) {
                continue;
            }
            if (!At(cellRow, cellCol).event) {
                std::pair<int, int> freeCell(cellRow, cellCol);
                result.push_back(freeCell);
            }
        }
    }
    return result;
}

// Xao tron danh sach o trong va dat bay, hoi mau, thuong, portal, boss.
void Maze::PlaceEvents(int level) {
    // Boss chi la thu thach phu, khong bat buoc de thoat.
    if (level == 4) {
        std::vector<std::pair<int, int>> path = ShortestPath(0, 0, exitRow_, exitCol_);
        if (path.size() >= 2) {
            bossCell_ = path[path.size() - 2];
            At(bossCell_.first, bossCell_.second).event = new BossEvent();
        }
    }

    std::vector<std::pair<int, int>> freeCells = AvailableCells();
    // Xao tron de su kien khong co vi tri co dinh qua cac luot choi.
    std::shuffle(freeCells.begin(), freeCells.end(), rng_);
    int freeCount = static_cast<int>(freeCells.size());
    int index = 0;
    int trapCount = 1;
    int medkitCount = 1;
    int supplyCount = 3;
    if (level >= 2) {
        trapCount = 3;
        medkitCount = 2;
        supplyCount = 4;
    }

    // Moi o so huu mot con tro lop cha. Tao doi tuong con bang new.
    for (int i = 0; i < trapCount && index < freeCount; i++) {
        int row = freeCells[index].first;
        int col = freeCells[index].second;
        At(row, col).event = new TrapEvent();
        index = index + 1;
    }
    for (int i = 0; i < medkitCount && index < freeCount; i++) {
        int row = freeCells[index].first;
        int col = freeCells[index].second;
        At(row, col).event = new MedkitEvent();
        index = index + 1;
    }
    if (index < freeCount) {
        int row = freeCells[index].first;
        int col = freeCells[index].second;
        At(row, col).event = new CheckpointEvent();
        index = index + 1;
    }
    for (int i = 0; i < supplyCount && index < freeCount; i++) {
        int row = freeCells[index].first;
        int col = freeCells[index].second;
        At(row, col).event = new SupplyEvent();
        index = index + 1;
    }
    if (level >= 3 && index + 1 < freeCount) {
        portalA_ = freeCells[index];
        index = index + 1;
        portalB_ = freeCells[index];
        At(portalA_.first, portalA_.second).event = new PortalEvent();
        At(portalB_.first, portalB_.second).event = new PortalEvent();
    }
}
// Level 1 hoi o moi chua tra loi, nen khong can danh dau vung tin hieu.
// Level 2-4: danh dau ~65% o hanh lang trong; chi o nay moi co encounter.
// Khong danh dau o bat dau, o E hay o co su kien de giao dien khong bi roi.
void Maze::PlaceEncounterZones(int level) {
    if (level == 1) {
        return;
    }
    std::vector<std::pair<int, int>> available = AvailableCells();
    std::shuffle(available.begin(), available.end(), rng_);
    const size_t count = available.size() * 65 / 100;
    for (size_t i = 0; i < count; i++) {
        int cellRow = available[i].first;
        int cellCol = available[i].second;
        At(cellRow, cellCol).encounterZone = true;
    }
}

// Mo suong mu theo khoang cach Manhattan |dr| + |dc|.
bool Maze::Reveal(int row, int col, int radius) {
    // Tra ve true khi Radar thuc su mo them it nhat mot o.
    bool changed = false;
    for (int cellRow = 0; cellRow < size_; cellRow++) {
        for (int cellCol = 0; cellCol < size_; cellCol++) {
            int rowDistance = std::abs(row - cellRow);
            int colDistance = std::abs(col - cellCol);
            int distance = rowDistance + colDistance;
            if (distance <= radius && !At(cellRow, cellCol).seen) {
                changed = true;
                At(cellRow, cellCol).seen = true;
            }
        }
    }
    return changed;
}
// BFS tim duong ngan nhat; luu o cha roi truy vet nguoc tu dich.
std::vector<std::pair<int, int>> Maze::ShortestPath(int startRow, int startCol, int targetRow,
                                                    int targetCol) const {
    std::vector<std::pair<int, int>> path;
    // Buoc 1: kiem tra hai dau cua duong di, tranh truy cap ngoai ma tran.
    if (!Inside(startRow, startCol)) {
        return path;
    }
    if (!Inside(targetRow, targetCol)) {
        return path;
    }

    // Hai mang 2 chieu luu toa do o cha. -1 nghia la chua den o nay.
    int parentRow[12][12];
    int parentCol[12][12];
    for (int row = 0; row < size_; row++) {
        for (int col = 0; col < size_; col++) {
            parentRow[row][col] = -1;
            parentCol[row][col] = -1;
        }
    }

    // Buoc 2: queue FIFO (vao truoc, ra truoc). Luu cap hang/cot cua o.
    std::queue<std::pair<int, int>> pendingCells;
    std::pair<int, int> startCell(startRow, startCol);
    pendingCells.push(startCell);
    parentRow[startRow][startCol] = startRow;
    parentCol[startRow][startCol] = startCol;

    // Buoc 3: lay tung o ra khoi queue va duyet 4 o lan can.
    while (!pendingCells.empty()) {
        std::pair<int, int> currentCell = pendingCells.front();
        pendingCells.pop();
        int currentRow = currentCell.first;
        int currentCol = currentCell.second;
        if (currentRow == targetRow && currentCol == targetCol) {
            break;
        }
        for (int direction = 0; direction < 4; direction++) {
            int nextRow = currentRow + ROW_CHANGE[direction];
            int nextCol = currentCol + COL_CHANGE[direction];
            if (!Inside(nextRow, nextCol)) {
                continue;
            }
            if (cells_[currentRow][currentCol].wall[direction]) {
                continue;
            }
            if (parentRow[nextRow][nextCol] != -1) {
                continue;
            }
            // Danh dau ngay khi dua vao queue de moi o chi duoc duyet mot lan.
            parentRow[nextRow][nextCol] = currentRow;
            parentCol[nextRow][nextCol] = currentCol;
            std::pair<int, int> nextCell(nextRow, nextCol);
            pendingCells.push(nextCell);
        }
    }

    // Buoc 4: neu dich chua co cha thi khong ton tai duong di.
    if (parentRow[targetRow][targetCol] == -1) {
        return path;
    }
    // Truy vet tu dich ve dau. Luu CA HAI toa do cha truoc khi gan lai.
    int row = targetRow;
    int col = targetCol;
    while (row != startRow || col != startCol) {
        std::pair<int, int> currentCell(row, col);
        path.push_back(currentCell);
        int previousRow = parentRow[row][col];
        int previousCol = parentCol[row][col];
        row = previousRow;
        col = previousCol;
    }
    path.push_back(startCell);
    // Dao thu tu de vector bat dau tu o xuat phat, ket thuc tai dich.
    std::reverse(path.begin(), path.end());
    return path;
}

// BFS dem so o co the den tu Start: dung mang bool 2 chieu thay cho ID 1 chieu.
int Maze::ReachableCount() const {
    bool visited[12][12] = {};
    std::queue<std::pair<int, int>> pendingCells;
    std::pair<int, int> startCell(0, 0);
    pendingCells.push(startCell);
    visited[0][0] = true;
    int total = 0;
    while (!pendingCells.empty()) {
        std::pair<int, int> currentCell = pendingCells.front();
        pendingCells.pop();
        int row = currentCell.first;
        int col = currentCell.second;
        total = total + 1;
        for (int direction = 0; direction < 4; direction++) {
            int nextRow = row + ROW_CHANGE[direction];
            int nextCol = col + COL_CHANGE[direction];
            if (!Inside(nextRow, nextCol)) {
                continue;
            }
            if (cells_[row][col].wall[direction]) {
                continue;
            }
            if (visited[nextRow][nextCol]) {
                continue;
            }
            visited[nextRow][nextCol] = true;
            std::pair<int, int> nextCell(nextRow, nextCol);
            pendingCells.push(nextCell);
        }
    }
    return total;
}

// Khi luu, hai cong co cung ma 5. So sanh hang roi cot de giu dung ten.
char Maze::PortalLabel(int row, int col) const {
    auto other = OtherPortal(row, col);
    if (!Inside(row, col) || !Inside(other.first, other.second)) return 0;
    return std::make_pair(row, col) < other ? 'A' : 'B';
}

// Tra toa do portal con lai; (-1,-1) neu khong dung o portal.
std::pair<int, int> Maze::OtherPortal(int cellRow, int cellCol) const {
    if (portalA_.first == cellRow && portalA_.second == cellCol) {
        return portalB_;
    }
    if (portalB_.first == cellRow && portalB_.second == cellCol) {
        return portalA_;
    }
    std::pair<int, int> notFound(-1, -1);
    return notFound;
}

// diem bat dau (0,0) noi bo = (1,1) tren man hinh.
// Diem ket thuc LUON o (N-1,N-1) noi bo = (N,N) tren man hinh.
// Dung tuong PHIA DONG cua o cuoi cung lam cua thoat duy nhat.
// DFS da ket noi moi o, nen nguoi choi luon co duong den goc duoi ben phai.
// Dat E o goc duoi phai va giu tuong phia Dong dong.
void Maze::ChooseExit() {
    exitRow_ = size_ - 1;
    exitCol_ = size_ - 1;
    exitDirection_ = 1; // EAST (phai) - pha tuong tai goc duoi ben phai.
    At(exitRow_, exitCol_).wall[exitDirection_] = true;
    exitBroken_ = false;
}

// Kiem tra dang dung o E va yeu cau di ra ngoai qua tuong thoat.
bool Maze::IsExitAttempt(int cellRow, int cellCol, int dr, int dc) const {
    if (!IsExitCell(cellRow, cellCol) || exitBroken_) {
        return false;
    }
    if (exitDirection_ == 1 && dr == 0 && dc == 1) {
        return true;
    }
    if (exitDirection_ == 2 && dr == 1 && dc == 0) {
        return true;
    }
    return false;
}

// Mo tuong thoat mot lan; Game goi sau khi tra loi dung.
bool Maze::BreakExitWall() {
    if (exitBroken_ || !Inside(exitRow_, exitCol_)) {
        return false;
    }
    At(exitRow_, exitCol_).wall[exitDirection_] = false;
    exitBroken_ = true;
    return true;
}

// Lay kich thuoc me cung dang su dung.
int Maze::Size() const {
    return size_;
}

// Hang bat dau luon bang 0.
int Maze::StartRow() const {
    return 0;
}

// Cot bat dau luon bang 0.
int Maze::StartCol() const {
    return 0;
}

// Lay hang o thoat.
int Maze::ExitRow() const {
    return exitRow_;
}

// Lay cot o thoat.
int Maze::ExitCol() const {
    return exitCol_;
}

// Lay huong tuong thoat (1 la Dong).
int Maze::ExitDirection() const {
    return exitDirection_;
}

// Kiem tra tuong thoat da bi pha chua.
bool Maze::ExitBroken() const {
    return exitBroken_;
}

// So sanh toa do voi o E.
bool Maze::IsExitCell(int cellRow, int cellCol) const {
    return cellRow == exitRow_ && cellCol == exitCol_;
}

// Lay toa do boss, hoac (-1,-1) neu khong co.
std::pair<int, int> Maze::BossPosition() const {
    return bossCell_;
}
