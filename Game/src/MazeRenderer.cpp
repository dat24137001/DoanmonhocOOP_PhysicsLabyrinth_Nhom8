// MazeRenderer.cpp - Chi doc du lieu Maze de ve san, tuong, ky hieu, nhan vat va hieu ung.
#include "Renderer.h"
#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <utility>

namespace UI {
namespace {
// Doi do trong suot cua ban sao mau.
Color Alpha(Color color, unsigned char a) {
    color.a = a;
    return color;
}

// Tao gia tri tuan hoan 0..1 cho hieu ung neon.
float Pulse(float time, float frequency = 2.1f) {
    return (std::sin(time * frequency) + 1.0f) * 0.5f;
}
// Moi buc tuong trong ma tran deu nam ngang hoac thang dung.
// Chuyen hai dau va do day thanh hinh chu nhat, khong can vector phap tuyen.
Rectangle WallRectangle(Vector2 start, Vector2 end, float thickness) {
    Rectangle wall;
    if (start.y == end.y) {
        wall.x = start.x;
        wall.y = start.y - thickness / 2;
        wall.width = end.x - start.x;
        wall.height = thickness;
    }
    else {
        wall.x = start.x - thickness / 2;
        wall.y = start.y;
        wall.width = thickness;
        wall.height = end.y - start.y;
    }
    return wall;
}

// Tao mot hinh chu nhat lon hon de ve vien neon quanh than tuong.
Rectangle ExpandWall(Rectangle wall, float amount) {
    wall.x = wall.x - amount;
    wall.y = wall.y - amount;
    wall.width = wall.width + amount * 2;
    wall.height = wall.height + amount * 2;
    return wall;
}

// Ve doan tuong kim loai. Chi 2 truong hop ngang/doc, de giai thich bang hinh hoc.
void TechWall(Vector2 start, Vector2 end, int cellSize, Color accent, bool outer) {
    float thickness = cellSize * 0.18f;
    if (outer) {
        thickness = cellSize * 0.21f;
    }
    if (thickness < 8.0f) {
        thickness = 8.0f;
    }
    Rectangle wall = WallRectangle(start, end, thickness);
    bool horizontal = start.y == end.y;

    // Buoc 1: bong do mau den de tuong noi len khoi san.
    Rectangle shadow = ExpandWall(wall, 2.0f);
    shadow.x = shadow.x + 2;
    shadow.y = shadow.y + 3;
    DrawRectangleRec(shadow, {0, 3, 10, 220});

    // Buoc 2: hai lop glow mo. Lop gan tuong co do duc cao hon.
    Rectangle outerGlow = ExpandWall(wall, 4.0f);
    Rectangle innerGlow = ExpandWall(wall, 2.0f);
    DrawRectangleRec(outerGlow, Alpha(accent, 20));
    DrawRectangleRec(innerGlow, Alpha(accent, 48));
    DrawRectangleRec(wall, {14, 31, 53, 255});

    // Buoc 3: ve be mat kim loai gradient, canh sang va canh toi.
    int left = static_cast<int>(wall.x);
    int top = static_cast<int>(wall.y);
    int width = static_cast<int>(wall.width);
    int height = static_cast<int>(wall.height);
    Color metalLight = {92, 137, 167, 255};
    Color metalDark = {22, 42, 71, 255};
    if (horizontal) {
        DrawRectangleGradientV(left, top, width, height, metalLight, metalDark);
        DrawRectangle(left, top, width, 2, accent);
        DrawRectangle(left, top + height - 2, width, 2, {5, 14, 30, 255});
    }
    else {
        DrawRectangleGradientH(left, top, width, height, metalLight, metalDark);
        DrawRectangle(left, top, 2, height, accent);
        DrawRectangle(left + width - 2, top, 2, height, {5, 14, 30, 255});
    }

    // Buoc 4: chot noi tai hai dau. Cac doan gap nhau khong lo khe ho.
    Vector2 ends[2] = {start, end};
    for (int i = 0; i < 2; i++) {
        float capSize = thickness * 0.78f;
        Rectangle cap = {ends[i].x - capSize / 2, ends[i].y - capSize / 2, capSize, capSize};
        DrawRectangleRounded(cap, 0.18f, 4, {51, 80, 108, 255});
        DrawRectangleLinesEx(cap, 1.0f, Alpha(accent, 175));
    }
    // Chot LED o giua; ve chi tiet nay nho de khong che loi di.
    int centerX = static_cast<int>((start.x + end.x) / 2);
    int centerY = static_cast<int>((start.y + end.y) / 2);
    DrawCircle(centerX, centerY, 2.7f, {5, 15, 29, 255});
    DrawCircle(centerX, centerY, 1.4f, accent);
}

// Tim diem tren doan tuong: ratio = 0 la dau, ratio = 1 la cuoi.
Vector2 WallPoint(Vector2 start, Vector2 end, float ratio) {
    Vector2 point;
    point.x = start.x + (end.x - start.x) * ratio;
    point.y = start.y + (end.y - start.y) * ratio;
    return point;
}

// Cong thoat co mau vang rieng va khoa do. Khi mo, giu lai hai manh tuong.
void BreachWall(Vector2 start, Vector2 end, int cellSize, bool broken, float time) {
    if (broken) {
        Vector2 firstEnd = WallPoint(start, end, 0.15f);
        Vector2 secondStart = WallPoint(start, end, 0.85f);
        TechWall(start, firstEnd, cellSize, Cfg::GREEN_NEON, true);
        TechWall(secondStart, end, cellSize, Cfg::GREEN_NEON, true);
        return;
    }
    float pulse = Pulse(time, 4.0f);
    int opacity = 45 + static_cast<int>(65 * pulse);
    Rectangle wall = WallRectangle(start, end, cellSize * 0.23f);
    Rectangle glow = ExpandWall(wall, 6.0f);
    DrawRectangleRec(glow, Alpha(Cfg::GOLD_NEON, opacity));
    TechWall(start, end, cellSize, Cfg::GOLD_NEON, true);

    // Ve khoa o tam va vet nut bang cac diem lien tiep.
    float phase = 0.5f + 0.34f * std::sin(time * 3.2f);
        Vector2 middle = WallPoint(start, end, phase);
    UI::Glow(middle, cellSize * 0.36f, Alpha(Cfg::GOLD_NEON, 100), Alpha(Cfg::GOLD_NEON, 0));
    Vector2 crack[4];
    crack[0] = WallPoint(start, end, 0.30f);
    crack[1] = WallPoint(start, end, 0.43f);
    crack[2] = WallPoint(start, end, 0.56f);
    crack[3] = WallPoint(start, end, 0.70f);
    float offset = cellSize * 0.13f;
    if (start.y == end.y) {
        crack[0].y = crack[0].y - offset;
        crack[1].y = crack[1].y + offset;
        crack[2].y = crack[2].y - offset;
        crack[3].y = crack[3].y + offset;
    }
    else {
        crack[0].x = crack[0].x - offset;
        crack[1].x = crack[1].x + offset;
        crack[2].x = crack[2].x - offset;
        crack[3].x = crack[3].x + offset;
    }
    for (int i = 0; i < 3; i++) {
        DrawLineEx(crack[i], crack[i + 1], 2.4f, Cfg::RED_NEON);
    }
    DrawCircle(static_cast<int>(middle.x), static_cast<int>(middle.y), 3.5f, Cfg::WHITE_TEXT);
}
// Ve mot doan duong da di bang cac net thang tu tam o cu den tam o moi.
// Net mo ben ngoai tao glow; net mong ben trong la loi phat sang.
void DrawTrailSegment(Vector2 start, Vector2 end, int cellSize, bool latest, float time) {
    float glowWidth = cellSize * 0.25f;
    float innerWidth = cellSize * 0.14f;
    float coreWidth = cellSize * 0.065f;
    if (coreWidth < 3.0f) {
        coreWidth = 3.0f;
    }
    Color outerColor = Alpha(Cfg::TRAIL_NEON, 35);
    Color innerColor = Alpha(Cfg::TRAIL_NEON, 90);
    Color coreColor = Alpha(Cfg::TRAIL_NEON, 210);

    // Buoc vua di qua sang hon; hieu ung xung thay doi theo thoi gian.
    if (latest) {
        float pulse = Pulse(time, 5.0f);
        int glowOpacity = 55 + static_cast<int>(pulse * 55);
        outerColor = Alpha(Cfg::TRAIL_NEON, glowOpacity);
        innerColor = Alpha(Cfg::TRAIL_NEON, 175);
        coreColor = Cfg::TRAIL_LATEST;
    }

    // Bong toi giup duong di noi bat ca tren nen Signal Zone mau tim.
    DrawLineEx(start, end, innerWidth + 3.0f, {3, 18, 28, 210});
    DrawLineEx(start, end, glowWidth, outerColor);
    DrawLineEx(start, end, innerWidth, innerColor);
    DrawLineEx(start, end, coreWidth, coreColor);

    // Hai cham sang noi lien cac doan tai goc re, khong bi dut net.
    int startX = static_cast<int>(start.x);
    int startY = static_cast<int>(start.y);
    int endX = static_cast<int>(end.x);
    int endY = static_cast<int>(end.y);
    float nodeRadius = coreWidth / 2.0f + 1.0f;
    DrawCircle(startX, startY, nodeRadius, coreColor);
    DrawCircle(endX, endY, nodeRadius, coreColor);

    if (latest) {
        // Vong xung o giua doan vua di, khong che mat bieu tuong trong o.
        float phase = 0.5f + 0.34f * std::sin(time * 3.2f);
        Vector2 middle = WallPoint(start, end, phase);
        float radius = cellSize * 0.11f;
        UI::Glow(middle, radius * 2.0f, outerColor, Alpha(Cfg::TRAIL_NEON, 0));
        int middleX = static_cast<int>(middle.x);
        int middleY = static_cast<int>(middle.y);
        DrawCircleLines(middleX, middleY, radius, Cfg::TRAIL_LATEST);
        DrawCircle(middleX, middleY, radius * 0.45f, Cfg::TRAIL_LATEST);
    }
}

// Duyet ma tran va ve moi canh dung mot lan: chi can Dong va Nam.
// Khong ve vet xuyen tuong khi xem lai du lieu tu phien ban cu.
void DrawTravelTrail(const Maze& maze, int boardLeft, int boardTop, int cellSize,
                     bool showAll, float time) {
    int mazeSize = maze.Size();
    for (int row = 0; row < mazeSize; row++) {
        for (int col = 0; col < mazeSize; col++) {
            const MazeCell& tile = maze.At(row, col);
            if (!showAll && !tile.seen) {
                continue;
            }
            Vector2 start;
            start.x = boardLeft + col * cellSize + cellSize / 2;
            start.y = boardTop + row * cellSize + cellSize / 2;

            // Dong = 1: noi den o ben phai neu da di qua va loi di con mo.
            if (maze.HasTrail(row, col, 1)) {
                int nextCol = col + 1;
                if (maze.CanMove(row, col, row, nextCol)) {
                    const MazeCell& nextTile = maze.At(row, nextCol);
                    if (showAll || nextTile.seen) {
                        Vector2 end = start;
                        end.x = end.x + cellSize;
                        bool latest = maze.IsLatestTrail(row, col, 1);
                        DrawTrailSegment(start, end, cellSize, latest, time);
                    }
                }
            }

            // Nam = 2: noi den o ben duoi theo cung nguyen tac.
            if (maze.HasTrail(row, col, 2)) {
                int nextRow = row + 1;
                if (maze.CanMove(row, col, nextRow, col)) {
                    const MazeCell& nextTile = maze.At(nextRow, col);
                    if (showAll || nextTile.seen) {
                        Vector2 end = start;
                        end.y = end.y + cellSize;
                        bool latest = maze.IsLatestTrail(row, col, 2);
                        DrawTrailSegment(start, end, cellSize, latest, time);
                    }
                }
            }
        }
    }
}
} // namespace
// Tinh kich thuoc o va ve tung lop: san, dau vet duong di, ky hieu, tuong, robot.
void MazeBoard(const Maze& maze, int playerRow, int playerCol, int robotRow, int robotCol, float time, bool showAll,
               float exitProgress) {
    const int mazeSize = maze.Size();
    // Tinh kich thuoc o, gioi han de ban do vua vung ve.
    int cell = CellSize(mazeSize);
    Color sectorColor = SectorColor(mazeSize);
    const int gridSize = cell * mazeSize;
    // Can giua ma tran trong khu vuc ban do.
    Rectangle board = MazeBounds(mazeSize);
    int boardLeft = static_cast<int>(board.x);
    int boardTop = static_cast<int>(board.y);
    // Khung san kim loai va cac diem neo o bon goc.
    Rectangle frame = ExpandWall(board, 11.0f);
    DrawRectangleRounded(frame, 0.025f, 6, {5, 12, 26, 255});
    DrawRectangleLinesEx(frame, 2.0f, Alpha(sectorColor, 160));
    Rectangle outerFrame = ExpandWall(frame, 4.0f);
    DrawRectangleLinesEx(outerFrame, 1.0f, Alpha(sectorColor, 55));
    // Duyet hang/cot cua ma tran; moi o ve theo toa do pixel.
    for (int row = 0; row < mazeSize; row++) {
        for (int col = 0; col < mazeSize; col++) {
            // Tham chieu const: chi doc du lieu, khong thay doi event/tuong.
            const MazeCell& tile = maze.At(row, col);
            const bool visible = showAll || tile.seen;
            int x = boardLeft + col * cell;
            int y = boardTop + row * cell;
            // Mau nen co ban; o da tham va o dang dung co mau rieng.
            Color base = {10, 19, 35, 255};
            int floorAlpha = 8;
            if (visible) {
                floorAlpha = 35;
                if (tile.visited) {
                    base = {21, 67, 81, 255};
                }
                else {
                    base = ColorTint({59, 77, 87, 255}, sectorColor);
                }
            }
            if (row == playerRow && col == playerCol) {
                base = {19, 96, 115, 255};
            }
            Color bottom = base;
            if (visible) {
                bottom.r = (unsigned char)(base.r * .65f);
                bottom.g = (unsigned char)(base.g * .65f);
                bottom.b = (unsigned char)(base.b * .75f);
            }
            DrawRectangleGradientV(x + 1, y + 1, cell - 2, cell - 2, base, bottom);
            if (visible && tile.encounterZone && tile.IsNewForQuiz() && !tile.event) {
                // Nen tim phan biet Signal Zone voi o thuong ngay ca khi o nho.
                DrawRectangle(x + 5, y + 5, cell - 10, cell - 10, Alpha(Cfg::PURPLE_NEON, 43));
            }
            if (visible && maze.CanMove(playerRow, playerCol, row, col)) {
                Vector2 mouse = MousePosition();
                Rectangle room = {(float)x, (float)y, (float)cell, (float)cell};
                if (CheckCollisionPointRec(mouse, room)) {
                    DrawRectangle(x + 4, y + 4, cell - 8, cell - 8, Alpha(Cfg::GREEN_NEON, 52));
                }
            }
            // San phong thi nghiem: tam kim loai voi cheo sang nhe.
            DrawRectangleLines(x + 3, y + 3, cell - 6, cell - 6,
                               Alpha(Cfg::CYAN_NEON, floorAlpha));
            if (visible && cell >= 40) {
                DrawLine(x + cell / 5, y + cell / 5, x + cell / 3, y + cell / 5,
                         Alpha(Cfg::CYAN_NEON, 57));
                DrawCircle(x + cell / 5, y + cell * 4 / 5, 1, Alpha(Cfg::CYAN_NEON, 100));
            }
        }
    }

    // Ve vet duong sau TOAN BO san, truoc ky hieu va tuong.
    // Neu ve ngay trong vong lap san, o ke tiep se che mat nua doan duong.
    DrawTravelTrail(maze, boardLeft, boardTop, cell, showAll, time);

    // Ve ky hieu tren lop duong di de van nhin ro vat pham va Signal Zone.
    for (int row = 0; row < mazeSize; row++) {
        for (int col = 0; col < mazeSize; col++) {
            const MazeCell& tile = maze.At(row, col);
            bool visible = showAll || tile.seen;
            int x = boardLeft + col * cell;
            int y = boardTop + row * cell;
            // O chua mo suong mu chi ve nen va dau hoi mo, khong lo event.
            if (!visible && !maze.IsExitCell(row, col)) {
                if (cell > 34 && (row + col) % 3 == 0) {
                    CenterText("?", x + cell / 2, y + cell / 2 - 10, 18, {51, 77, 110, 255});
                }
                continue;
            }
            // Tam o dung de dat bieu tuong, khong phai toa do logic.
            int centerX = x + cell / 2;
            int centerY = y + cell / 2;
            // Ve dau da tra loi o goc de khong che robot, duong di va vat pham.
            if (tile.HasAnswer()) {
                const float r = cell * .105f;
                Vector2 pin{x + cell * .76f, y + cell * .24f};
                DrawCircleV(pin, r * 1.16f, {8, 38, 42, 255});
                DrawRing(pin, r * .82f, r, 0, 360, 24, Cfg::TRAIL_NEON);
                Vector2 bend{pin.x-r*.12f, pin.y+r*.33f};
                DrawLineEx({pin.x-r*.49f, pin.y}, bend, 1.7f, Cfg::WHITE_TEXT);
                DrawLineEx(bend, {pin.x+r*.47f, pin.y-r*.40f}, 1.7f, Cfg::WHITE_TEXT);
                float t = (time - tile.answeredAt) / .75f;
                if (t >= 0 && t < 1) {
                    float wave = cell * (.20f + .23f * t);
                    DrawRing({(float)centerX, (float)centerY}, wave-2, wave,
                             0, 360, 40, Alpha(Cfg::TRAIL_NEON, (int)(180*(1-t))));
                }
            }
            // Tin hieu nguy co: cac vet song neon tim giong "bui co" trong Pokemon.
            // Khi buoc vao, chi CO TY LE gap cau hoi (khong phai lan nao cung gap).
            if (tile.encounterZone && tile.IsNewForQuiz() && !tile.event && !maze.IsExitCell(row, col)) {
                const int signalAlpha = 160;
                const int questionAlpha = 190;
                Color signal = Alpha(Cfg::PURPLE_NEON, signalAlpha);
                for (int k = 0; k < 3; k++) {
                    float shift = (float)(k - 1) * cell * .18f;
                    DrawLineEx({centerX + shift - cell * .12f, centerY + cell * .17f},
                               {centerX + shift, centerY - cell * .11f}, 1.8f, signal);
                    DrawLineEx({centerX + shift, centerY - cell * .11f},
                               {centerX + shift + cell * .10f, centerY + cell * .11f}, 1.8f, signal);
                }
                if (cell >= 42) {
                    CenterText("?", centerX, centerY - cell / 3, 13,
                               Alpha(Cfg::PURPLE_NEON, questionAlpha));
                }
            }
            // O E mau vang khi tuong dong, mau xanh khi tuong da pha.
            if (maze.IsExitCell(row, col)) {
                Color exitColor = Cfg::GOLD_NEON;
                if (maze.ExitBroken()) {
                    exitColor = Cfg::GREEN_NEON;
                }
                float pulse = 0.65f + 0.35f * Pulse(time, 3.2f);
                UI::Glow({(float)centerX, (float)centerY}, cell * .47f,
                         Alpha(exitColor, (unsigned char)(85 * pulse)), Alpha(exitColor, 0));
                Vector2 hub = {(float)centerX, (float)centerY};
                DrawPoly(hub, 6, cell * .31f, 30, {58, 39, 42, 255});
                DrawPolyLinesEx(hub, 6, cell * .31f, 30, 2.4f, exitColor);
                for (int blade = 0; blade < 3; ++blade) {
                    float angle = 120.0f * blade + time * 28.0f;
                    DrawRing(hub, cell * .36f, cell * .40f, angle, angle + 76, 16, exitColor);
                }
                DrawRing({(float)centerX, (float)centerY}, cell * .30f, cell * .34f, 0, 360, 32,
                         Alpha(exitColor, 130));
                CenterText("E", centerX, centerY - 11, 22, exitColor);
            }
            else if (row == maze.StartRow() && col == maze.StartCol()) {
                UI::Glow({(float)centerX, (float)centerY}, cell * .38f, Alpha(Cfg::GREEN_NEON, 86),
                         Alpha(Cfg::GREEN_NEON, 0));
                DrawCircleLines(centerX, centerY, cell * .28f, Cfg::GREEN_NEON);
                if (playerRow != row || playerCol != col) {
                    CenterText("S", centerX, centerY - 10, 20, Cfg::GREEN_NEON);
                }
            }
            if (tile.event) {
                // Chon hinh ve theo loai event cua o.
                switch (tile.event->Kind()) {
                case TileKind::Trap:
                    DrawTriangle({(float)centerX, (float)(centerY - cell * .21f)},
                                 {(float)(centerX - cell * .19f), (float)(centerY + cell * .17f)},
                                 {(float)(centerX + cell * .19f), (float)(centerY + cell * .17f)},
                                 Cfg::RED_NEON);
                    CenterText("!", centerX, centerY - 8, 17, WHITE);
                    break;
                case TileKind::Medkit: {
                    Rectangle kit = {centerX - cell*.21f, centerY - cell*.16f, cell*.42f, cell*.32f};
                    DrawRectangleRounded(kit, .30f, 8, {160, 255, 214, 255});
                    DrawRectangleRoundedLinesEx({centerX-cell*.09f, centerY-cell*.22f,
                                                cell*.18f, cell*.10f}, .4f, 6, 2, Cfg::GREEN_NEON);
                    const Color ink{12, 87, 78, 255};
                    DrawRectangle(centerX-cell*.045f, centerY-cell*.11f, cell*.09f, cell*.22f, ink);
                    DrawRectangle(centerX-cell*.11f, centerY-cell*.045f, cell*.22f, cell*.09f, ink);
                    break;
                }
                case TileKind::Supply: {
                    // Three faces of an amber supply crate.
                    Vector2 top{(float)centerX, centerY-cell*.25f};
                    Vector2 left{centerX-cell*.21f, centerY-cell*.13f};
                    Vector2 right{centerX+cell*.21f, left.y};
                    Vector2 seam{(float)centerX, (float)centerY};
                    Vector2 foot{seam.x, centerY+cell*.23f};
                    Vector2 lo{left.x, left.y+cell*.23f}, ro{right.x, lo.y};
                    DrawTriangle(top, left, seam, {255, 210, 133, 255});
                    DrawTriangle(top, seam, right, {255, 210, 133, 255});
                    DrawTriangle(left, lo, foot, {206, 121, 64, 255});
                    DrawTriangle(left, foot, seam, {206, 121, 64, 255});
                    DrawTriangle(seam, foot, ro, {146, 79, 54, 255});
                    DrawTriangle(seam, ro, right, {146, 79, 54, 255});
                    DrawLineEx(left, seam, 2, Cfg::GOLD_NEON);
                    DrawLineEx(seam, right, 2, Cfg::GOLD_NEON);
                    DrawLineEx(seam, foot, 2, Cfg::GOLD_NEON);
                    break;
                }
                case TileKind::Checkpoint: {
                    Vector2 mast{centerX-cell*.11f, centerY-cell*.24f};
                    DrawLineEx(mast, {mast.x, centerY+cell*.22f}, 3, Cfg::WHITE_TEXT);
                    DrawTriangle(mast, {mast.x, mast.y+cell*.27f},
                                 {centerX+cell*.21f, mast.y+cell*.12f}, Cfg::PURPLE_NEON);
                    DrawEllipse(centerX-cell*.11f, centerY+cell*.22f, cell*.12f, cell*.035f, Cfg::PURPLE_NEON);
                    break;
                }
                case TileKind::Portal: {
                    const char label[] = {maze.PortalLabel(row, col), 0};
                    Color tint = label[0] == 'A' ? Cfg::CYAN_NEON : Cfg::PURPLE_NEON;
                    Vector2 p{float(centerX), float(centerY)};
                    Glow(p, cell * .65f, Fade(tint, .52f), Fade(tint, 0));
                    DrawCircleV(p, cell * .29f, {6, 14, 34, 255});
                    DrawRing(p, cell * .26f, cell * .30f, 0, 360, 48, tint);
                    // Hai vong quay nguoc chieu nhung chu dung yen de de doc.
                    for (int k = 0; k < 3; ++k) {
                        float a = k * 120 + (label[0] == 'A' ? 1 : -1) * time * 94;
                        DrawRing(p, cell * .34f, cell * .39f, a, a + 72, 16, tint);
                        DrawCircleV({p.x + cell * .36f * cosf(a * DEG2RAD),
                                     p.y + cell * .36f * sinf(a * DEG2RAD)}, 2, WHITE);
                    }
                    CenterText(label, centerX, centerY - int(cell*.22f), int(cell*.43f), WHITE);
                    break;
                }
                case TileKind::Boss:
                    Badge(centerX, centerY, "*", Cfg::RED_NEON, cell);
                    break;
                default:
                    break;
                }
            }
        }
    }
    // chi ve MOT lan moi canh tuong: tranh chong vien, duong vao ro net.
    // Fog of War: canh giua 2 o duoc ve neu it nhat mot trong 2 o da mo.
    // Cac buc tuong ngoai va tuong trong cung mot phong cach 3D - NEON.
    // Canh nam ngang: 0 = tren, n = duoi, cac canh giua dung SOUTH cua o tren.
    for (int edgeRow = 0; edgeRow <= mazeSize; edgeRow++) {
        for (int col = 0; col < mazeSize; col++) {
            int sourceRow = edgeRow - 1;
            int face = 2;
            bool shown = showAll;
            if (edgeRow == 0) {
                sourceRow = 0;
                face = 0;
                shown = shown || maze.At(0, col).seen;
            }
            else if (edgeRow == mazeSize) {
                shown = shown || maze.At(mazeSize - 1, col).seen;
            }
            else {
                shown = shown || maze.At(edgeRow - 1, col).seen || maze.At(edgeRow, col).seen;
            }
            // Danh dau canh thoat de ve dac biet, ke ca sau khi tuong da mo.
            const bool exitEdge =
                edgeRow == mazeSize && maze.IsExitCell(sourceRow, col) && face == maze.ExitDirection();
            // Khi tuong da vo, Maze::BreakExitWall() dat wall=false;
            // van ve duoc HAI MANH TUONG VO con lai (khong de tuong bien mat hoan toan).
            if (!shown || (!exitEdge && !maze.At(sourceRow, col).wall[face])) {
                continue;
            }
            Vector2 start = {static_cast<float>(boardLeft + col * cell), static_cast<float>(boardTop + edgeRow * cell)};
            Vector2 end = {start.x + cell, start.y};
            if (exitEdge) {
                BreachWall(start, end, cell, maze.ExitBroken(), time);
            }
            else {
                TechWall(start, end, cell, sectorColor, edgeRow == 0 || edgeRow == mazeSize);
            }
        }
    }
    // Canh thang dung: 0 = trai, n = phai, canh giua dung EAST cua o ben trai.
    // Duyet hang/cot cua ma tran; moi o ve theo toa do pixel.
    for (int row = 0; row < mazeSize; row++) {
        for (int edgeCol = 0; edgeCol <= mazeSize; edgeCol++) {
            int sourceCol = edgeCol - 1;
            int face = 1;
            bool shown = showAll;
            if (edgeCol == 0) {
                sourceCol = 0;
                face = 3;
                shown = shown || maze.At(row, 0).seen;
            }
            else if (edgeCol == mazeSize) {
                shown = shown || maze.At(row, mazeSize - 1).seen;
            }
            else {
                shown = shown || maze.At(row, edgeCol - 1).seen || maze.At(row, edgeCol).seen;
            }
            // Danh dau canh thoat de ve dac biet, ke ca sau khi tuong da mo.
            const bool exitEdge =
                edgeCol == mazeSize && maze.IsExitCell(row, sourceCol) && face == maze.ExitDirection();
            if (!shown || (!exitEdge && !maze.At(row, sourceCol).wall[face])) {
                continue;
            }
            Vector2 start = {static_cast<float>(boardLeft + edgeCol * cell), static_cast<float>(boardTop + row * cell)};
            Vector2 end = {start.x, start.y + cell};
            if (exitEdge) {
                BreachWall(start, end, cell, maze.ExitBroken(), time);
            }
            else {
                TechWall(start, end, cell, sectorColor, edgeCol == 0 || edgeCol == mazeSize);
            }
        }
    }
    // Mui ten huong RA NGOAI me cung, xuat hien khi thay phong thoat.
    int exitRow = maze.ExitRow();
    int exitCol = maze.ExitCol();
    if (maze.Inside(exitRow, exitCol)) {
        int exitCenterX = boardLeft + exitCol * cell + cell / 2;
        int exitCenterY = boardTop + exitRow * cell + cell / 2;
        Color out = Cfg::GOLD_NEON;
        if (maze.ExitBroken()) {
            out = Cfg::GREEN_NEON;
        }
        if (maze.ExitDirection() == 1) {
            int arrowX = boardLeft + gridSize + 19;
            DrawLineEx({(float)arrowX - 10, (float)exitCenterY}, {(float)arrowX + 11, (float)exitCenterY}, 3.2f, out);
            DrawTriangle({(float)arrowX + 14, (float)exitCenterY}, {(float)arrowX + 4, (float)exitCenterY - 8},
                         {(float)arrowX + 4, (float)exitCenterY + 8}, out);
            if (cell >= 40) {
                const Rectangle go = GoLabelBounds(boardLeft + gridSize, exitCenterY);
                CenterText("GO", int(go.x + go.width / 2), int(go.y + (go.height - GO_FONT_SIZE) / 2),
                           GO_FONT_SIZE, out);
            }
        }
        else {
            int arrowY = boardTop + gridSize + 17;
            DrawLineEx({(float)exitCenterX, (float)arrowY - 10}, {(float)exitCenterX, (float)arrowY + 10}, 3.2f, out);
            DrawTriangle({(float)exitCenterX, (float)arrowY + 14}, {(float)exitCenterX - 8, (float)arrowY + 4},
                         {(float)exitCenterX + 8, (float)arrowY + 4}, out);
        }
    }
    if (maze.Inside(robotRow, robotCol) && (showAll || maze.At(robotRow, robotCol).seen)) {
        int centerX = boardLeft + robotCol * cell + cell / 2;
        int centerY = boardTop + robotRow * cell + cell / 2;
        TinyRobot(centerX, centerY, (int)(cell * .70f), Cfg::RED_NEON, time, true);
    }
    if (maze.Inside(playerRow, playerCol)) {
        int centerX = boardLeft + playerCol * cell + cell / 2;
        int centerY = boardTop + playerRow * cell + cell / 2;
        if (maze.ExitBroken() && maze.IsExitCell(playerRow, playerCol)) {
            float progress = exitProgress;
            if (progress < 0.0f) {
                progress = 0.0f;
            }
            if (progress > 1.0f) {
                progress = 1.0f;
            }
            float distance = progress * cell * 1.1f;
            if (maze.ExitDirection() == 1) {
                centerX = centerX + (int)distance;
            }
            if (maze.ExitDirection() == 2) {
                centerY = centerY + (int)distance;
            }
        }
        // Vong tron o chan cho biet day la nhan vat dang dieu khien.
        if (!maze.ExitBroken()) {
            // Moi dau mui ten chi toi mot o ke co the di, dung dung dieu kien cua Game.
            const int dr[4] = {-1, 0, 1, 0};
            const int dc[4] = {0, 1, 0, -1};
            for (int i = 0; i < 4; ++i) {
                if (!maze.CanMove(playerRow, playerCol, playerRow + dr[i], playerCol + dc[i])) {
                    continue;
                }
                float reach = cell * (0.48f + 0.03f * Pulse(time));
                Vector2 tip = {centerX + dc[i] * reach, centerY + dr[i] * reach};
                float wing = cell * 0.085f;
                Vector2 base = {tip.x - dc[i] * wing, tip.y - dr[i] * wing};
                DrawLineEx({base.x - dr[i] * wing, base.y + dc[i] * wing}, tip, 2.4f, Cfg::WHITE_TEXT);
                DrawLineEx({base.x + dr[i] * wing, base.y - dc[i] * wing}, tip, 2.4f, Cfg::WHITE_TEXT);
            }
            DrawCircleLines(centerX, centerY, cell * 0.38f, Cfg::CYAN_NEON);
        }
        int robotSize = static_cast<int>(cell * 0.70f);
        if (maze.ExitBroken()) {
            robotSize = static_cast<int>(cell * 0.57f);
        }
        TinyRobot(centerX, centerY, robotSize, Cfg::CYAN_NEON, time, false);
    }
    // Khi co robot che tam cong, chuyen nhan len goc tren ben trai.
    auto pinGate = [&](int row, int col) {
        const char tag[] = {maze.PortalLabel(row, col), 0};
        if (!tag[0] || (!showAll && !maze.At(row,col).seen)) return;
        int x = boardLeft + col * cell + cell / 5;
        int y = boardTop + row * cell + cell / 5;
        DrawCircle(x, y, 10, tag[0] == 'A' ? Cfg::CYAN_NEON : Cfg::PURPLE_NEON);
        CenterText(tag, x, y - 8, 16, Cfg::BG);
    };
    pinGate(playerRow, playerCol);
    pinGate(robotRow, robotCol);
    // Nhan toa do ngang va doc.
    for (int i = 0; i < mazeSize; i++) {
        CenterText(TextFormat("%d", i + 1), boardLeft + i * cell + cell / 2, boardTop - 25, 14, Cfg::MUTED_TEXT);
        CenterText(TextFormat("%d", i + 1), boardLeft - 19, boardTop + i * cell + cell / 2 - 8, 14,
                   Cfg::MUTED_TEXT);
    }
}
} // namespace UI
