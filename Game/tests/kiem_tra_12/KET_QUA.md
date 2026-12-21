# Kết quả chạy lại 12 ca trong Phụ lục D

Mười một tình huống dùng mã C++ của game với sự kiện phím và chuột mô phỏng trên Linux. TC-PR-06 chạy bằng Godot 4.8 ở chế độ headless. Các bài thử đặt sẵn trạng thái cần kiểm tra, chẳng hạn vị trí ở cửa E hoặc thời gian đua. Các số đo thời gian đua bên dưới là dữ liệu đầu vào. Tệp chạy Windows x64 đã được biên dịch lại và đối chiếu các hàm cần dùng với raylib.dll. Chưa chạy trực tiếp EXE trên Windows.

## Cách chạy từ thư mục chứa project.godot

- Xem HUONG_DAN.md để chạy 4 bộ CTest và test_practice.gd. Bài kiểm tra Godot chấm 65 câu, mở lượt mới, nhập hai đáp án liên tiếp, chuyển câu bằng Enter và Space rồi thoát bằng Esc.
- Trên Linux, chạy `bash Game/tests/kiem_tra_12/run_linux.sh`. Cần Bash, g++ hỗ trợ C++17, raylib dạng thư viện dùng chung có LoadFontDefault và UnloadFontDefault, EGL/OpenGL hỗ trợ surfaceless và pkg-config. Nếu dùng đường dẫn riêng, đặt RAYLIB_CFLAGS và RAYLIB_LIBS cho cả raylib lẫn EGL. Chương trình chạy trong thư mục tạm, tự xóa khi kết thúc.
- Bài kiểm tra bổ sung này chạy riêng, ngoài 4 bộ CTest. Khi một điều kiện sai, chương trình ngừng và trả về mã lỗi. Dòng PASS chỉ xuất hiện sau khi các điều kiện của ca đó đều thỏa.

## Kết quả sau khi sửa

```text
TC-PR-06 Godot Practice: 65 questions, 0 errors
TC-MZ-06 PASS timeout: answered=0; L1 repeat, L2 repeat + direct move
TC-MZ-09 PASS 24 answers via D, Right, GO; wrong: E, 4HP; right: exit +120 before sector bonus
TC-IT-05 PASS Skip: normal +1 step, Boss changed question and kept round; both -1 Skip, streak=0
TC-L4-08 PASS round 1 correct, skip, wrong, Esc; 4 HP or shield consumed with 5 HP; back in maze
TC-PT-06 PASS step 5 A->B, +1 step, both portals and all walls fixed
TC-L4-01 PASS 25 moves each L3+L4; 10 checkpoints with route to E, walls unchanged
TC-L4-02 PASS corridor bidirectional incl steps 4-6 with both trail flags
TC-L4-03 PASS 3 steps, failed next quiz, Hunter stayed in place
TC-CR-06 PASS 54 +/- clicks clamped to 10..90; ALL on 4 levels x 5 retries, portal 24s
TC-CR-11 PASS Watch This Run and P: ghost inactive, score + inventory preserved, L2 opened
TC-CR-13 PASS saved 38s, quit/45/38 unchanged, 30 replaces, 34 unchanged. Re-read last_run.plr each time
100% tests passed, 0 tests failed out of 4
100 campaigns, 400 sectors, 8897 moves, 3436 quizzes, 134 portal transitions, 15236 replay snapshots PASS
```

## TC-MZ-09

Trước khi sửa, 6 trong 16 tọa độ thử trên màn 2–4 không mở câu hỏi. Phần hiển thị chữ GO và vùng nhận chuột nay dùng chung khung chữ. Khi thử lại với cùng tọa độ, cả 16 lần đều mở câu hỏi. DisplayTests kiểm tra thêm 128 lượt bấm GO và mũi tên ở tám kích thước cửa sổ. Dưới đây là kết quả tại tọa độ trong khung vẽ. Giá trị opensExit=1 nghĩa là đã mở câu hỏi cửa E.

### Trước khi sửa

```text
TC-MZ-09 L1 mouse(x,y)=750,674 offset=0 opensExit=1
TC-MZ-09 L1 mouse(x,y)=750,647 offset=-27 opensExit=1
TC-MZ-09 L1 mouse(x,y)=750,642 offset=-32 opensExit=1
TC-MZ-09 L1 mouse(x,y)=750,652 offset=-22 opensExit=1
TC-MZ-09 L2 mouse(x,y)=750,685 offset=0 opensExit=1
TC-MZ-09 L2 mouse(x,y)=750,658 offset=-27 opensExit=1
TC-MZ-09 L2 mouse(x,y)=750,653 offset=-32 opensExit=0
TC-MZ-09 L2 mouse(x,y)=750,663 offset=-22 opensExit=1
TC-MZ-09 L3 mouse(x,y)=746,688 offset=0 opensExit=1
TC-MZ-09 L3 mouse(x,y)=746,661 offset=-27 opensExit=0
TC-MZ-09 L3 mouse(x,y)=746,656 offset=-32 opensExit=0
TC-MZ-09 L3 mouse(x,y)=746,666 offset=-22 opensExit=1
TC-MZ-09 L4 mouse(x,y)=750,696 offset=0 opensExit=1
TC-MZ-09 L4 mouse(x,y)=750,669 offset=-27 opensExit=0
TC-MZ-09 L4 mouse(x,y)=750,664 offset=-32 opensExit=0
TC-MZ-09 L4 mouse(x,y)=750,674 offset=-22 opensExit=0
```

### Sau khi sửa

```text
TC-MZ-09 L1 mouse(x,y)=750,674 offset=0 opensExit=1
TC-MZ-09 L1 mouse(x,y)=750,647 offset=-27 opensExit=1
TC-MZ-09 L1 mouse(x,y)=750,642 offset=-32 opensExit=1
TC-MZ-09 L1 mouse(x,y)=750,652 offset=-22 opensExit=1
TC-MZ-09 L2 mouse(x,y)=750,685 offset=0 opensExit=1
TC-MZ-09 L2 mouse(x,y)=750,658 offset=-27 opensExit=1
TC-MZ-09 L2 mouse(x,y)=750,653 offset=-32 opensExit=1
TC-MZ-09 L2 mouse(x,y)=750,663 offset=-22 opensExit=1
TC-MZ-09 L3 mouse(x,y)=746,688 offset=0 opensExit=1
TC-MZ-09 L3 mouse(x,y)=746,661 offset=-27 opensExit=1
TC-MZ-09 L3 mouse(x,y)=746,656 offset=-32 opensExit=1
TC-MZ-09 L3 mouse(x,y)=746,666 offset=-22 opensExit=1
TC-MZ-09 L4 mouse(x,y)=750,696 offset=0 opensExit=1
TC-MZ-09 L4 mouse(x,y)=750,669 offset=-27 opensExit=1
TC-MZ-09 L4 mouse(x,y)=750,664 offset=-32 opensExit=1
TC-MZ-09 L4 mouse(x,y)=750,674 offset=-22 opensExit=1
```
