#ifndef GAMETEXT_H
#define GAMETEXT_H
#include "raylib.h"

// Thong tin hien thi chung giua Game.cpp va GameScreens.cpp.
namespace GameText {
// Ten 4 level theo thu tu tu 1 den 4.
const char* const LEVEL_NAMES[4] = {"THE LOST STUDENT", "THE HIDDEN LAB",
                                               "THE PORTAL MAZE", "ESCAPE PROTOCOL"};
const char* const LEVEL_TAGS[4] = {"LEARN THE RULES", "FOG OF WAR", "LINKED PORTALS",
                                              "AI SECURITY HUNTER"};
// Vi tri 0..3 tuong ung Fifty, Shield, Skip, Radar.
const char* const HELP_KEYS[4] = {"F", "B", "X", "V"};
const Color HELP_COLORS[4] = {
    {255, 197, 75, 255}, {55, 222, 252, 255}, {255, 141, 97, 255}, {66, 232, 166, 255}};
// Moi Rectangle gom x, y, width, height trong khung ao.
// 0 = Start, 1 = Level Select, 2 = How To, 3 = Notebook; ca ve va click dung cung toa do.
const Rectangle MENU_BUTTONS[4] = {
    {100, 395, 490, 66}, {100, 478, 490, 66}, {100, 561, 490, 66}, {100, 644, 490, 66}};
} // namespace GameText

#endif // GAMETEXT_H
