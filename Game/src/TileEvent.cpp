// TileEvent.cpp - Moi lop con ghi de OnEnter de tao hanh vi rieng khi buoc vao o.
#include "TileEvent.h"
#include "Player.h"

// Destructor ao de delete TileEvent* huy dung doi tuong lop con.
TileEvent::~TileEvent() {
}

// Tra sat thuong 1 HP; Game xu ly Shield va HP.
EventResult TrapEvent::OnEnter(Player&) {
    EventResult result;
    result.message = "SECURITY TRAP! -1 HP";
    result.damage = 1;
    return result;
}

// Goi Player::Heal(1) va tra thong bao hoi mau.
EventResult MedkitEvent::OnEnter(Player& player) {
    int before = player.HP();
    player.Heal(1);
    EventResult result;
    result.message = player.HP() == before ? "MEDKIT FOUND: HP ALREADY FULL" : "MEDKIT FOUND: +1 HP";
    return result;
}

// Bao Game tang mot luot tro giup ngau nhien.
EventResult SupplyEvent::OnEnter(Player&) {
    EventResult result;
    result.message = "SUPPLY CRATE: +1 RANDOM POWER UP";
    result.helpReward = true;
    return result;
}

// Bao Game luu toa do hien tai lam diem hoi sinh.
EventResult CheckpointEvent::OnEnter(Player&) {
    EventResult result;
    result.message = "CHECKPOINT ACTIVATED";
    result.checkpoint = true;
    return result;
}

// Bao Game dich chuyen sang portal con lai.
EventResult PortalEvent::OnEnter(Player&) {
    EventResult result;
    result.message = "WARP PORTAL ACTIVATED";
    result.portal = true;
    return result;
}

// Hien thong bao boss tuy chon; chi bat dau khi nhan E.
// Game se kiem tra nguoi choi co dang dung tai o Boss hay khong.
EventResult BossEvent::OnEnter(Player&) {
    EventResult result;
    result.message = "OPTIONAL BOSS TERMINAL: PRESS E TO CHALLENGE";
    return result;
}

// Tra ma loai su kien de Renderer hien dung bieu tuong.
TileKind TrapEvent::Kind() const {
    return TileKind::Trap;
}

// Tra ma loai su kien de Renderer hien dung bieu tuong.
TileKind MedkitEvent::Kind() const {
    return TileKind::Medkit;
}

// Tra ma loai su kien de Renderer hien dung bieu tuong.
TileKind SupplyEvent::Kind() const {
    return TileKind::Supply;
}

// Tra ma loai su kien de Renderer hien dung bieu tuong.
TileKind CheckpointEvent::Kind() const {
    return TileKind::Checkpoint;
}

// Tra ma loai su kien de Renderer hien dung bieu tuong.
TileKind PortalEvent::Kind() const {
    return TileKind::Portal;
}

// Tra ma loai su kien de Renderer hien dung bieu tuong.
TileKind BossEvent::Kind() const {
    return TileKind::Boss;
}
