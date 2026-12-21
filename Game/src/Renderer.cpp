// Renderer.cpp - Cac ham UI dung chung: font, nut, nen, robot, co gian va chuot.
#include "Renderer.h"
#include "rlgl.h"
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
#include <utility>
#include <initializer_list>

namespace UI {
namespace {
// Font Windows co san, khong can tai them file font. Neu khong co thi dung font Raylib.
Font bodyFont;
Font titleFont;
bool bodyLoaded = false;
bool titleLoaded = false;
Vector2 canvasMouse = {-1000.0f, -1000.0f};

// Chon font tieu de/than bai; dung font mac dinh neu tai that bai.
Font SelectFont(int size) {
    if (size >= 32 && titleLoaded) {
        return titleFont;
    }
    if (bodyLoaded) {
        return bodyFont;
    }
    return GetFontDefault();
}

// Do chieu rong chu bang font va co chu thuc te.
float TextWidth(const char* text, int size) {
    Font font = SelectFont(size);
    Vector2 measured = MeasureTextEx(font, text, (float)size, 1.0f);
    return measured.x;
}

// Tao ban sao mau voi do trong suot moi (0..255).
Color Alpha(Color color, unsigned char opacity) {
    color.a = opacity;
    return color;
}

// Doi sin tu [-1,1] sang [0,1] de tao hieu ung nhap nhay.
float Pulse(float time, float frequency = 2.1f) {
    float wave = std::sin(time * frequency);
    float ratio = (wave + 1.0f) / 2.0f;
    return ratio;
}

} // namespace
// Tinh kich thuoc o dung chung cho ve ban do va quy doi click.
int CellSize(int mazeSize) {
    // Tranh phep chia cho 0 neu goi ham voi kich thuoc khong hop le.
    if (mazeSize <= 0) {
        return 0;
    }
    int cellSize = Cfg::GRID_LIMIT / mazeSize;
    if (cellSize > Cfg::MAX_CELL) {
        cellSize = Cfg::MAX_CELL;
    }
    return cellSize;
}

// Can giua ma tran trong khung ban do; cong thuc nay chi nam o mot noi.
Rectangle MazeBounds(int mazeSize) {
    int cellSize = CellSize(mazeSize);
    int gridSize = cellSize * mazeSize;
    int left = Cfg::BOARD_X + (Cfg::BOARD_W - gridSize) / 2;
    int top = Cfg::BOARD_Y + (Cfg::BOARD_H - gridSize) / 2;
    Rectangle bounds;
    bounds.x = static_cast<float>(left);
    bounds.y = static_cast<float>(top);
    bounds.width = static_cast<float>(gridSize);
    bounds.height = static_cast<float>(gridSize);
    return bounds;
}

// Moi level co mot mau rieng; khong lien quan den xac suat cau hoi.
Color SectorColor(int mazeSize) {
    if (mazeSize == 8) {
        Color violet = {168, 143, 255, 255};
        return violet;
    }
    if (mazeSize == 10) {
        Color jade = {72, 237, 179, 255};
        return jade;
    }
    if (mazeSize == 12) {
        Color blue = {100, 181, 255, 255};
        return blue;
    }
    return Cfg::CYAN_NEON;
}

// Can cung mot ty le theo ca hai truc de khong lam me cung bi meo.
// Chon ty le nho hon giua truc X/Y, can giua khung hinh ao.
Rectangle FitCanvas(int width, int height) {
    // Tinh ty le theo chieu ngang va chieu doc.
    float scaleX = (float)width / Cfg::WINDOW_W;
    float scaleY = (float)height / Cfg::WINDOW_H;
    float scale = scaleX;
    if (scaleY < scaleX) {
        scale = scaleY;
    }
    // Kich thuoc sau co gian; dung cung scale de giu ty le.
    float canvasWidth = Cfg::WINDOW_W * scale;
    float canvasHeight = Cfg::WINDOW_H * scale;
    Rectangle area;
    // Can giua khung ao trong cua so that.
    area.x = (width - canvasWidth) / 2.0f;
    area.y = (height - canvasHeight) / 2.0f;
    area.width = canvasWidth;
    area.height = canvasHeight;
    return area;
}

// Giu phep bien doi DPI do BeginDrawing thiet lap. Dung cung he toa do cua so
// voi GetMousePosition va FitCanvas de vi tri ve trung voi vi tri bam.
void BeginCanvas(Rectangle area) {
    rlPushMatrix();
    rlTranslatef(area.x, area.y, 0.0f);
    float zoom = area.width / Cfg::WINDOW_W;
    rlScalef(zoom, zoom, 1.0f);
}

void EndCanvas() {
    rlPopMatrix();
}

// Quy doi chuot tu cua so that ve toa do 1440x860; loai chuot ngoai khung.
Vector2 ToCanvas(Vector2 mouse, Rectangle area) {
    Vector2 result = {-1000.0f, -1000.0f};
    if (area.width <= 0 || area.height <= 0) {
        return result;
    }
    // Chuot o dai vien den khong duoc xem la click trong game.
    float right = area.x + area.width;
    float bottom = area.y + area.height;
    if (mouse.x < area.x || mouse.x >= right) {
        return result;
    }
    if (mouse.y < area.y || mouse.y >= bottom) {
        return result;
    }
    // Tru le can giua, sau do nhan ty le nguoc ve toa do ao.
    float localX = mouse.x - area.x;
    float localY = mouse.y - area.y;
    result.x = localX * Cfg::WINDOW_W / area.width;
    result.y = localY * Cfg::WINDOW_H / area.height;
    return result;
}

// Doc chuot that moi frame va luu toa do ao.
void UpdateMouse(Rectangle screenArea) {
    Vector2 actualMouse = GetMousePosition();
    canvasMouse = ToCanvas(actualMouse, screenArea);
}

// Tra toa do chuot da quy doi de kiem tra click.
Vector2 MousePosition() {
    return canvasMouse;
}

// Tai font Windows neu co; khong bat buoc file font ngoai.
float Width(const char* text, int size) { return TextWidth(text,size); }
void LoadFonts() {
    const char* body = "C:/Windows/Fonts/segoeui.ttf";
    const char* title = "C:/Windows/Fonts/segoeuib.ttf";
    if (!FileExists(body)) {
        body = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";
    }
    if (!FileExists(title)) {
        title = "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf";
    }
    if (FileExists(body)) {
        bodyFont = LoadFontEx(body, 46, nullptr, 0);
        bodyLoaded = bodyFont.texture.id && bodyFont.texture.id != GetFontDefault().texture.id;
        if (bodyLoaded) {
            GenTextureMipmaps(&bodyFont.texture);
            SetTextureFilter(bodyFont.texture, TEXTURE_FILTER_TRILINEAR);
        }
    }
    if (FileExists(title)) {
        titleFont = LoadFontEx(title, 100, nullptr, 0);
        titleLoaded = titleFont.texture.id && titleFont.texture.id != GetFontDefault().texture.id;
        if (titleLoaded) {
            GenTextureMipmaps(&titleFont.texture);
            SetTextureFilter(titleFont.texture, TEXTURE_FILTER_TRILINEAR);
        }
    }
}

void Glow(Vector2 center, float radius, Color inner, Color outer) {
#if RAYLIB_VERSION_MAJOR >= 6
    DrawCircleGradient(center, radius, inner, outer);
#else
    DrawCircleGradient(static_cast<int>(center.x), static_cast<int>(center.y), radius, inner,
                       outer);
#endif
}

// Chi giai phong font da tai thanh cong, truoc khi dong cua so.
void UnloadFonts() {
    if (bodyLoaded) {
        UnloadFont(bodyFont);
        bodyLoaded = false;
    }
    if (titleLoaded) {
        UnloadFont(titleFont);
        titleLoaded = false;
    }
}

// Ve nen gradient, luoi, sao va vach quet chuyen dong.
void Background(float time, bool strongGlow) {
    // Nen game chuyen mau tu tren xuong duoi.
    DrawRectangleGradientV(0, 0, Cfg::WINDOW_W, Cfg::WINDOW_H, {13, 34, 41, 255}, {8, 18, 28, 255});
    int purpleRadius = 260;
    int cyanRadius = 260;
    if (strongGlow) {
        purpleRadius = 380;
        cyanRadius = 400;
    }
    UI::Glow({220.0f, 120.0f}, purpleRadius, Alpha(Cfg::PURPLE_NEON, 31),
             Alpha(Cfg::PURPLE_NEON, 0));
    UI::Glow({1180.0f, 600.0f}, cyanRadius, Alpha(Cfg::CYAN_NEON, 27), Alpha(Cfg::CYAN_NEON, 0));
    for (int x = 0; x < Cfg::WINDOW_W; x += 48) {
        DrawLine(x, 0, x, Cfg::WINDOW_H, Alpha(Cfg::CYAN_NEON, 9));
    }
    for (int y = 0; y < Cfg::WINDOW_H; y += 48) {
        DrawLine(0, y, Cfg::WINDOW_W, y, Alpha(Cfg::CYAN_NEON, 8));
    }
    // Sinh toa do sao tu chi so de khong can cap phat mang moi frame.
    for (int i = 0; i < 30; i++) {
        int speed = 3 + i % 5;
        int offset = static_cast<int>(time * speed);
        int starX = (i * 139 + 47 + offset) % Cfg::WINDOW_W;
        int starY = (i * 233 + 81) % Cfg::WINDOW_H;
        int radius = 1;
        if (i % 7 == 0) {
            radius = 2;
        }
        float brightness = Pulse(time + i);
        int opacity = 60 + static_cast<int>(55 * brightness);
        Color starColor = Alpha(Cfg::WHITE_TEXT, opacity);
        DrawCircle(starX, starY, radius, starColor);
    }
    // fmod giu toa do vach quet trong chieu cao cua so ao.
    float scan = std::fmod(time * 32.0f, (float)Cfg::WINDOW_H);
    DrawRectangle(0, (int)scan, Cfg::WINDOW_W, 2, Alpha(Cfg::CYAN_NEON, 12));
    DrawRectangleGradientH(0, 0, Cfg::WINDOW_W, 4, Cfg::CYAN_NEON, Cfg::PURPLE_NEON);
    DrawRectangle(0, Cfg::WINDOW_H - 2, Cfg::WINDOW_W, 2, Alpha(Cfg::CYAN_NEON, 70));
}

// Ve bong, than bang va vien phat sang.
void Panel(Rectangle bounds, Color outline, float glow) {
    // Buoc 1: bong do lech sang phai va xuong duoi.
    Rectangle shadow = {bounds.x + 5, bounds.y + 7, bounds.width, bounds.height};
    Color shadowColor = {0, 0, 0, 150};
    DrawRectangleRounded(shadow, 0.045f, 8, shadowColor);

    // Buoc 2: vien phat sang gom 2 lop mo, khong can shader.
    int outerOpacity = 18 + static_cast<int>(35 * glow);
    Color outerColor = Alpha(outline, outerOpacity);
    Rectangle halo = {bounds.x - 4, bounds.y - 4, bounds.width + 8, bounds.height + 8};
    DrawRectangleRoundedLinesEx(halo, 0.045f, 8, 4.0f, outerColor);
    DrawRectangleRounded(bounds, 0.045f, 8, Cfg::PANEL);
    DrawRectangleRoundedLinesEx(bounds, 0.045f, 8, 1.5f, Alpha(outline, 180));

    // Buoc 3: vien trong va thanh trang tri ngan o hai goc.
    Rectangle inner = {bounds.x + 7, bounds.y + 7, bounds.width - 14, bounds.height - 14};
    DrawRectangleRoundedLinesEx(inner, 0.035f, 8, 1.0f, {65, 94, 129, 75});
    Vector2 topStart = {bounds.x + 16, bounds.y + 1};
    Vector2 topEnd = {bounds.x + 115, bounds.y + 1};
    DrawLineEx(topStart, topEnd, 3.0f, outline);
    float bottom = bounds.y + bounds.height - 1;
    float right = bounds.x + bounds.width;
    Vector2 bottomStart = {right - 86, bottom};
    Vector2 bottomEnd = {right - 18, bottom};
    DrawLineEx(bottomStart, bottomEnd, 3.0f, outline);
}

// Ve bong chu lech vai pixel truoc, roi ve chu that.
void Text(const char* text, int x, int y, int size, Color color) {
    Font font = SelectFont(size);
    Vector2 textPosition = {static_cast<float>(x), static_cast<float>(y)};
    DrawTextEx(font, text, textPosition, size, 1.0f, color);
}

// Do chieu rong chu va tinh lai vi tri X de can giua.
void CenterText(const char* text, int centerX, int y, int size, Color color) {
    float textWidth = TextWidth(text, size);
    int left = centerX - static_cast<int>(textWidth / 2);
    Text(text, left, y, size, color);
}
// Ve dong da gom du va chuyen xuong dong ke tiep.
// Ve dong da gom tu, tang Y va xoa noi dung tam.
void DrawWrappedLine(std::string& line, int x, int& y, int size, Color color, int gap) {
    if (!line.empty()) {
        Text(line.c_str(), x, y, size, color);
        y = y + size + gap;
        line.clear();
    }
}

// Tach tu, do chieu rong, tu xuong dong neu vuot gioi han.
void WrapText(const std::string& text, int x, int y, int size, int maxWidth, Color color, int lineGap) {
    std::string line;
    std::string word;
    for (size_t i = 0; i <= text.size(); i++) {
        char character = ' ';
        if (i < text.size()) {
            character = text[i];
        }
        if (character == ' ' || character == '\n' || i == text.size()) {
            if (!word.empty()) {
                // Thu noi tu moi vao dong hien tai de do do dai.
                std::string candidate = word;
                if (!line.empty()) {
                    candidate = line + " " + word;
                }
                if (!line.empty() && TextWidth(candidate.c_str(), size) > maxWidth) {
                    DrawWrappedLine(line, x, y, size, color, lineGap);
                }
                // De tu soan co the co cong thuc dai khong chua dau cach.
                while (TextWidth(word.c_str(), size) > maxWidth && word.size() > 1) {
                    size_t cut=word.size()-1;
                    while (cut>1 && TextWidth(word.substr(0,cut).c_str(),size)>maxWidth) --cut;
                    line=word.substr(0,cut);
                    DrawWrappedLine(line,x,y,size,color,lineGap);
                    word.erase(0,cut);
                }
                if (!line.empty()) line += ' ';
                line = line + word;
                word.clear();
            }
            if (character == '\n') {
                DrawWrappedLine(line, x, y, size, color, lineGap);
            }
        }
        else {
            word = word + character;
        }
    }
    DrawWrappedLine(line, x, y, size, color, lineGap);
}

// Ve nut theo trang thai, tu giam co chu va tra true neu click hop le.
bool Button(Rectangle bounds, const char* label, Color accent, bool enabled, int fontSize) {
    bool hover = false;
    if (enabled) {
        Vector2 mouse = MousePosition();
        hover = CheckCollisionPointRec(mouse, bounds);
    }
    Color fill = {19, 33, 54, 255};
    Color textColor = Cfg::MUTED_TEXT;
    Color border = Alpha(accent, 75);
    if (enabled) {
        fill = {19, 43, 70, 255};
        textColor = Cfg::WHITE_TEXT;
        border = Alpha(accent, 210);
    }
    if (hover) {
        fill = {34, 65, 94, 255};
        border = accent;
        Rectangle glow = {bounds.x - 4, bounds.y - 4, bounds.width + 8, bounds.height + 8};
        DrawRectangleRounded(glow, 0.16f, 12, Alpha(accent, 44));
    }
    Rectangle shadow = {bounds.x, bounds.y + 4, bounds.width, bounds.height};
    DrawRectangleRounded(shadow, 0.16f, 12, {0, 0, 0, 105});
    DrawRectangleRounded(bounds, 0.16f, 12, fill);
    Rectangle inset = {bounds.x + 4, bounds.y + 4, bounds.width - 8, bounds.height - 8};
    DrawRectangleRoundedLinesEx(inset, 0.14f, 8, 1.0f, Alpha(accent, 65));
    DrawRectangleRoundedLinesEx(bounds, 0.16f, 12, 1.6f, border);
    DrawRectangleRounded({bounds.x + 9, bounds.y + 9, 3, bounds.height - 18}, 0.6f, 6, border);
    // Tu giam co chu neu dap an dai, tranh tran ra ngoai nut.
    // Giam co chu tung buoc, dung khi vua nut hoac dat gioi han.
    float availableWidth = bounds.width - 32;
    while (fontSize > 12) {
        float labelWidth = TextWidth(label, fontSize);
        if (labelWidth <= availableWidth) {
            break;
        }
        fontSize = fontSize - 1;
    }
    int centerX = static_cast<int>(bounds.x + bounds.width / 2);
    int textY = static_cast<int>(bounds.y + (bounds.height - fontSize) / 2);
    CenterText(label, centerX, textY, fontSize, textColor);
    // Chi tra true khi nut duoc bat, chuot nam trong nut va vua nhan trai.
    if (!enabled || !hover) {
        return false;
    }
    bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    return clicked;
}

// Gioi han ty le 0..1 va ve thanh gia tri tuong ung.
void StatusBar(Rectangle bounds, float ratio, Color color) {
    if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    // Ve nen thanh trang thai; phan mau ben tren co do dai theo ratio.
    DrawRectangleRounded(bounds, .5f, 8, {29, 47, 72, 255});
    if (ratio > 0.002f) {
        DrawRectangleRounded({bounds.x, bounds.y, bounds.width * ratio, bounds.height}, .5f, 8, color);
    }
    DrawRectangleRoundedLinesEx(bounds, .5f, 8, 1.2f, Alpha(color, 180));
}

// Ve robot bang cac hinh 2D theo kich thuoc va thoi gian.
void TinyRobot(int x, int y, int size, Color accent, float time, bool enemy) {
    // Tat ca toa do do hoa deu tinh tu tam, khong thay doi hang/cot cua Player.
    float robotSize = static_cast<float>(size);
    float wave = std::sin(time * 4.0f);
    float verticalOffset = wave * robotSize * 0.022f;
    float centerX = static_cast<float>(x);
    float centerY = y + verticalOffset;
    Vector2 center = {centerX, centerY};
    Color antennaColor = Cfg::GOLD_NEON;
    if (enemy) {
        antennaColor = Cfg::RED_NEON;
    }
    Color glow = Alpha(accent, 95);
    Color transparent = Alpha(accent, 0);
    UI::Glow(center, robotSize * 0.72f, glow, transparent);
    DrawEllipse(x, y + size / 2, robotSize * 0.41f, robotSize * 0.08f, {0, 0, 0, 150});

    // Buoc 1: than may, chan va giap hai ben. Kich thuoc theo ti le cua size.
    Rectangle body = {centerX - robotSize * 0.28f, centerY + robotSize * 0.04f,
                      robotSize * 0.56f, robotSize * 0.39f};
    DrawRectangleRounded(body, 0.24f, 8, {31, 54, 80, 255});
    DrawRectangleRoundedLinesEx(body, 0.24f, 8, 1.3f, accent);
    Vector2 core = {centerX, centerY + robotSize * 0.29f};
    UI::Glow(core, robotSize * 0.15f, Alpha(accent, 100), transparent);
    DrawCircle(static_cast<int>(core.x), static_cast<int>(core.y), robotSize * 0.055f, accent);
    for (int i = 0; i < 2; i++) {
        float footX = centerX - robotSize * 0.25f + i * robotSize * 0.30f;
        Rectangle foot = {footX, centerY + robotSize * 0.43f,
                          robotSize * 0.20f, robotSize * 0.10f};
        DrawRectangleRounded(foot, 0.3f, 6, {75, 105, 133, 255});
        DrawRectangleRoundedLinesEx(foot, 0.3f, 6, 1.0f, accent);
    }

    // Buoc 2: dau robot, khung kim loai va kinh mat toi.
    Rectangle head = {centerX - robotSize * 0.46f, centerY - robotSize * 0.42f,
                      robotSize * 0.92f, robotSize * 0.65f};
    Rectangle headShadow = {head.x + 2, head.y + 3, head.width, head.height};
    DrawRectangleRounded(headShadow, 0.24f, 10, {0, 0, 0, 160});
    DrawRectangleRounded(head, 0.24f, 10, {203, 223, 235, 255});
    DrawRectangleRoundedLinesEx(head, 0.24f, 10, 1.6f, accent);
    // Ve hai tam giap mau ho phach o hai ben than robot.
    for (int side : {-1, 1}) {
        Rectangle ear = {centerX + side * robotSize * .48f - robotSize * .06f,
                         centerY - robotSize * .20f, robotSize * .12f, robotSize * .29f};
        DrawRectangleRounded(ear, .5f, 8, antennaColor);
    }
    Rectangle visor = {centerX - robotSize * 0.36f, centerY - robotSize * 0.30f,
                       robotSize * 0.72f, robotSize * 0.38f};
    DrawRectangleRounded(visor, 0.25f, 10, {4, 15, 32, 255});
    DrawRectangleRoundedLinesEx(visor, 0.25f, 10, 1.0f, {133, 171, 190, 160});

    // Buoc 3: hai mat LED. Chop mat moi 4 giay bang cach giam chieu cao.
    float eyeHeight = robotSize * 0.14f;
    float blinkTime = std::fmod(time, 4.0f);
    if (blinkTime > 3.86f) {
        eyeHeight = robotSize * 0.035f;
    }
    for (int i = 0; i < 2; i++) {
        float eyeX = centerX - robotSize * 0.23f + i * robotSize * 0.29f;
        Rectangle eye = {eyeX, centerY - robotSize * 0.12f - eyeHeight / 2,
                         robotSize * 0.17f, eyeHeight};
        DrawRectangleRounded(eye, 0.35f, 8, accent);
        if (size >= 80) {
            Rectangle reflection = {eye.x + 3, eye.y + 2, eye.width - 6, 3};
            DrawRectangleRec(reflection, Cfg::WHITE_TEXT);
        }
    }
    // Buoc 4: anten va tin hieu trang thai tren dinh dau.
    Vector2 antennaStart = {centerX, centerY - robotSize * 0.42f};
    Vector2 antennaEnd = {centerX + robotSize * 0.08f, centerY - robotSize * 0.62f};
    DrawLineEx(antennaStart, antennaEnd, 2.0f, accent);
    float antennaRadius = robotSize * 0.13f;
    UI::Glow(antennaEnd, antennaRadius, Alpha(antennaColor, 100), transparent);
    DrawCircle(static_cast<int>(antennaEnd.x), static_cast<int>(antennaEnd.y), robotSize * 0.045f, antennaColor);
}

// Bieu tuong su kien co kich thuoc theo o, khong che tuong o level 12x12.
void Badge(int x, int y, const char* symbol, Color color, int cellSize) {
    float radius = cellSize * 0.25f;
    Vector2 center = {static_cast<float>(x), static_cast<float>(y)};
    UI::Glow(center, cellSize * 0.42f, Alpha(color, 88), Alpha(color, 0));
    DrawCircle(x, y, radius, {8, 20, 38, 255});
    DrawCircleLines(x, y, radius, color);
    int textSize = cellSize / 3;
    if (textSize > 21) {
        textSize = 21;
    }
    CenterText(symbol, x, y - textSize / 2, textSize, color);
}
} // namespace UI
