# Physics Labyrinth · Escape Protocol
**Nhóm 8 | Đồ án Lập trình hướng đối tượng bằng C++**

Điều khiển robot đi từ ô S tới ô E qua bốn mê cung. Tại ô E, nhấn D hoặc mũi tên phải và giải câu hỏi cuối để phá tường thoát ra ngoài.

## Chạy trên Windows x64

Giải nén toàn bộ gói vào thư mục mới trước khi mở game. Giữ nguyên vị trí của các tệp trong thư mục.

- **Chạy ngay** bằng cách mở `Game/PhysicsLabyrinth.exe`. Giữ `raylib.dll` cạnh tệp EXE.
- **Chạy qua Godot 4** bằng cách chọn Import, mở `project.godot`, đợi Godot nhập tài nguyên rồi nhấn F5. Chọn **Enter the labyrinth** để mở game C++ trong cửa sổ riêng. Chọn **Physics practice** để luyện 65 câu ngay trong Godot.

## Điều khiển

| Phím | Tác dụng |
|---|---|
| Enter | Bắt đầu hoặc tiếp tục sau khi xem đáp án |
| WASD hoặc phím mũi tên | Đi sang ô liền kề. Có thể nhấp chuột vào ô thông đường. |
| 1–4 | Chọn đáp án. Trong Physics practice, Enter hoặc Space chuyển câu và Esc về menu. |
| F, B, X, V | Lần lượt dùng 50:50, khiên, bỏ qua và Radar. Radar mở từ màn 2. |
| L, N | Mở thí nghiệm của màn hoặc sổ tay câu hỏi |
| E tại ô sao đỏ | Thử thách Boss ở màn 4. Nhấn Esc hoặc Leave Boss để rút lui. |
| Esc trong mê cung | Tạm dừng. Nhấp Resume, Main Menu hoặc Watch This Run. |
| R khi đang chơi | Tạo lại bản đồ ở chiến dịch. Khi chơi thử hoặc đua Ghost, chơi lại cùng bản đồ. |
| F11 hoặc Alt + Enter | Chuyển giữa chế độ cửa sổ và toàn màn hình |

Trong cùng một màn, ô đã đi qua hoặc đã chọn đáp án đúng hay sai sẽ không hỏi lại. Hết giờ khi chưa chọn đáp án và chưa vào ô thì lần sau vẫn có thể gặp câu hỏi.

## Thử nhanh các chức năng

1. Từ menu C++, nhấn **T** rồi **D** để thử cổng dịch chuyển A và B ở màn 3. Nhấn **L**, đặt cuộn A là South và cuộn B là North, chạy thử để mở toàn bản đồ.
2. Nhấn **C** ở menu để tạo màn. Chọn kích thước, chỉnh tường và các ô rồi chọn **Playtest**. Bộ câu hỏi có sẵn được lọc theo màn và trộn thứ tự. Nguồn My Questions giữ thứ tự tự soạn.
3. Nhấn **P** để xem bản ghi. Từ màn Sector Cleared, nhấn Esc rồi Enter để sang màn kế tiếp. Muốn đua Ghost, về menu chính, nhấn P và chọn Race Ghost. Khi đua, thoát sớm, thua, hòa hoặc về chậm hơn đều giữ lại bản ghi đã hoàn thành. Ngoài chế độ đua, game lưu lại màn gần nhất.

## Biên dịch lại bằng VS Code

Mã C++17 nằm trong `Game/include` và `Game/src`. Mở thư mục `Game` trong VS Code. Trong terminal **MSYS2 UCRT64**, kiểm tra có `CMakeLists.txt` ở thư mục hiện tại. Khi đã cài g++, CMake, Ninja và Raylib của UCRT64, chạy từng dòng sau.

```bash
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=/ucrt64
cmake --build build
./build/PhysicsLabyrinth.exe
```

Godot ưu tiên EXE trong `Game/build` nếu có. Bản nộp có sẵn EXE ở `Game` nên không cần biên dịch để chơi.

## Chạy các bài kiểm thử

Mở terminal **MSYS2 UCRT64 trong VS Code** tại thư mục `Game`. Dòng đầu cần hiện `CMakeLists.txt` và thư mục `tests`. Nếu đã tạo `build` bằng trình biên dịch khác, hãy chọn tên mới cho thư mục build ở cả ba lệnh CMake và CTest.

```bash
ls CMakeLists.txt tests
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=/ucrt64 -DBUILD_LOGIC_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

| Bộ kiểm thử | Nội dung |
|---|---|
| LabyrinthTests | Sinh 1.000 mê cung, kiểm tra tường, đường đi, ngân hàng câu hỏi và trợ giúp |
| ProtocolTests | Đi lại ô cũ sau câu đúng hoặc sai, dịch chuyển, cứu hộ, bẫy, sổ tay và điểm |
| WorkshopTests | Creator, Physics Lab, Boss, Replay cũ, đua Ghost, đọc tệp lỗi và lưu kết quả khi đóng cửa sổ ngay sau lúc phá cửa E |
| DisplayTests | Tính tỉ lệ ở 8 kích thước màn hình và kiểm tra 32 vị trí nhấp tại ô E, 128 lượt bấm chữ GO và mũi tên, kèm các điểm ngoài vùng bấm |

Để kiểm tra phần luyện tập Godot, mở terminal tại thư mục có `project.godot`. Nếu lệnh `godot` chưa có trong PATH, thay bằng đường dẫn đầy đủ đến tệp chạy Godot 4 trong dấu nháy kép. Đợi bước nhập tài nguyên kết thúc rồi chạy lệnh thứ hai.

```bash
godot --headless --import
godot --headless --script res://Game/tests/test_practice.gd
```

Kết quả mong đợi là `Godot Practice: 65 questions, 0 errors`. Khi sửa ngân hàng câu hỏi C++, hãy biên dịch lại rồi chạy `./build/PhysicsLabyrinth.exe --export-questions > ../questions.txt` từ thư mục `Game` trong terminal MSYS2 UCRT64 để cập nhật phần luyện tập.

## Kiểm tra trước khi trình bày

- Mở màn 3 (The Portal Maze) hoặc màn 4. Đi qua lại một hành lang ít nhất 10 bước. Tường giữ nguyên, kể cả sau khi qua cổng A/B. Radar chỉ mở rộng tầm nhìn. Bạn vẫn có thể chỉnh tường trong Creator trước khi chơi thử.
- Nếu đã cài bản cũ, hãy giải nén vào thư mục mới để Godot tránh mở nhầm bản trong Game/build. Để đua Ghost trên bản đồ cố định, hãy hoàn thành và lưu một lượt mới. Nếu vị trí tường từng thay đổi, bạn vẫn có thể xem lại lượt cũ. Game sẽ hiện “Moving walls / replay only” và tắt nút đua cho bản ghi đó. Phá cửa E khi về đích vẫn cho phép đua bình thường.

- Ở màn 1, thử chọn sai, nhấn tiếp tục rồi bước lại vào đúng ô vừa hỏi. Game trừ HP theo luật nhưng không hỏi lại ô đó. Dùng Esc để kiểm tra ba nút tạm dừng bằng chuột.
- Từ Creator, thử bản đồ 12 × 12 và tìm ô sao Boss. Trả lời đúng hai câu rồi dùng Skip. Vòng thứ ba vẫn cần một đáp án đúng. Có thể rút lui bằng **Esc** hoặc **Leave Boss**.
- Từ menu C++, mở Replay bằng **P**. Khi đang đua Ghost, thoát về menu sớm rồi mở lại Replay để kiểm tra bản ghi cũ.
- Bật **F11** trên màn hình dùng để thuyết trình và thử nhấp các nút. Nếu Godot dùng nhầm bản vừa build thiếu thư viện, hãy chạy EXE có sẵn trong `Game` hoặc đổi tên thư mục `Game/build` rồi mở lại Godot.

## Dữ liệu cá nhân

Bản phát hành dùng thư mục `Game` để lưu `physics_labyrinth_save.txt`, `physics_notebook.tsv`, `last_run.plr` và `challenge_1.plm` đến `challenge_3.plm`. Sao lưu dữ liệu trước khi chuyển từ bản cũ. Kiểm tra cả thư mục có `project.godot` và `Game/build` vì vị trí cũ phụ thuộc nơi khởi chạy. Chỉ chép bộ dữ liệu muốn giữ vào `Game` khi đã đóng game. Nếu muốn đưa một màn tự tạo lên GitHub, hãy sao chép riêng tệp đó sang thư mục ví dụ với tên khác mẫu `challenge_*.plm`.

## Kiểm tra lại 12 ca trong Phụ lục D

Xem [kết quả, cách chạy và các tọa độ bấm GO trước và sau khi sửa](Game/tests/kiem_tra_12/KET_QUA.md).
