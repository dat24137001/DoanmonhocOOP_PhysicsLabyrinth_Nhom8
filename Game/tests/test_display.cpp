// test_display.cpp - Kiem tra co gian va quy doi click khong can GPU.
// Kiem tra cong thuc co gian va toa do chuot, khong can mo cua so Raylib.
#include "Renderer.h"
#include "GameText.h"
// Giu assert hoat dong ngay ca khi build Release.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <cmath>
#include <iostream>

// So sanh so thuc voi sai so 0.01 do lam tron float.
bool Near(float first, float second) {
    float difference = std::fabs(first - second);
    return difference < 0.01f;
}

// Kiem tra 8 kich thuoc man hinh va toa do 4 level.
int main() {
    const int widths[] = {720, 1152, 1440, 1920, 1366, 2560, 3440, 1080};
    const int heights[] = {430, 688, 860, 1080, 768, 1440, 1440, 1920};
    // Duyet cac do phan giai, kiem tra khung nam tron trong cua so.
    for (int i = 0; i < 8; i++) {
        Rectangle area = UI::FitCanvas(widths[i], heights[i]);
        assert(area.x >= -0.01f && area.y >= -0.01f);
        assert(Near(area.width / Cfg::WINDOW_W, area.height / Cfg::WINDOW_H));
        assert(area.width <= widths[i] + 0.01f);
        assert(area.height <= heights[i] + 0.01f);
        Vector2 screenCenter = {area.x + area.width / 2, area.y + area.height / 2};
        Vector2 center = UI::ToCanvas(screenCenter, area);
        assert(Near(center.x, 720) && Near(center.y, 430));
        // Gia lap click vao nut START va tam o cuoi me cung cua moi level.
        Rectangle button = GameText::MENU_BUTTONS[0];
        Vector2 startButton = {button.x + button.width / 2, button.y + button.height / 2};
        Vector2 physical = {area.x + startButton.x * area.width / Cfg::WINDOW_W,
                            area.y + startButton.y * area.height / Cfg::WINDOW_H};
        Vector2 click = UI::ToCanvas(physical, area);
        assert(Near(click.x, startButton.x) && Near(click.y, startButton.y));
        const int sizes[] = {6, 8, 10, 12};
        // Gia lap click tam o E cua tung level.
        for (int j = 0; j < 4; j++) {
            int cell = UI::CellSize(sizes[j]);
            // Gia tri mong doi duoc tinh doc lap de kiem tra ham CellSize.
            const int expectedCells[4] = {88, 66, 52, 44};
            assert(cell == expectedCells[j]);
            int edge = cell * sizes[j];
            int boardLeft = Cfg::BOARD_X + (Cfg::BOARD_W - edge) / 2;
            int boardTop = Cfg::BOARD_Y + (Cfg::BOARD_H - edge) / 2;
            Rectangle board = UI::MazeBounds(sizes[j]);
            assert(Near(board.x, boardLeft));
            assert(Near(board.y, boardTop));
            assert(Near(board.width, edge));
            assert(Near(board.height, edge));
            assert(board.y + board.height <= 722);
            float x = boardLeft + edge - cell / 2.0f;
            float y = boardTop + edge - cell / 2.0f;
            Vector2 real = {area.x + x * area.width / Cfg::WINDOW_W,
                            area.y + y * area.height / Cfg::WINDOW_H};
            Vector2 virtualPoint = UI::ToCanvas(real, area);
            int row = (int)(virtualPoint.y - boardTop) / cell;
            int col = (int)(virtualPoint.x - boardLeft) / cell;
            assert(row == sizes[j] - 1 && col == sizes[j] - 1);
            // TC-MZ-09: test ca chu GO va mui ten, khong chi tam o E.
            const int right = boardLeft + edge;
            const int exitY = boardTop + edge - cell + cell / 2;
            for (int dy : {-34, -27, -21, 0}) {
                Vector2 pos = {area.x + (right + 22) * area.width / Cfg::WINDOW_W,
                               area.y + (exitY + dy) * area.height / Cfg::WINDOW_H};
                assert(UI::HitEastExit(UI::ToCanvas(pos, area), right, exitY, cell));
            }
            assert(!UI::HitEastExit({float(right + 22), float(exitY - 47)}, right, exitY, cell));
            assert(!UI::HitEastExit({float(right - 1), float(exitY)}, right, exitY, cell));
            assert(!UI::HitEastExit({float(right + 48), float(exitY)}, right, exitY, cell));
        }
        Vector2 outside = UI::ToCanvas({area.x - 1, area.y + 10}, area);
        assert(outside.x < 0 && outside.y < 0);
    }
    // Kiem tra truong hop khung co kich thuoc 0.
    assert(UI::CellSize(0) == 0);
    Rectangle empty = UI::FitCanvas(0, 0);
    Vector2 invalid = UI::ToCanvas({1, 1}, empty);
    assert(invalid.x < 0 && invalid.y < 0);
    std::cout << "Display tests passed: 8 screen sizes, 32 exit-cell and 128 GO/arrow clicks, outside/empty canvas." << std::endl;
    return 0;
}
