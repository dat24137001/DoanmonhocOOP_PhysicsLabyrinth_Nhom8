#include "PhysicsChallenge.h"
#include "Renderer.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
using namespace Cfg;
using std::string;
using std::to_string;

// Moi lan vao level tao dung mot thi nghiem. unique_ptr tu thu hoi khi doi man.
std::unique_ptr<PhysicsChallenge> PhysicsChallenge::Create(int level) {
    if (level == 2) return std::make_unique<OpticsChallenge>();
    if (level == 3) return std::make_unique<MagneticChallenge>();
    if (level == 4) return std::make_unique<CircuitChallenge>();
    return std::make_unique<ForceChallenge>();
}

namespace {
string Number(float x) {
    char buffer[32];
    std::snprintf(buffer, sizeof buffer, "%.2f", x);
    return buffer;
}
// Loi trang va vien mau lam noi bat day dan, tia sang tren luoi toi.
void Beam(Vector2 a, Vector2 b, Color color) {
    DrawLineEx(a, b, 15, Fade(color, .10f));
    DrawLineEx(a, b, 6, color);
    DrawLineEx(a, b, 2, WHITE_TEXT);
}
void Lamp(Vector2 p, Color color, float clock) {
    UI::Glow(p, 44 + 6 * sinf(clock * 4), Fade(color, .42f), Fade(color, 0));
    DrawCircleV(p, 11, color);
    DrawCircleV(p, 5, WHITE_TEXT);
}
} // namespace
void ForceChallenge::Adjust(int row, int change) {
    if (row == 0)
        force = std::clamp(force + 5 * change, 5, 40);
    else
        mass = std::clamp(mass + 5 * change, 5, 20);
}
string ForceChallenge::Label(int row) const {
    return row == 0 ? "Force     " + to_string(force) + " N" : "Mass     " + to_string(mass) + " kg";
}
string ForceChallenge::Reading() const {
    return "a = " + Number(Acceleration()) + " m/s^2     /     s = " + Number(2 * Acceleration()) +
           " m";
}
void ForceChallenge::Draw(float t, float clock) const {
    // t la ti le, thoi gian vat ly la 2*t giay. Dau xe co vach chieu xuong thuoc.
    float distance = 2 * Acceleration() * t * t;
    // Tu thu nho thuoc neu vat vuot moc 4 m de van thay vi tri cuoi.
    float scale = std::min(128.f, 620.f / (2 * Acceleration()));
    float x = 176 + scale * distance, target = 176 + 4 * scale;
    DrawRectangle(128, 502, 728, 13, {50, 88, 111, 255});
    DrawRectangle(128, 501, 728, 3, CYAN_NEON);
    for (int i = 0; i * scale <= 630; ++i) {
        int mark = int(176 + i * scale);
        DrawLine(mark, 520, mark, 536, MUTED_TEXT);
        UI::CenterText(TextFormat("%d", i), mark, 544, 16, i == 4 ? GOLD_NEON : MUTED_TEXT);
    }
    DrawRectangle(int(target) - 8, 304, 16, 196, Fade(GOLD_NEON, .15f));
    Beam({target, 307}, {target, 499}, GOLD_NEON);
    UI::CenterText("4 m", int(target), 265, 24, GOLD_NEON);
    UI::Glow({x, 449}, 102, Fade(CYAN_NEON, .20f), Fade(CYAN_NEON, 0));
    DrawRectangleRounded({x - 49, 398, 98, 99}, .16f, 8, {24, 81, 102, 255});
    DrawRectangleRoundedLinesEx({x - 49, 398, 98, 99}, .16f, 8, 3, CYAN_NEON);
    for (int k = -1; k <= 1; k += 2)
        DrawLineEx({x - 41, 446.f + k * 39}, {x + 41, 446.f - k * 39}, 4, Fade(CYAN_NEON, .38f));
    DrawRectangle(int(x) - 45, 428, 90, 36, PANEL);
    UI::CenterText(TextFormat("%d kg", mass), int(x), 434, 21);
    DrawTriangle({x - 7, 499}, {x, 509}, {x + 7, 499}, WHITE_TEXT);
    float tip = std::min(850.f, x + 43 + force * 2);
    Beam({x - 25, 367}, {tip, 367}, TRAIL_NEON);
    DrawTriangle({tip - 4, 355}, {tip - 4, 379}, {tip + 15, 367}, TRAIL_NEON);
    DrawRectangleRounded({x - 44, 321, 88, 32}, .25f, 6, PANEL);
    UI::CenterText(TextFormat("%d N", force), int(x), 325, 20, TRAIL_NEON);
    UI::Text(TextFormat("TIME   %.2f s", t * 2), 124, 603, 20, CYAN_NEON);
    UI::Text(TextFormat("TRAVEL   %.2f m", distance), 595, 603, 20, GOLD_NEON);
    if (t == 1 && Solved()) Lamp({target, 503}, TRAIL_NEON, clock);
}
void OpticsChallenge::Adjust(int row, int change) {
    if (row == 0)
        angle = std::clamp(angle + 5 * change, 15, 75);
    else
        sensor = std::clamp(sensor + change, 0, 2);
}
string OpticsChallenge::Label(int row) const {
    return row == 0 ? "Tilt     " + to_string(angle) + " deg"
                    : "Sensor     " + to_string(Target()) + " deg";
}
string OpticsChallenge::Reading() const {
    return "Reflected   " + to_string(2 * angle) + " deg     /     Target   " + to_string(Target()) +
           " deg";
}
void OpticsChallenge::Draw(float t, float clock) const {
    // Man hinh co truc y huong xuong. Goc duong nguoc chieu kim dong ho nen tru sin.
    Vector2 p{482, 513};
    auto at = [p](int degrees, float r) {
        return Vector2{p.x + r * cosf(degrees * DEG2RAD), p.y - r * sinf(degrees * DEG2RAD)};
    };
    for (int a = 0; a <= 180; a += 5)
        DrawLineEx(at(a, 219), at(a, a % 30 ? 226 : 235), 2, Fade(PURPLE_NEON, .55f));
    for (int a = 60; a <= 120; a += 30) {
        auto point = at(a, 219);
        Color c = a == Target() ? GOLD_NEON : Fade(MUTED_TEXT, .32f);
        DrawCircleV(point, 20, PANEL);
        DrawRing(point, 15, 19, 0, 360, 36, c);
        UI::CenterText(TextFormat("%d", a), int(point.x), int(point.y) - 49, 18, c);
        if (a == Target() && t == 1 && Solved()) Lamp(point, TRAIL_NEON, clock);
    }
    DrawRectangleRounded({124, 489, 108, 48}, .24f, 8, PANEL_HI);
    UI::CenterText("LASER", 178, 502, 18, CYAN_NEON);
    Beam({232, 513}, p, CYAN_NEON);
    DrawLineEx(p, at(0, 336), 2, Fade(WHITE_TEXT, .38f));
    // Net dut du doan huong phan xa trong khi xoay guong.
    if (t == 0) {
        for (int i = 20; i < 210; i += 15)
            DrawLineEx(at(2 * angle, i), at(2 * angle, i + 7), 2, Fade(PURPLE_NEON, .58f));
    } else
        Beam(p, at(2 * angle, 219 * t), PURPLE_NEON);
    Beam(at(angle, -90), at(angle, 90), WHITE_TEXT);
    Lamp(p, CYAN_NEON, clock);
    UI::Text(TextFormat("MIRROR   %d deg", angle), 129, 616, 18, CYAN_NEON);
    UI::Text("ACTIVE SENSOR", 646, 616, 18, GOLD_NEON);
}
void MagneticChallenge::Adjust(int row, int) {
    if (row == 0 || row == 1) north[row] = !north[row];
}
string MagneticChallenge::Label(int row) const {
    return string(row == 0 ? "Coil A     " : "Coil B     ") + (north[row] ? "North" : "South");
}
string MagneticChallenge::Reading() const {
    return string("A  /  ") + (north[0] ? "repel" : "attract") + "        B  /  " +
           (north[1] ? "repel" : "attract");
}
void MagneticChallenge::Draw(float t, float clock) const {
    // Minh hoa dinh tinh chieu luc. Khong gia su luc tu la hang so.
    for (int i = 0; i < 2; ++i) {
        float y = 324 + i * 187.f, dest = i ? 730 : 434;
        float x = 582 + (north[i] ? 148 : -148) * t * (2 - t);
        UI::Text(i ? "B   PUSH" : "A   PULL", 120, int(y) - 66, 19, GOLD_NEON);
        DrawRectangle(120, int(y) + 42, 714, 5, {63, 99, 128, 255});
        DrawRectangleRoundedLinesEx({dest - 63, y - 40, 126, 80}, .16f, 8, 2, GOLD_NEON);
        for (int k = 0; k < 3; ++k)
            DrawEllipseLines(332, int(y), 74 + 22 * k + 5 * sinf(clock * 3), 23 + 5 * k,
                             Fade(PURPLE_NEON, .65f));
        for (int k = 0; k < 9; ++k)
            DrawRectangleRounded({211 + k * 10.f, y - 27, 7, 54}, .7f, 8, GOLD_NEON);
        DrawRectangle(300, int(y) - 30, 53, 60, north[i] ? RED_NEON : CYAN_NEON);
        UI::CenterText(north[i] ? "N" : "S", 326, int(y) - 15, 25, BG);
        DrawRectangle(int(x) - 54, int(y) - 30, 54, 60, RED_NEON);
        DrawRectangle(int(x), int(y) - 30, 54, 60, CYAN_NEON);
        UI::CenterText("N", int(x) - 27, int(y) - 15, 25, BG);
        UI::CenterText("S", int(x) + 27, int(y) - 15, 25, BG);
        for (int sign : {-1, 1})
            DrawCircle(int(x) + sign * 34, int(y) + 35, 8, WHITE_TEXT);
        UI::CenterText(i ? "RIGHT DOCK" : "LEFT DOCK", int(dest), int(y) + 54, 16, GOLD_NEON);
    }
}
void CircuitChallenge::Adjust(int row, int change) {
    if (row == 0)
        voltage = std::clamp(voltage + 2 * change, 2, 24);
    else
        closed = !closed;
}
string CircuitChallenge::Label(int row) const {
    if (row == 0) return "Supply     " + to_string(voltage) + " V";
    return closed ? "Switch     Closed" : "Switch     Open";
}
string CircuitChallenge::Reading() const {
    return "R = 12 ohm      /      I = " + Number(Current()) + " A";
}
void CircuitChallenge::Draw(float t, float clock) const {
    Color c = closed ? CYAN_NEON : Color{71, 110, 132, 255};
    Beam({193, 316}, {328, 316}, c);
    Beam({455, 316}, {769, 316}, c);
    Beam({769, 316}, {769, 555}, c);
    Beam({769, 555}, {193, 555}, c);
    Beam({193, 555}, {193, 454}, c);
    Beam({193, 414}, {193, 316}, c);
    Beam({152, 414}, {234, 414}, GOLD_NEON);
    Beam({172, 454}, {214, 454}, GOLD_NEON);
    UI::Text("+", 124, 396, 28, GOLD_NEON);
    UI::CenterText(TextFormat("%d V", voltage), 274, 420, 23, GOLD_NEON);
    Beam({328, 316}, closed ? Vector2{455, 316} : Vector2{433, 260}, TRAIL_NEON);
    for (float x : {328, 455})
        DrawCircleV({x, 316}, 9, WHITE_TEXT);
    for (int i = 0; i < 2; ++i) {
        float y = i ? 555 : 316;
        DrawRectangleRounded({521, y - 26, 140, 52}, .23f, 8, PANEL_HI);
        DrawRectangleRoundedLinesEx({521, y - 26, 140, 52}, .23f, 8, 2, PURPLE_NEON);
        UI::CenterText(i ? "8 ohm" : "4 ohm", 591, int(y) - 13, 22);
    }
    DrawCircle(492, 436, 75, {13, 25, 41, 255});
    DrawRing({492, 436}, 66, 71, 120, 420, 72, Fade(c, .25f));
    if (closed)
        DrawRing({492, 436}, 66, 71, 120, 120 + 150 * Current(), 72,
                 Solved() ? TRAIL_NEON : GOLD_NEON);
    UI::CenterText(TextFormat("%.2f A", Current()), 492, 420, 27, c);
    if (closed && t > 0) Lamp({769, 320 + fmodf(clock * 100 * Current(), 230)}, c, clock);
    UI::CenterText(closed ? "CLOSED LOOP" : "OPEN SWITCH", 483, 613, 17, c);
}
