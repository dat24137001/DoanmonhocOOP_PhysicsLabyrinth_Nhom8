// EncounterManager.h - Quan ly Random Encounter theo level va loai o.
#ifndef ENCOUNTERMANAGER_H
#define ENCOUNTERMANAGER_H
#include <random>

// Quan ly xac suat xuat hien cau hoi, tuong tu random encounter trong Pokemon.
// Level 1 hoi khi buoc vao o moi chua tra loi; Game loai o cu truoc khi goi.
// Level 2-4: chi nhung o co tin hieu moi co kha nang gap quiz.
class EncounterManager {
private:
    int level_ = 1; // level da cau hinh
    std::mt19937 rng_{12345}; // bo sinh so ngau nhien voi seed xac dinh

public:
    // Nap level va seed (gia tri khoi tao chuoi so ngau nhien).
    void Configure(int level, unsigned int seed);
    bool ShouldAsk(bool isSignalZone);
    float ChanceOnSignalTile() const;
};

#endif // ENCOUNTERMANAGER_H
