// HelpItem.cpp - Cai dat lop cha HelpItem, 4 lop con va kho tro giup.
#include "HelpItem.h"
#include "Quiz.h"
#include "Maze.h"
#include <random>
#include <stdexcept>

// Destructor ao: lop cha khong so huu bo nho dong rieng.
HelpItem::~HelpItem() {
}

// Chi tru luot sau khi Apply cua lop con thuc hien thanh cong.
bool HelpItem::Use(HelpContext& context) {
    if (charges_ <= 0) {
        return false;
    }
    // Apply la ham ao: chon dung ham cua lop con theo doi tuong thuc.
    bool success = Apply(context);
    if (!success) {
        return false;
    }
    // Chi tru luot khi tro giup thanh cong.
    charges_ = charges_ - 1;
    return true;
}

// Kiem tra con tro Quiz va goi ham an hai dap an sai.
bool FiftyHelp::Apply(HelpContext& context) {
    if (context.quiz == nullptr) {
        return false;
    }
    return context.quiz->FiftyFifty();
}

// Bat la chan neu chua bat; khong ton luot khi la chan dang hoat dong.
bool ShieldHelp::Apply(HelpContext& context) {
    if (context.shieldActive == nullptr) {
        return false;
    }
    // Neu la chan dang bat thi khong ton them luot.
    if (*context.shieldActive == true) {
        return false;
    }
    *context.shieldActive = true;
    return true;
}

// Kiem tra Quiz ton tai roi yeu cau bo qua cau hoi.
bool SkipHelp::Apply(HelpContext& context) {
    if (context.quiz == nullptr) {
        return false;
    }
    return context.quiz->Skip();
}

// Kiem tra Maze/toa do, sau do mo suong mu ban kinh 3.
bool RadarHelp::Apply(HelpContext& context) {
    if (context.maze == nullptr) {
        return false;
    }
    if (!context.maze->Inside(context.row, context.col)) {
        return false;
    }
    return context.maze->Reveal(context.row, context.col, 3);
}

// Constructor cap phat bon doi tuong; destructor giai phong chung.
HelpInventory::HelpInventory() {
    Reset();
}

// Destructor xoa cac doi tuong con qua con tro lop cha.
HelpInventory::~HelpInventory() {
    ClearItems();
}

// Duyet mang con tro, delete tung doi tuong va gan nullptr.
void HelpInventory::ClearItems() {
    for (int i = 0; i < 4; i++) {
        delete items_[i];
        items_[i] = nullptr;
    }
}

// Xoa vat pham cu roi tao 50:50, Shield, Skip va Radar moi.
void HelpInventory::Reset() {
    ClearItems();
    radarUnlocked_ = false;
    // Cap phat lop con, luu dia chi bang con tro lop cha nhu bai Document* ds[].
    items_[0] = new FiftyHelp();
    items_[1] = new ShieldHelp();
    items_[2] = new SkipHelp();
    items_[3] = new RadarHelp();
}
// Doi enum thanh chi so mang; tra tham chieu chi doc.
const HelpItem& HelpInventory::Get(HelpType type) const {
    // Ep enum class ve int de truy cap mang 4 phan tu.
    int index = static_cast<int>(type);
    if (index < 0 || index >= 4) {
        throw std::out_of_range("Invalid help type");
    }
    return *items_[index];
}

// Chon phan tu tuong ung va goi Use; Apply duoc goi da hinh.
bool HelpInventory::Activate(HelpType type, HelpContext& context) {
    // Ep enum class ve int de truy cap mang 4 phan tu.
    int index = static_cast<int>(type);
    if (index < 0 || index >= 4) {
        return false;
    }
    return items_[index]->Use(context);
}

void HelpInventory::Grant(HelpType type) {
    int index = static_cast<int>(type);
    if (index >= 0 && index < 4) items_[index]->Add();
}

// Chon ngau nhien mot loai tro giup dang mo khoa va tang luot.
void HelpInventory::AwardRandom(unsigned seed) {
    // Di cung lo trinh voi Ghost thi nhan cung vat pham o cung buoc.
    std::mt19937 generator(seed);
    // Level 1 chua co Radar: khong duoc nhat ngau nhien vat pham bi khoa.
    int lastIndex = 2;
    if (radarUnlocked_) {
        lastIndex = 3;
    }
    // Chon deu trong cac loai da mo khoa.
    std::uniform_int_distribution<int> choose(0, lastIndex);
    int index = choose(generator);
    items_[index]->Add();
}

// Cap 3 luot Radar dung mot lan cho moi luot choi.
void HelpInventory::UnlockRadar() {
    // Chi goi mot lan cho moi luot choi, luc vao level 2 tro len.
    if (!radarUnlocked_) {
        items_[3]->Add(3);
        radarUnlocked_ = true;
    }
}

// Constructor lop cha nhan so luot ban dau.
HelpItem::HelpItem(int charges) : charges_(charges) {
}

// Lay so luot con lai cua tro giup.
int HelpItem::Charges() const {
    return charges_;
}

// Cong them so luot duoc thuong.
void HelpItem::Add(int charges) {
    charges_ = charges_ + charges;
}

// Constructor lop con goi HelpItem(3).
FiftyHelp::FiftyHelp() : HelpItem(3) {
}

// Tra ma loai tro giup de quan ly trong mang.
HelpType FiftyHelp::Type() const {
    return HelpType::Fifty;
}

// Tra chuoi ten de hien tren nut.
const char* FiftyHelp::Name() const {
    return "50:50";
}

// Tra mo ta ngan ve cong dung tro giup.
const char* FiftyHelp::Description() const {
    return "REMOVE 2 WRONG ANSWERS";
}

// Constructor lop con goi HelpItem(2).
ShieldHelp::ShieldHelp() : HelpItem(2) {
}

// Tra ma loai tro giup de quan ly trong mang.
HelpType ShieldHelp::Type() const {
    return HelpType::Shield;
}

// Tra chuoi ten de hien tren nut.
const char* ShieldHelp::Name() const {
    return "SHIELD";
}

// Tra mo ta ngan ve cong dung tro giup.
const char* ShieldHelp::Description() const {
    return "BLOCK 1 DAMAGE";
}

// Constructor lop con goi HelpItem(1).
SkipHelp::SkipHelp() : HelpItem(1) {
}

// Tra ma loai tro giup de quan ly trong mang.
HelpType SkipHelp::Type() const {
    return HelpType::Skip;
}

// Tra chuoi ten de hien tren nut.
const char* SkipHelp::Name() const {
    return "SKIP";
}

// Tra mo ta ngan ve cong dung tro giup.
const char* SkipHelp::Description() const {
    return "PASS CURRENT QUESTION";
}

// Constructor lop con goi HelpItem(0); Radar mo sau.
RadarHelp::RadarHelp() : HelpItem(0) {
}

// Tra ma loai tro giup de quan ly trong mang.
HelpType RadarHelp::Type() const {
    return HelpType::Radar;
}

// Tra chuoi ten de hien tren nut.
const char* RadarHelp::Name() const {
    return "RADAR";
}

// Tra mo ta ngan ve cong dung tro giup.
const char* RadarHelp::Description() const {
    return "REVEAL NEARBY MAZE ROOMS";
}
