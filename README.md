# Physics Labyrinth · Escape Protocol

**Nhóm 8 · Đồ án Lập trình hướng đối tượng bằng C++**

Đưa robot từ ô **S** đến ô **E** qua bốn mê cung. Khi đã đứng ở E, nhấn **D** hoặc **→** để thử phá bức tường bên phải. Trả lời đúng câu cuối để thoát.

![Robot qua cổng dịch chuyển trong mê cung](maze.png)

## Chạy thử trên Windows x64

1. Giải nén toàn bộ dự án vào một thư mục có quyền ghi.
2. Mở [Game/PhysicsLabyrinth.exe](Game/PhysicsLabyrinth.exe) và giữ `raylib.dll` cùng thư mục. Nhấn **Space** để bỏ qua đoạn mở đầu, **Enter** để chơi.
3. Nếu dùng Godot 4, nhập [project.godot](project.godot), nhấn **F5** và chọn **Enter the labyrinth**. Godot mở trò chơi C++ trong cửa sổ riêng. Chọn **Physics practice** để luyện 65 câu ngay trong Godot.

Xem [hướng dẫn điều khiển, biên dịch và kiểm thử](HUONG_DAN.md).

## Thử các tính năng chính

**Tường cố định trong từng ván ở cả bốn màn.** Bạn có thể quay lại theo đường cũ. Chỉ bức tường ngoài tại E mở khi bạn vượt qua câu hỏi cuối. Khi bắt đầu ván mới, game vẫn có thể tạo mê cung khác.

- **Di chuyển** bằng WASD, các phím mũi tên hoặc nhấp ô liền kề. Khi đã chọn đáp án cho một ô, quay lại ô đó sẽ không phải trả lời lại, kể cả lần đầu chọn sai.
- **Thí nghiệm** mở bằng phím **L**. Chỉnh thông số, chạy thử và xem phần thưởng. Phím **N** mở sổ tay các câu đã trả lời trong chiến dịch.
- **Cổng dịch chuyển** có thể thử từ menu C++ bằng cách nhấn **T** rồi **D**. Robot đi vào A và xuất hiện tại B. Bước ra rồi vào lại B để đi theo chiều ngược lại.
- **Tạo màn và xem lại** bằng phím **C** và **P** ở menu C++. Khi xem lại sau khi thắng một màn, nhấn **Esc** rồi **Enter** để tiếp tục chiến dịch.

| Màn | Kích thước | Physics Lab | Thưởng khi giải đúng |
|---|---|---|---|
| 1 | 6 × 6 | Newton's Cargo | Bật khiên và thêm 1 Skip |
| 2 | 8 × 8 | Prism Relay | Thêm 1 Radar và 1 lượt 50:50 |
| 3 | 10 × 10 | Magnetic Locks | Mở toàn bộ bản đồ, bẫy vẫn hoạt động |
| 4 | 12 × 12 | Reactor Restart | Tắt robot truy đuổi, thêm 1 khiên và 1 lượt 50:50 |

## Đọc mã nguồn

| Thành phần | Tệp bắt đầu |
|---|---|
| Vòng lặp và chuyển màn | [main.cpp](Game/src/main.cpp), [Game.h](Game/include/Game.h), [Game.cpp](Game/src/Game.cpp) |
| Mê cung và sự kiện trên ô | [Maze.cpp](Game/src/Maze.cpp), [TileEvent.h](Game/include/TileEvent.h), [MazeWorkshop.cpp](Game/src/MazeWorkshop.cpp) |
| Câu hỏi và vật phẩm | [QuestionBank.cpp](Game/src/QuestionBank.cpp), [Quiz.cpp](Game/src/Quiz.cpp), [HelpItem.h](Game/include/HelpItem.h) |
| Thí nghiệm, phần thưởng và Replay | [PhysicsChallenge.cpp](Game/src/PhysicsChallenge.cpp), [PlaySession.cpp](Game/src/PlaySession.cpp), [Workshop.cpp](Game/src/Workshop.cpp) |
| Menu và luyện tập Godot | [Lab.tscn](Lab.tscn), [Lab.gd](Lab.gd), [questions.txt](questions.txt) |
| Kiểm thử | [Game/tests](Game/tests), [CMakeLists.txt](Game/CMakeLists.txt) |

## Sơ đồ UML

- [Bản PDF 21 trang](docs/UML/UML_PhysicsLabyrinth_Nhom8.pdf) có mục lục và liên kết giữa các hình. Chọn tên lớp ở trang 1 để xem chi tiết. Nhấn **Physics Labyrinth** ở góc trên bên trái để quay lại.
- [Bản Draw.io có thể chỉnh sửa](docs/UML/UML_PhysicsLabyrinth_Nhom8.drawio) mở bằng diagrams.net. Di chuột vào thuộc tính hoặc phương thức C++ để xem vị trí khai báo trong mã nguồn.
- [Sơ đồ lớp C++ khổ A0](docs/UML/UML_TongHop_Nhom8.png) gồm 26 lớp, 9 struct và 6 enum class của trò chơi. Cấu trúc kiểm thử ProtocolTest nằm ở hình 15.

| Hình | Nội dung |
|---|---|
| 1–2 | Sơ đồ tổng hợp và các đối tượng do Game quản lý |
| 3–5 | Kế thừa và đa hình qua TileEvent, HelpItem và PhysicsChallenge |
| 6–10 | Kho vật phẩm, mê cung, robot, câu hỏi, sổ tay, Creator và Replay |
| 11–12 | Toàn bộ thành viên của Game, chia theo chức năng |
| 13–15 | Raylib, menu Godot và các bộ kiểm thử |
| 16–18 | DFS và BFS, phần thưởng Physics Lab và điều kiện đua Ghost |
| 19–20 | Sơ đồ tuần tự khi đi qua Portal và đóng cửa sổ ngay khi phá cửa E |
| 21 | Sơ đồ chi tiết toàn bộ kiểu dữ liệu C++ của trò chơi trên một trang A0 |

Mã nguồn sử dụng C++17 và raylib. Các thông báo bản quyền đi kèm bản Windows nằm trong [Game/docs/licenses](Game/docs/licenses).
