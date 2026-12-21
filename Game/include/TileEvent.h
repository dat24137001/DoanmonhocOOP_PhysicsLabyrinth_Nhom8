// TileEvent.h - Lop cha truu tuong TileEvent, lop con ghi de Kind va OnEnter (da hinh).
#ifndef TILEEVENT_H
#define TILEEVENT_H
#include <string>
class Player;

enum class TileKind { Empty, Trap, Medkit, Supply, Checkpoint, Portal, Boss };
struct EventResult {
    std::string message; // thong bao tra ve Game
    int damage = 0; // sat thuong Game can xu ly
    bool checkpoint = false; // yeu cau luu diem hoi sinh
    bool portal = false; // yeu cau dich chuyen
    bool helpReward = false; // yeu cau thuong mot luot tro giup
};

// Moi loai o co mot cach xu ly rieng khi nhan vat buoc vao.
class TileEvent {
public:
    // Destructor ao bao dam giai phong dung lop con qua TileEvent*.
    // Kind va OnEnter la ham ao thuan tuy, lop con phai ghi de.
    virtual ~TileEvent();
    virtual TileKind Kind() const = 0;
    virtual EventResult OnEnter(Player& player) = 0;
};
class TrapEvent : public TileEvent {
public:
    TileKind Kind() const override;
    EventResult OnEnter(Player& player) override;
};
class MedkitEvent : public TileEvent {
public:
    TileKind Kind() const override;
    EventResult OnEnter(Player& player) override;
};
class SupplyEvent : public TileEvent {
public:
    TileKind Kind() const override;
    EventResult OnEnter(Player& player) override;
};
class CheckpointEvent : public TileEvent {
public:
    TileKind Kind() const override;
    EventResult OnEnter(Player& player) override;
};
class PortalEvent : public TileEvent {
public:
    TileKind Kind() const override;
    EventResult OnEnter(Player& player) override;
};
class BossEvent : public TileEvent {
public:
    TileKind Kind() const override;
    EventResult OnEnter(Player& player) override;
};

#endif // TILEEVENT_H
