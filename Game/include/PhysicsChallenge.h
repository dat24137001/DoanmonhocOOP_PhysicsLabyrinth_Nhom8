#pragma once
#include <memory>
#include <string>

// Cac thi nghiem dung chung cach dieu chinh, chay thu va kiem tra ket qua.
// Giao dien chi can goi qua lop cha, khong tu tinh lai dap an.
class PhysicsChallenge {
  public:
    virtual ~PhysicsChallenge() = default;
    virtual const char* Title() const = 0;
    virtual const char* Goal() const = 0;
    virtual const char* Rule() const = 0;
    virtual std::string Label(int row) const = 0;
    virtual void Adjust(int row, int change) = 0;
    virtual bool Solved() const = 0;
    virtual std::string Reading() const = 0;
    // t chay tu 0 den 1 trong luc thi nghiem, clock dung cho den nhap nhay.
    virtual void Draw(float t, float clock) const = 0;
    static std::unique_ptr<PhysicsChallenge> Create(int level);
};

class ForceChallenge : public PhysicsChallenge {
    int mass = 10, force = 10;

  public:
    const char* Title() const override { return "Newton's cargo"; }
    const char* Goal() const override {
        return "Start from rest. Move the crate exactly 4 m in 2 s on a frictionless rail.";
    }
    const char* Rule() const override { return "a = F / m       s = a t^2 / 2"; }
    float Acceleration() const { return float(force) / mass; }
    std::string Label(int row) const override;
    void Adjust(int row, int change) override;
    // s = 4 m sau 2 giay, tu trang thai nghi, nen gia toc can co la 2 m/s^2.
    bool Solved() const override { return force == 2 * mass; }
    std::string Reading() const override;
    void Draw(float t, float clock) const override;
};

class OpticsChallenge : public PhysicsChallenge {
    int angle = 25, sensor = 1;

  public:
    const char* Title() const override { return "Prism relay"; }
    const char* Goal() const override {
        return "Aim the reflected beam at the active detector. Move the detector to try a different "
               "angle.";
    }
    const char* Rule() const override { return "Beam turn = 2 x mirror tilt"; }
    int Target() const { return 60 + sensor * 30; }
    std::string Label(int row) const override;
    void Adjust(int row, int change) override;
    // Tia toi nam ngang. Guong quay mot goc thi tia phan xa quay gap doi.
    bool Solved() const override { return 2 * angle == Target(); }
    std::string Reading() const override;
    void Draw(float t, float clock) const override;
};

class MagneticChallenge : public PhysicsChallenge {
    // true la cuc Bac cua cuon day dang huong ve phia xe.
    bool north[2] = {true, true};

  public:
    const char* Title() const override { return "Magnetic locks"; }
    const char* Goal() const override {
        return "Reverse the coils to pull cart A left and push cart B right. Both carts face the "
               "coils with a north pole.";
    }
    const char* Rule() const override { return "Like poles repel. Opposites attract."; }
    std::string Label(int row) const override;
    void Adjust(int row, int change) override;
    bool Solved() const override { return !north[0] && north[1]; }
    std::string Reading() const override;
    void Draw(float t, float clock) const override;
};

class CircuitChallenge : public PhysicsChallenge {
    int voltage = 6;
    bool closed = false;

  public:
    const char* Title() const override { return "Reactor restart"; }
    const char* Goal() const override {
        return "Close the switch and supply exactly 1 A to the two resistors in series. The source "
               "is ideal.";
    }
    const char* Rule() const override { return "I = U / (R1 + R2)"; }
    // Mach ho khong co dong dien. Hai dien tro 4 va 8 ohm mac noi tiep.
    float Current() const { return closed ? voltage / 12.0f : 0; }
    std::string Label(int row) const override;
    void Adjust(int row, int change) override;
    bool Solved() const override { return closed && voltage == 12; }
    std::string Reading() const override;
    void Draw(float t, float clock) const override;
};
