// main.cpp - Khoi tao cua so, chay vong lap game va giai phong tai nguyen Raylib.
// Ve truc tiep len cua so, giu ti le ban do bang Camera2D.
#include "Config.h"
#include "Game.h"
#include "Renderer.h"
#include "raylib.h"
#include <string_view>
#include <filesystem>
#include <cmath>
#include <algorithm>

#include "QuestionBank.h"
#include <iostream>

// Xuat moi cau hoi thanh mot dong; Godot tach cac truong bang dau tab.
static int ExportQuestions() {
    QuestionBank bank;
    for (const Question& question : bank.All()) {
        std::cout << question.topic << '\t' << question.prompt;
        for (const auto& option : question.options)
            std::cout << '\t' << option;
        std::cout << '\t' << question.correctIndex << '\t' << question.formula
                  << '\t' << question.explanation << '\n';
    }
    return std::cout ? 0 : 1;
}

// Anh nen nam canh project.godot. Thu ca vi tri EXE co san va ban tu build.
static Texture2D LoadCover() {
    for (const char* path : {"../portal.png", "../../portal.png", "portal.png"}) {
        std::string file = std::string(GetApplicationDirectory()) + path;
        if (!FileExists(file.c_str())) continue;
        Texture2D art = LoadTexture(file.c_str());
        if (!art.id) continue;
        SetTextureFilter(art, TEXTURE_FILTER_BILINEAR);
        return art;
    }
    return {};
}

// Dung thoi gian thuc de zoom nhe va ve tia sang bay ra khoi cong.
static void DrawStartup(float seconds, const Texture2D& art) {
    using namespace Cfg;
    float p = std::min(1.f, seconds / 3.f);
    if (art.id) {
        float scale = std::max(float(WINDOW_W)/art.width, float(WINDOW_H)/art.height);
        scale *= 1 + .055f * (1-p)*(1-p);
        DrawTextureEx(art, {(WINDOW_W-art.width*scale)*.5f, (WINDOW_H-art.height*scale)*.5f},
                      0, scale, WHITE);
    } else {
        UI::Background(seconds,true);
        UI::TinyRobot(1030,400,200,CYAN_NEON,seconds);
    }
    DrawRectangleGradientH(0,0,730,860,{3,11,26,202},{3,11,26,0});
    for (int i=0; i<80; ++i) {
        float a = i*2.4f + seconds*.095f;
        float f = fmodf(seconds*(.45f+.09f*(i%5))+i*.618f,1);
        float r = 244 + 360*f*f;
        Vector2 d{cosf(a), sinf(a)};
        Vector2 pos{1040+r*d.x, 377+r*d.y};
        Color tint = i%4 ? TRAIL_NEON : GOLD_NEON;
        DrawLineEx(pos,{pos.x-d.x*34*f,pos.y-d.y*34*f},2,Fade(tint,sinf(PI*f)));
    }
    int x = 84 - int(40*(1-p)*(1-p)*(1-p));
    UI::Text("E S C A P E    P R O T O C O L",x,202,23,TRAIL_NEON);
    UI::Text("Physics",x-4,250,94,WHITE);
    UI::Text("Labyrinth",x-4,342,94,TRAIL_NEON);
    UI::StatusBar({84,569,452,6},p,TRAIL_NEON);
    UI::Glow({84+452*p,572},21,Fade(TRAIL_NEON,.82f),Fade(TRAIL_NEON,0));
    DrawCircleV({84+452*p,572},5,WHITE);
    UI::Text(p<.36f ? "Scanning the maze" : p<.75f ? "Linking portals" : "Portal ready",84,597,21,WHITE);
    UI::Text(TextFormat("%3d%%",int(100*p)),476,597,21,TRAIL_NEON);
    UI::Text("SPACE   /   Skip intro",84,765,18,MUTED_TEXT);
    DrawRectangle(0,0,WINDOW_W,WINDOW_H,Fade(BLACK, std::max(0.f,1-5*seconds)));
}

// Ham main: khoi tao, cap nhat, ve khung hinh va dong cua so.
int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--export-questions") return ExportQuestions();
    // Bat che do thay doi kich thuoc cua so va khu rang cua.
    SetConfigFlags(FLAG_WINDOW_HIGHDPI | FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(Cfg::START_WINDOW_W, Cfg::START_WINDOW_H, "Physics Labyrinth - Escape Protocol");
    SetWindowMinSize(720, 430);
    bool launchedByGodot = false;
    bool fullscreen = false;
    for (int i = 1; i < argc; ++i) {
        if (std::string_view(argv[i]) == "--from-godot") launchedByGodot = true;
        if (std::string_view(argv[i]) == "--fullscreen") fullscreen = true;
    }
    if (fullscreen) {
        ToggleBorderlessWindowed();
    }
    SetTargetFPS(Cfg::FPS);
    // ESC danh cho menu Pause, F11 danh cho toan man hinh.
    SetExitKey(KEY_NULL);

    // Chay tu Godot, VS Code hay nhap dup EXE deu dung chung thu muc Game.
    // Neu tu bien dich trong Game/build, lui mot cap de khong mat save khi xoa build.
    namespace fs = std::filesystem;
    std::error_code pathError;
    fs::path folder = fs::u8path(GetApplicationDirectory()).lexically_normal();
    if (folder.filename().empty()) folder = folder.parent_path();
    if (folder.filename() == "build") folder = folder.parent_path();
    if (fs::is_regular_file(folder / "CMakeLists.txt", pathError) &&
        fs::is_directory(folder / "src", pathError)) {
        fs::current_path(folder, pathError);
    }
    UI::LoadFonts();

    // Tao doi tuong Game; constructor se tao cac doi tuong thanh phan.
    Game game;
    // Godot da hien hieu ung truoc nut Enter the labyrinth, khong doi lan hai.
    Texture2D art = launchedByGodot ? Texture2D{} : LoadCover();
    double start = GetTime();
    bool intro = !launchedByGodot;
    // Vong lap game: moi lan lap la mot frame, dung khi cua so dong hoac Game yeu cau thoat.
    while (game.Running()) {
        if (WindowShouldClose()) {
            break;
        }
        const bool altEnter =
            (IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT)) && IsKeyPressed(KEY_ENTER);
        if (IsKeyPressed(KEY_F11) || altEnter) {
            // Toan man hinh khong vien, khong doi do phan giai monitor.
            ToggleBorderlessWindowed();
        }

        // Lay kich thuoc that moi frame vi nguoi choi co the vua resize.
        int screenWidth = GetScreenWidth();
        int screenHeight = GetScreenHeight();
        Rectangle screenArea = UI::FitCanvas(screenWidth, screenHeight);
        // Quy doi chuot ve khung ao truoc khi xu ly nut va ve.
        UI::UpdateMouse(screenArea);
        float seconds = float(GetTime() - start);
        if (intro) {
            if (seconds >= 3.2f || IsKeyPressed(KEY_SPACE)) {
                intro = false;
                if (art.id) UnloadTexture(art);
                art = {};
            }
        } else if (!altEnter)
            game.Update();

        BeginDrawing();
        ClearBackground(Cfg::BG);
        if (screenArea.width > 0 && screenArea.height > 0) {
            UI::BeginCanvas(screenArea);
            if (intro)
                DrawStartup(seconds, art);
            else
                game.Draw();
            UI::EndCanvas();
            // Phu mau nen len phan nam ngoai khung choi de can deu hai vien.
            DrawRectangle(0, 0, screenWidth, (int)screenArea.y, Cfg::BG);
            DrawRectangle(0, (int)(screenArea.y + screenArea.height), screenWidth, screenHeight,
                          Cfg::BG);
            DrawRectangle(0, 0, (int)screenArea.x, screenHeight, Cfg::BG);
            DrawRectangle((int)(screenArea.x + screenArea.width), 0, screenWidth, screenHeight,
                          Cfg::BG);
        }
        EndDrawing();
    }

    // Giai phong tai nguyen GPU truoc khi CloseWindow.
    if (art.id) UnloadTexture(art);
    game.SaveOnClose();
    UI::UnloadFonts();
    CloseWindow();
    return 0;
}
