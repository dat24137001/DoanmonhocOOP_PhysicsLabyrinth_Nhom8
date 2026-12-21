// HelpItem.h - Lop cha truu tuong HelpItem va cac lop con, tuong tu Document/Book trong lab.
#ifndef HELPITEM_H
#define HELPITEM_H
class Maze;
class Quiz;

enum class HelpType { Fifty = 0, Shield = 1, Skip = 2, Radar = 3 };
struct HelpContext {
    Quiz* quiz = nullptr; // con tro den cau hoi hien tai, co the nullptr
    bool* shieldActive = nullptr; // con tro den bien la chan cua Game
    Maze* maze = nullptr; // con tro den me cung khi duoc dung Radar
    int row = 0; // hang nhan vat
    int col = 0; // cot nhan vat
};

class HelpItem {
protected:
    int charges_; // so luot con lai
    explicit HelpItem(int charges);

public:
    // Destructor ao de delete qua con tro HelpItem* goi dung destructor lop con.
    // Ham = 0 la ham ao thuan tuy; lop con bat buoc cai dat.
    virtual ~HelpItem();
    virtual HelpType Type() const = 0;
    virtual const char* Name() const = 0;
    virtual const char* Description() const = 0;
    virtual bool Apply(HelpContext& context) = 0;
    int Charges() const;
    bool Use(HelpContext& context);
    void Add(int charges = 1);
};
class FiftyHelp final : public HelpItem {
public:
    FiftyHelp();
    HelpType Type() const override;
    const char* Name() const override;
    const char* Description() const override;
    bool Apply(HelpContext& context) override;
};
class ShieldHelp final : public HelpItem {
public:
    ShieldHelp();
    HelpType Type() const override;
    const char* Name() const override;
    const char* Description() const override;
    bool Apply(HelpContext& context) override;
};
class SkipHelp final : public HelpItem {
public:
    SkipHelp();
    HelpType Type() const override;
    const char* Name() const override;
    const char* Description() const override;
    bool Apply(HelpContext& context) override;
};
class RadarHelp final : public HelpItem {
public:
    RadarHelp();
    HelpType Type() const override;
    const char* Name() const override;
    const char* Description() const override;
    bool Apply(HelpContext& context) override;
};
class HelpInventory {
private:
    // Mang con tro lop cha, tuong tu Document* ds[3] trong bai tuan 7.
    // HelpInventory so huu va giai phong bon doi tuong nay.
    HelpItem* items_[4] = {nullptr, nullptr, nullptr, nullptr}; // mang con tro lop cha, HelpInventory so huu
    void ClearItems();
    bool radarUnlocked_ = false; // co bao Radar da mo khoa

public:
    HelpInventory();
    ~HelpInventory();
    HelpInventory(const HelpInventory& other) = delete;
    HelpInventory& operator=(const HelpInventory& other) = delete;
    void Reset();
    const HelpItem& Get(HelpType type) const;
    bool Activate(HelpType type, HelpContext& context);
    // Them dung mot luot vao kho, khong kich hoat vat pham ngay.
    void Grant(HelpType type);
    void AwardRandom(unsigned seed);
    void UnlockRadar();
};

#endif // HELPITEM_H
