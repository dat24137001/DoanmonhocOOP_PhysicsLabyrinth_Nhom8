// EncounterManager.cpp - Quan ly xac suat xuat hien cau hoi tren Signal Zone.
#include "EncounterManager.h"

// Luu level hop le (1 den 4) va khoi tao bo sinh so ngau nhien.
void EncounterManager::Configure(int level, unsigned int seed) {
    level_ = level;
    if (level_ < 1) {
        level_ = 1;
    }
    if (level_ > 4) {
        level_ = 4;
    }
    rng_.seed(seed);
}
// Tra xac suat theo level: 100%, 50%, 45%, 40%.
float EncounterManager::ChanceOnSignalTile() const {
    if (level_ == 1) {
        return 1.0f;
    }
    if (level_ == 2) {
        return 0.50f;
    }
    if (level_ == 3) {
        return 0.45f;
    }
    return 0.40f;
}

// Game da loc o cu. Voi o moi, level 1 luon hoi; level sau chi xet xac suat trong vung tin hieu.
bool EncounterManager::ShouldAsk(bool isSignalZone) {
    if (level_ == 1) {
        return true;
    }
    if (!isSignalZone) {
        return false;
    }
    float probability = ChanceOnSignalTile();
    std::bernoulli_distribution encounter(probability);
    bool askQuestion = encounter(rng_);
    return askQuestion;
}
