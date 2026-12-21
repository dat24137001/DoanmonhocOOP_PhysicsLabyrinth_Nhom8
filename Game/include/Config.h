// Config.h - Tap trung hang so kich thuoc, FPS, mau RGBA va bo cuc giao dien.
#ifndef CONFIG_H
#define CONFIG_H
#include "raylib.h"

namespace Cfg {
const int WINDOW_W = 1440; // chieu rong khung hinh ao
const int WINDOW_H = 860; // chieu cao khung hinh ao
// WINDOW_W/H la kich thuoc toa do ao, khong phai do phan giai monitor.
const int START_WINDOW_W = 1152; // chieu rong cua so luc mo
const int START_WINDOW_H = 688; // chieu cao cua so luc mo
const int FPS = 60; // so frame muc tieu moi giay
const int MAX_CELL = 88; // kich thuoc o toi da tinh bang pixel ao
const int GRID_LIMIT = 528; // gioi han chieu dai ban do
// Mau RGBA: R,G,B la ba kenh mau; A la do duc (0 trong suot, 255 duc).
const Color BG{11, 24, 32, 255};
const Color PANEL{18, 31, 51, 255};
const Color PANEL_HI{22, 43, 76, 255};
const Color CYAN_NEON{99, 232, 222, 255};
const Color PURPLE_NEON{197, 154, 255, 255};
const Color GOLD_NEON{255, 190, 103, 255};
const Color GREEN_NEON{66, 232, 166, 255};
// Duong da di co mau xanh bac ha, canh gan nhat co loi trang sang.
const Color TRAIL_NEON{83, 255, 204, 255};
const Color TRAIL_LATEST{219, 255, 244, 255};
const Color RED_NEON{255, 87, 112, 255};
const Color WHITE_TEXT{241, 239, 220, 255};
const Color MUTED_TEXT{198, 213, 229, 255};
const int BOARD_X = 62; // toa do X vung me cung
const int BOARD_Y = 188; // toa do Y vung me cung
const int BOARD_W = 805; // chieu rong vung me cung
const int BOARD_H = 532; // chieu cao vung me cung
const int SIDE_X = 916; // toa do X bang thong tin ben phai
const int SIDE_W = 472; // chieu rong bang thong tin
} // namespace Cfg

#endif // CONFIG_H
