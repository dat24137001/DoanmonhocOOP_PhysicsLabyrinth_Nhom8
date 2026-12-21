// QuestionBank.cpp - Luu cau hoi vat ly va chon ngau nhien theo do kho.
#include "QuestionBank.h"
#include <algorithm>
#include <numeric>
#include <stdexcept>

// Constructor khoi tao bo sinh so ngau nhien va danh sach cau hoi.
QuestionBank::QuestionBank() {
    std::random_device randomDevice;
    unsigned int seed = randomDevice();
    rng_.seed(seed);
    // Du lieu moi Question theo thu tu: de bai, 4 dap an, chi so dung (0..3),
    // chu de, cong thuc, loi giai, do kho (1..4).
    questions_ = {
        // Cau 1: du lieu de bai va 4 phuong an.
        {"A 4 kg block experiences a net force of 20 N. Its acceleration?",
         {"2 m/s^2", "5 m/s^2", "16 m/s^2", "80 m/s^2"},
         1,
         "MECHANICS",
         "a = F / m",
         "20 / 4 = 5 m/s^2.",
         1},
        // Cau 2: du lieu de bai va 4 phuong an.
        {"A car travels 100 m in 5 s at constant speed. Find its speed.",
         {"5 m/s", "10 m/s", "20 m/s", "50 m/s"},
         2,
         "MOTION",
         "v = s / t",
         "100 / 5 = 20 m/s.",
         1},
        // Cau 3: du lieu de bai va 4 phuong an.
        {"The SI unit of force is...",
         {"Joule", "Watt", "Newton", "Pascal"},
         2,
         "MECHANICS",
         "F = m a",
         "Force is measured in newtons (N).",
         1},
        // Cau 4: du lieu de bai va 4 phuong an.
        {"What does the slope of a position-time graph represent?",
         {"Velocity", "Force", "Energy", "Mass"},
         0,
         "MOTION",
         "v = dx / dt",
         "The slope gives velocity.",
         1},
        // Cau 5: du lieu de bai va 4 phuong an.
        {"An object at rest stays at rest if the net force is...",
         {"100 N", "Zero", "Increasing", "Negative only"},
         1,
         "NEWTON'S LAWS",
         "Sum F = 0",
         "Newton's first law describes inertia.",
         1},
        // Cau 6: du lieu de bai va 4 phuong an.
        {"A 2 kg mass weighs approximately how much on Earth (g=10)?",
         {"2 N", "5 N", "20 N", "100 N"},
         2,
         "GRAVITY",
         "W = m g",
         "W = 2 x 10 = 20 N.",
         1},
        // Cau 7: du lieu de bai va 4 phuong an.
        {"Which is a vector quantity?",
         {"Mass", "Temperature", "Time", "Velocity"},
         3,
         "MECHANICS",
         "Vector = size + direction",
         "Velocity has magnitude and direction.",
         1},
        // Cau 8: du lieu de bai va 4 phuong an.
        {"A ball is thrown straight up. At its highest point, its velocity is...",
         {"Zero", "9.8 m/s upward", "Constant downward", "Infinite"},
         0,
         "MOTION",
         "v = v0 + at",
         "Instantaneous vertical velocity is zero at the top.",
         1},
        // Cau 9: du lieu de bai va 4 phuong an.
        {"What force opposes sliding motion between two surfaces?",
         {"Gravity", "Friction", "Magnetic force", "Tension only"},
         1,
         "FORCES",
         "F_f = mu N",
         "Kinetic friction acts opposite relative sliding.",
         1},
        // Cau 10: du lieu de bai va 4 phuong an.
        {"A 3 kg object accelerates at 2 m/s^2. Find net force.",
         {"1.5 N", "5 N", "6 N", "9 N"},
         2,
         "MECHANICS",
         "F = m a",
         "3 x 2 = 6 N.",
         1},
        // Cau 11: du lieu de bai va 4 phuong an.
        {"Energy of motion is called...",
         {"Potential energy", "Kinetic energy", "Thermal capacity", "Pressure"},
         1,
         "ENERGY",
         "K = 1/2 m v^2",
         "Kinetic energy depends on motion.",
         1},
        // Cau 12: du lieu de bai va 4 phuong an.
        {"The SI unit of energy is...",
         {"Newton", "Volt", "Joule", "Ampere"},
         2,
         "ENERGY",
         "W = F s",
         "Energy is measured in joules (J).",
         1},
        // Cau 13: du lieu de bai va 4 phuong an.
        {"A constant 10 N force moves a box 3 m in its direction. Work?",
         {"3 J", "13 J", "30 J", "300 J"},
         2,
         "WORK",
         "W = F s",
         "10 x 3 = 30 J.",
         1},
        // Cau 14: du lieu de bai va 4 phuong an.
        {"Which travels fastest in a vacuum?",
         {"Sound", "Light", "Water wave", "Ocean wave"},
         1,
         "WAVES",
         "c ~ 3 x 10^8 m/s",
         "Electromagnetic light travels in vacuum; sound cannot.",
         1},
        // Cau 15: du lieu de bai va 4 phuong an.
        {"The period of a 2 Hz oscillation is...",
         {"0.5 s", "2 s", "4 s", "20 s"},
         0,
         "OSCILLATIONS",
         "T = 1 / f",
         "T=1/2=0.5 s.",
         1},
        // Cau 16: du lieu de bai va 4 phuong an.
        {"What is electric current measured in?",
         {"Volts", "Ohms", "Amperes", "Watts"},
         2,
         "ELECTRICITY",
         "I = Q / t",
         "The ampere (A) is the SI unit of current.",
         1},
        // Cau 17: du lieu de bai va 4 phuong an.
        {"Which material is usually a good electrical conductor?",
         {"Rubber", "Dry wood", "Glass", "Copper"},
         3,
         "ELECTRICITY",
         "I = V / R",
         "Copper conducts electric current well.",
         1},
        // Cau 18: du lieu de bai va 4 phuong an.
        {"Light reflects from a flat mirror with angle of reflection...",
         {"Equal to incidence", "Always 90 deg", "Always zero", "Twice incidence"},
         0,
         "OPTICS",
         "angle_i = angle_r",
         "Both angles are measured from the normal.",
         1},
        // Cau 19: du lieu de bai va 4 phuong an.
        {"If two equal forces act in opposite directions, the resultant is...",
         {"Twice either force", "Zero", "Always upward", "Undefined"},
         1,
         "FORCES",
         "F_net = F1 + F2",
         "Equal and opposite vectors cancel.",
         1},
        // Cau 20: du lieu de bai va 4 phuong an.
        {"A 5 kg object moves at 2 m/s. Its momentum is...",
         {"2.5 kg m/s", "7 kg m/s", "10 kg m/s", "20 kg m/s"},
         2,
         "MOMENTUM",
         "p = m v",
         "5 x 2 = 10 kg m/s.",
         1},

        // Cau 21: du lieu de bai va 4 phuong an.
        {"A 10 ohm resistor has 2 A current. Find voltage.",
         {"5 V", "12 V", "20 V", "40 V"},
         2,
         "ELECTRICITY",
         "V = I R",
         "2 x 10 = 20 V.",
         2},
        // Cau 22: du lieu de bai va 4 phuong an.
        {"Two resistors 3 and 5 ohms in series have total resistance...",
         {"1.875 ohm", "2 ohms", "8 ohms", "15 ohms"},
         2,
         "CIRCUITS",
         "R_total = R1 + R2",
         "3 + 5 = 8 ohms in series.",
         2},
        // Cau 23: du lieu de bai va 4 phuong an.
        {"Two equal 6 ohm resistors connected in parallel give...",
         {"3 ohms", "6 ohms", "12 ohms", "36 ohms"},
         0,
         "CIRCUITS",
         "1/R = 1/R1 + 1/R2",
         "Two equal R in parallel have R/2 = 3 ohms.",
         2},
        // Cau 24: du lieu de bai va 4 phuong an.
        {"A 12 V source drives 3 A. Electrical power is...",
         {"4 W", "9 W", "15 W", "36 W"},
         3,
         "POWER",
         "P = V I",
         "12 x 3 = 36 W.",
         2},
        // Cau 25: du lieu de bai va 4 phuong an.
        {"A 2 kg body moving at 3 m/s has kinetic energy...",
         {"3 J", "6 J", "9 J", "18 J"},
         2,
         "ENERGY",
         "K = 1/2 m v^2",
         "0.5 x 2 x 3^2 = 9 J.",
         2},
        // Cau 26: du lieu de bai va 4 phuong an.
        {"A 2 kg mass lifted 5 m gains potential energy (g=10)...",
         {"10 J", "20 J", "50 J", "100 J"},
         3,
         "ENERGY",
         "U = m g h",
         "2 x 10 x 5 = 100 J.",
         2},
        // Cau 27: du lieu de bai va 4 phuong an.
        {"A machine uses 50 J input and gives 40 J useful output. Efficiency?",
         {"20%", "40%", "80%", "125%"},
         2,
         "ENERGY",
         "eta = useful / input",
         "40 / 50 = 0.8 = 80%.",
         2},
        // Cau 28: du lieu de bai va 4 phuong an.
        {"The acceleration of a projectile without air drag is...",
         {"Upward", "Always downward", "Always along velocity", "Zero"},
         1,
         "PROJECTILES",
         "a_y = -g (up positive)",
         "Gravity accelerates it downward throughout flight.",
         2},
        // Cau 29: du lieu de bai va 4 phuong an.
        {"A train increases velocity from 0 to 20 m/s in 4 s. Acceleration?",
         {"4 m/s^2", "5 m/s^2", "8 m/s^2", "80 m/s^2"},
         1,
         "MOTION",
         "a = (v - u)/t",
         "20/4=5 m/s^2.",
         2},
        // Cau 30: du lieu de bai va 4 phuong an.
        {"A 5 N friction force acts against 15 N applied force. Net force?",
         {"5 N", "10 N", "15 N", "20 N"},
         1,
         "FORCES",
         "F_net = F_applied - F_friction",
         "15-5 = 10 N.",
         2},
        // Cau 31: du lieu de bai va 4 phuong an.
        {"When the net force doubles at fixed mass, acceleration...",
         {"Halves", "Doubles", "Is unchanged", "Becomes zero"},
         1,
         "NEWTON'S LAWS",
         "a = F / m",
         "Acceleration is proportional to net force.",
         2},
        // Cau 32: du lieu de bai va 4 phuong an.
        {"A 200 g mass expressed in kilograms is...",
         {"0.002 kg", "0.02 kg", "0.2 kg", "2 kg"},
         2,
         "UNITS",
         "1000 g = 1 kg",
         "200/1000 = 0.2 kg.",
         2},
        // Cau 33: du lieu de bai va 4 phuong an.
        {"A pressure of 100 Pa on area 2 m^2 produces force...",
         {"25 N", "50 N", "100 N", "200 N"},
         3,
         "PRESSURE",
         "F = p A",
         "100 x 2 = 200 N.",
         2},
        // Cau 34: du lieu de bai va 4 phuong an.
        {"In a liquid of constant density, gauge pressure grows as depth...",
         {"Increases", "Decreases", "Is irrelevant", "Becomes negative"},
         0,
         "FLUIDS",
         "p = rho g h",
         "Hydrostatic gauge pressure grows with depth.",
         2},
        // Cau 35: du lieu de bai va 4 phuong an.
        {"For a wave of speed 20 m/s and frequency 5 Hz, wavelength is...",
         {"0.25 m", "4 m", "25 m", "100 m"},
         1,
         "WAVES",
         "lambda = v / f",
         "20/5=4 m.",
         2},
        // Cau 36: du lieu de bai va 4 phuong an.
        {"What is the SI unit of frequency?",
         {"Pascal", "Tesla", "Hertz", "Coulomb"},
         2,
         "WAVES",
         "f = 1 / T",
         "Frequency is measured in hertz (Hz).",
         2},
        // Cau 37: du lieu de bai va 4 phuong an.
        {"Sound cannot travel through...",
         {"Water", "Air", "Steel", "A perfect vacuum"},
         3,
         "WAVES",
         "Sound needs a medium",
         "Mechanical sound needs matter to propagate.",
         2},
        // Cau 38: du lieu de bai va 4 phuong an.
        {"A convex lens can form a real image when the object is...",
         {"Beyond focal point", "At its center only", "At the focal plane only",
          "Always inside focal length"},
         0,
         "OPTICS",
         "1/f = 1/u + 1/v",
         "A converging lens can form a real image for u>f.",
         2},
        // Cau 39: du lieu de bai va 4 phuong an.
        {"Electric charge is measured in...",
         {"Watts", "Coulombs", "Newtons", "Joules"},
         1,
         "ELECTRICITY",
         "Q = I t",
         "Coulomb (C) is unit of charge.",
         2},
        // Cau 40: du lieu de bai va 4 phuong an.
        {"A current of 2 A for 3 s transfers charge of...",
         {"1 C", "5 C", "6 C", "9 C"},
         2,
         "ELECTRICITY",
         "Q = I t",
         "2 x 3 = 6 coulombs.",
         2},

        // Cau 41: du lieu de bai va 4 phuong an.
        {"A 3 kg trolley accelerates at 4 m/s^2 while friction is 2 N. Applied force?",
         {"10 N", "12 N", "14 N", "18 N"},
         2,
         "FORCES",
         "F_app - 2 = m a",
         "F_app = 3x4 + 2 = 14 N.",
         3},
        // Cau 42: du lieu de bai va 4 phuong an.
        {"A 10 kg crate rests on level ground with g=10. Normal force?",
         {"10 N", "50 N", "100 N", "1000 N"},
         2,
         "FORCES",
         "N = m g",
         "The ground supports 100 N in equilibrium.",
         3},
        // Cau 43: du lieu de bai va 4 phuong an.
        {"A car at 10 m/s brakes with -2 m/s^2. Time to stop?",
         {"2 s", "5 s", "10 s", "20 s"},
         1,
         "MOTION",
         "v = u + at",
         "0 = 10-2t => t=5 s.",
         3},
        // Cau 44: du lieu de bai va 4 phuong an.
        {"A body starts from rest, accelerates at 2 m/s^2 for 3 s. Distance?",
         {"3 m", "6 m", "9 m", "18 m"},
         2,
         "MOTION",
         "s = ut + 1/2 at^2",
         "0.5 x 2 x 9 = 9 m.",
         3},
        // Cau 45: du lieu de bai va 4 phuong an.
        {"A 4 kg body at 5 m/s has momentum of...",
         {"1.25 kg m/s", "9 kg m/s", "20 kg m/s", "100 kg m/s"},
         2,
         "MOMENTUM",
         "p = m v",
         "4 x 5 = 20 kg m/s.",
         3},
        // Cau 46: du lieu de bai va 4 phuong an.
        {"Two carts stick after collision. Which conserved quantity applies absent external force?",
         {"Total momentum", "Total kinetic energy always", "Temperature", "Speed of each"},
         0,
         "MOMENTUM",
         "p_before = p_after",
         "Momentum is conserved in an isolated collision.",
         3},
        // Cau 47: du lieu de bai va 4 phuong an.
        {"A 20 N force acts for 0.5 s. Impulse magnitude?",
         {"0.025 Ns", "5 Ns", "10 Ns", "40 Ns"},
         2,
         "MOMENTUM",
         "J = F Delta t",
         "20 x 0.5 = 10 Ns.",
         3},
        // Cau 48: du lieu de bai va 4 phuong an.
        {"A 10 kg box slides on level ground. With mu_k=0.2 and g=10, find friction.",
         {"2 N", "10 N", "20 N", "50 N"},
         2,
         "FRICTION",
         "f_k = mu_k N",
         "0.2 x (10x10) = 20 N.",
         3},
        // Cau 49: du lieu de bai va 4 phuong an.
        {"A stone falls 5 m from rest with g=10 (ignore drag). Impact speed?",
         {"5 m/s", "10 m/s", "20 m/s", "50 m/s"},
         1,
         "ENERGY",
         "v^2 = 2gh",
         "sqrt(2x10x5) = 10 m/s.",
         3},
        // Cau 50: du lieu de bai va 4 phuong an.
        {"Two resistors 4 ohm and 12 ohm in parallel give...",
         {"3 ohm", "4 ohm", "8 ohm", "16 ohm"},
         0,
         "CIRCUITS",
         "R = R1 R2 / (R1+R2)",
         "48/16=3 ohms.",
         3},
        // Cau 51: du lieu de bai va 4 phuong an.
        {"A heater of power 100 W runs for 30 seconds. Energy used?",
         {"300 J", "3000 J", "30 kJ", "3 J"},
         1,
         "ELECTRICITY",
         "E = P t",
         "100 x 30 = 3000 J.",
         3},
        // Cau 52: du lieu de bai va 4 phuong an.
        {"If a wave's speed is constant and frequency doubles, wavelength...",
         {"Doubles", "Stays the same", "Halves", "Becomes zero"},
         2,
         "WAVES",
         "v = f lambda",
         "Wavelength halves when frequency doubles.",
         3},
        // Cau 53: du lieu de bai va 4 phuong an.
        {"A 60 W bulb runs for 10 s. Electrical energy consumed?",
         {"6 J", "60 J", "600 J", "6000 J"},
         2,
         "POWER",
         "E = P t",
         "60 x 10 = 600 J.",
         3},
        // Cau 54: du lieu de bai va 4 phuong an.
        {"A machine produces 300 J useful work from 500 J input. Efficiency?",
         {"30%", "50%", "60%", "80%"},
         2,
         "ENERGY",
         "eta = 300 / 500",
         "Efficiency = 60%.",
         3},
        // Cau 55: du lieu de bai va 4 phuong an.
        {"An object weighs 20 N on Earth (g=10). Mass?",
         {"1 kg", "2 kg", "10 kg", "200 kg"},
         1,
         "GRAVITY",
         "m = W / g",
         "20/10=2 kg.",
         3},

        // Cau 56: du lieu de bai va 4 phuong an.
        {"A 2 kg block has 10 N rightward and 6 N leftward forces. Acceleration?",
         {"2 m/s^2 right", "4 m/s^2 right", "8 m/s^2 left", "2 m/s^2 left"},
         0,
         "NEWTON'S LAWS",
         "a = (10-6)/2",
         "Net force 4 N right, acceleration 2 m/s^2 right.",
         4},
        // Cau 57: du lieu de bai va 4 phuong an.
        {"An object has initial speed 4 m/s, accelerates 3 m/s^2 for 2 s. Final speed?",
         {"6 m/s", "8 m/s", "10 m/s", "14 m/s"},
         2,
         "MOTION",
         "v = u + at",
         "4 + 3x2 = 10 m/s.",
         4},
        // Cau 58: du lieu de bai va 4 phuong an.
        {"A 5 kg box moves at 4 m/s. Its kinetic energy is...",
         {"10 J", "20 J", "40 J", "80 J"},
         2,
         "ENERGY",
         "K = 1/2 m v^2",
         "0.5 x 5 x 16 = 40 J.",
         4},
        // Cau 59: du lieu de bai va 4 phuong an.
        {"A resistor has 24 V across it and carries 3 A. Resistance?",
         {"6 ohm", "8 ohm", "12 ohm", "72 ohm"},
         1,
         "CIRCUITS",
         "R = V / I",
         "24 / 3 = 8 ohms.",
         4},
        // Cau 60: du lieu de bai va 4 phuong an.
        {"A current of 0.5 A flows for 20 s. Charge passing is...",
         {"0.025 C", "5 C", "10 C", "40 C"},
         2,
         "ELECTRICITY",
         "Q = I t",
         "0.5 x 20 = 10 C.",
         4},
        // Cau 61: du lieu de bai va 4 phuong an.
        {"A 50 N force acts over 4 m at 60 degrees to displacement. Work?",
         {"50 J", "100 J", "150 J", "200 J"},
         1,
         "WORK",
         "W = F s cos(theta)",
         "50 x 4 x cos60 = 100 J.",
         4},
        // Cau 62: du lieu de bai va 4 phuong an.
        {"An ideal pendulum makes 8 oscillations in 16 s. Frequency?",
         {"0.25 Hz", "0.5 Hz", "2 Hz", "8 Hz"},
         1,
         "OSCILLATIONS",
         "f = oscillations / time",
         "8/16=0.5 Hz.",
         4},
        // Cau 63: du lieu de bai va 4 phuong an.
        {"A 12 kg body moves at 2 m/s. Its momentum magnitude?",
         {"6 kg m/s", "12 kg m/s", "14 kg m/s", "24 kg m/s"},
         3,
         "MOMENTUM",
         "p = mv",
         "12 x 2 = 24 kg m/s.",
         4},
        // Cau 64: du lieu de bai va 4 phuong an.
        {"When a wave enters a new medium, which quantity stays the same?",
         {"Speed", "Wavelength", "Frequency", "Amplitude always"},
         2,
         "WAVES",
         "f = 1/T",
         "Source frequency remains unchanged across the boundary.",
         4},
        // Cau 65: du lieu de bai va 4 phuong an.
        {"Which change increases kinetic energy by a factor of four (same mass)?",
         {"Halve speed", "Double speed", "Double mass", "Halve mass"},
         1,
         "ENERGY",
         "K proportional to v^2",
         "Doubling speed multiplies K by 4.",
         4}};
}

// Loc cau hoi co do kho phu hop, tranh lap cho den khi het chu ky.
Question QuestionBank::Next(int level) {
    if (level < 1) {
        level = 1;
    }
    if (level > 4) {
        level = 4;
    }
    // Luu chi so cac cau hoi hop le, khong can sao chep toan bo Question.
    std::vector<int> candidates;
    int total = static_cast<int>(questions_.size());
    // Loc cau hoi theo level va kiem tra bang vong for thay vi std::find.
    for (int i = 0; i < total; i++) {
        if (questions_[i].difficulty <= level) {
            bool alreadyUsed = false;
            for (int j = 0; j < static_cast<int>(used_.size()); j++) {
                if (used_[j] == i) {
                    alreadyUsed = true;
                    break;
                }
            }
            if (!alreadyUsed) {
                candidates.push_back(i);
            }
        }
    }
    // Neu da dung het cac cau phu hop, bat dau chu ky chon moi.
    if (candidates.empty()) {
        // Chi loai cau vua hoi khoi lan rut dau tien cua vong ke tiep.
        int previous = used_.empty() ? -1 : used_.back();
        used_.clear();
        for (int i = 0; i < total; i++) {
            if (questions_[i].difficulty <= level) {
                candidates.push_back(i);
            }
        }
        if (candidates.size() > 1) {
            auto pos = std::find(candidates.begin(), candidates.end(), previous);
            if (pos != candidates.end()) candidates.erase(pos);
        }
    }
    // Bao loi neu ngan hang khong co bat ky cau hoi hop le nao.
    if (candidates.empty()) {
        throw std::runtime_error("Question bank is empty");
    }
    int lastIndex = static_cast<int>(candidates.size()) - 1;
    std::uniform_int_distribution<int> choose(0, lastIndex);
    int position = choose(rng_);
    int chosen = candidates[position];
    // Danh dau cau da chon de khong lap lai ngay.
    used_.push_back(chosen);
    return questions_[chosen];
}

// Tra so luong cau hoi trong vector.
int QuestionBank::Count() const {
    return static_cast<int>(questions_.size());
}

// Tim de bai da luu trong so tay; tra ve nullptr neu bo cau hoi da thay doi.
const Question* QuestionBank::FindByPrompt(const std::string& prompt) const {
    for (const Question& question : questions_) {
        if (question.prompt == prompt) {
            return &question;
        }
    }
    return nullptr;
}
