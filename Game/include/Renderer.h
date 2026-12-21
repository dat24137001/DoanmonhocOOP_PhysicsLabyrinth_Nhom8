// Renderer.h - Khai bao ham do hoa trong namespace UI; khong phai lop Renderer.
#ifndef RENDERER_H
#define RENDERER_H
#include "Config.h"
#include "Maze.h"
#include <string>

namespace UI {
// Cac ham nay dung chung cho main, menu, nut bam va me cung.
// Tinh kich thuoc mot o theo kich thuoc ma tran.
int CellSize(int mazeSize);
// Tinh hinh chu nhat bao quanh me cung, dung chung cho ve va click.
Rectangle MazeBounds(int mazeSize);
// Nhan GO nam cao hon mui ten. Dung chung vi tri khi ve va khi nhan chuot.
constexpr int GO_FONT_SIZE = 14;
inline Rectangle GoLabelBounds(int rightEdge, int exitY) {
    return {float(rightEdge + 4), float(exitY - 37), 36.0f, 20.0f};
}
inline bool HitEastExit(Vector2 mouse, int rightEdge, int exitY, int cell) {
    const float dy = mouse.y - exitY;
    const bool arrow = mouse.x >= rightEdge && mouse.x <= rightEdge + 46 &&
                       dy > -cell * .46f && dy < cell * .46f;
    return arrow || (cell >= 40 && CheckCollisionPointRec(mouse, GoLabelBounds(rightEdge, exitY)));
}
// Chon mau neon theo kich thuoc level.
Color SectorColor(int mazeSize);
// Tinh vung hien thi de giu ti le 1440x860.
void BeginCanvas(Rectangle area);
void EndCanvas();
Rectangle FitCanvas(int width, int height);
Vector2 ToCanvas(Vector2 mouse, Rectangle screenArea);
void UpdateMouse(Rectangle screenArea);
Vector2 MousePosition();
float Width(const char* text, int size);
void LoadFonts();
void UnloadFonts();
void Glow(Vector2 center, float radius, Color inner, Color outer);
void Background(float time, bool strongGlow = false);
void Panel(Rectangle bounds, Color outline, float glow = 0.4f);
void Text(const char* text, int x, int y, int size, Color color = Cfg::WHITE_TEXT);
void CenterText(const char* text, int centerX, int y, int size, Color color = Cfg::WHITE_TEXT);
void WrapText(const std::string& text, int x, int y, int size, int maxWidth,
              Color color = Cfg::WHITE_TEXT, int lineGap = 7);
bool Button(Rectangle bounds, const char* label, Color accent, bool enabled = true,
            int fontSize = 22);
void StatusBar(Rectangle bounds, float proportion, Color color);
void MazeBoard(const Maze& maze, int playerRow, int playerCol, int robotRow, int robotCol,
               float time, bool showAll, float exitProgress = 0.0f);
void TinyRobot(int x, int y, int size, Color color, float time, bool enemy = false);
void Badge(int x, int y, const char* symbol, Color color, int cellSize);
} // namespace UI

#endif // RENDERER_H
