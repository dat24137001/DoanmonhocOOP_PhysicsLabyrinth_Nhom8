// Maze.h - Ma tran 12x12; moi o co 4 tuong va con tro su kien. Maze so huu event.
#ifndef MAZE_H
#define MAZE_H
#include "TileEvent.h"
#include <random>
#include <utility>
#include <vector>

struct MazeCell {
    bool wall[4] = {true, true, true,
                    true}; // 4 huong theo thu tu Bac, Dong, Nam, Tay; true la co tuong
    bool seen = false;     // o da duoc hien tren ban do
    // Gia tri am khi chua chon dap an. Thoi diem tra loi dung de ve hieu ung tren o.
    float answeredAt = -1.0f;
    bool HasAnswer() const { return answeredAt >= 0.0f; }
    bool visited = false; // nhan vat da buoc vao o
    // Tach o da nhin thay khoi o da dat chan hoac da chon dap an, ke ca dap an sai.
    bool IsNewForQuiz() const { return !visited && !HasAnswer(); }
    // 4 canh da di qua, cung thu tu voi wall: Bac, Dong, Nam, Tay.
    // Khac visited: chi noi hai o neu nguoi choi that su di qua canh chung.
    bool trail[4] = {false, false, false, false};
    // Vung nhieu tin hieu (giong bui co Pokemon): co the gap cau hoi khi vao.
    bool encounterZone = false; // o co xac suat gap cau hoi
    TileEvent* event = nullptr; // con tro lop cha, nullptr neu o trong
};

class Maze {
  private:
    int size_ = 6; // kich thuoc phan ma tran dang dung
    // Mang 2 chieu that; size_ quy dinh phan dang su dung.
    // Maze chiu trach nhiem delete moi event trong mang.
    MazeCell cells_[12][12]; // mang hai chieu co toi da 144 o
    // Luu canh vua di qua de to sang hon cac canh cu.
    int lastTrailRow_ = -1;
    int lastTrailCol_ = -1;
    int lastTrailDirection_ = -1;
    void ClearCells();
    std::mt19937 rng_;                     // bo sinh so ngau nhien
    std::pair<int, int> portalA_{-1, -1};  // toa do portal thu nhat
    std::pair<int, int> portalB_{-1, -1};  // toa do portal thu hai
    std::pair<int, int> bossCell_{-1, -1}; // toa do boss hoac (-1,-1)
    int exitRow_ = -1;                     // hang cua o dich
    int exitCol_ = -1;                     // cot cua o dich
    int exitDirection_ = 1;                // huong tuong thoat
    bool exitBroken_ = false;              // tuong thoat da mo hay chua
    void Open(int row, int col, int direction);
    void Close(int row, int col, int direction);
    std::vector<std::pair<int, int>> AvailableCells() const;
    void PlaceEvents(int level);
    void PlaceEncounterZones(int level);
    void ChooseExit();

  public:
    Maze();
    ~Maze();
    // Khong sao chep: hai Maze khong duoc cung so huu mot con tro event.
    Maze(const Maze& other) = delete;
    Maze& operator=(const Maze& other) = delete;
    void Generate(int level, unsigned int seed);
    int Size() const;
    // Bat dau tai (0,0) noi bo ~ (1,1) khi hien thi.
    // Dich LUON tai (size-1,size-1) noi bo ~ (N,N) khi hien thi.
    // Chien thang bang cach pha buc tuong PHIA PHAI cua o dich.
    int StartRow() const;
    int StartCol() const;
    int ExitRow() const;
    int ExitCol() const;
    int ExitDirection() const;
    bool ExitBroken() const;
    bool IsExitCell(int row, int col) const;
    bool IsExitAttempt(int row, int col, int rowChange, int colChange) const;
    bool BreakExitWall();
    bool Inside(int row, int col) const;
    bool CanMove(int row, int col, int nextRow, int nextCol) const;
    // Chi ghi duong di sau khi buoc di hop le duoc chap nhan.
    bool RecordStep(int row, int col, int nextRow, int nextCol);
    // Doc lich su canh da di qua; khong co nghia la canh hien dang mo.
    bool HasTrail(int row, int col, int direction) const;
    // Kiem tra canh co phai buoc di gan nhat hay khong.
    bool IsLatestTrail(int row, int col, int direction) const;
    const MazeCell& At(int row, int col) const;
    MazeCell& At(int row, int col);
    bool Reveal(int row, int col, int radius);
    std::vector<std::pair<int, int>> ShortestPath(int startRow, int startCol, int targetRow,
                                                  int targetCol) const;
    // Cong co toa do nho hon la A de nhan van dung khi doc Replay.
    char PortalLabel(int row, int col) const;
    std::pair<int, int> OtherPortal(int row, int col) const;
    std::pair<int, int> BossPosition() const;
    int ReachableCount() const;
    // Du lieu dung chung giua ban thiet ke va cac moc phat lai.
    std::string Snapshot() const;
    bool Restore(int level, const std::string& data, bool replay = false);
    bool Paint(int row, int col, int brush);
    bool ToggleWall(int row, int col, int direction);
    bool CanEscape(int row = 0, int col = 0) const;
};

#endif // MAZE_H
