cmake_minimum_required(VERSION 3.20)
project(PhysicsLabyrinth LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Tim Raylib da cai trong UCRT64; neu thieu thi CMake dung va bao loi.
find_package(raylib CONFIG REQUIRED)

# Danh sach file .cpp cua game, khi them class moi thi them o day.
set(CORE_SOURCES
    src/Maze.cpp
    src/MazeWorkshop.cpp
    src/TileEvent.cpp
    src/Player.cpp
    src/EnemyRobot.cpp
    src/QuestionBank.cpp
    src/Quiz.cpp
    src/HelpItem.cpp
    src/EncounterManager.cpp
)

set(GAME_SOURCES
    ${CORE_SOURCES}
    src/Workshop.cpp
    src/WorkshopScreens.cpp
    src/PhysicsChallenge.cpp
    src/PlaySession.cpp
    src/Game.cpp
    src/GameScreens.cpp
    src/ProtocolScreens.cpp
    src/PhysicsNotebook.cpp
    src/Renderer.cpp
    src/MazeRenderer.cpp
)

# Tao file thuc thi tu toan bo file .cpp.
add_executable(PhysicsLabyrinth src/main.cpp ${GAME_SOURCES})
# Cho compiler tim header trong include va src.
target_include_directories(PhysicsLabyrinth PRIVATE include src)
# Lien ket cac ham ve/do hoa do Raylib cung cap.
target_link_libraries(PhysicsLabyrinth PRIVATE raylib)

if(WIN32)
    target_link_libraries(PhysicsLabyrinth PRIVATE winmm)
    if(MINGW)
        target_link_options(PhysicsLabyrinth PRIVATE -mconsole)
    endif()
endif()

# Bat test neu muon kiem tra logic ma khong can mo cua so game.
option(BUILD_LOGIC_TESTS "Build logic tests" OFF)
if(BUILD_LOGIC_TESTS)
    enable_testing()
    add_executable(LabyrinthTests tests/test_logic.cpp ${CORE_SOURCES})
    target_include_directories(LabyrinthTests PRIVATE include src)
    target_link_libraries(LabyrinthTests PRIVATE raylib)
    add_test(NAME LabyrinthTests COMMAND LabyrinthTests)

    add_executable(ProtocolTests tests/test_protocol.cpp ${GAME_SOURCES})
    target_include_directories(ProtocolTests PRIVATE include src)
    target_link_libraries(ProtocolTests PRIVATE raylib)
    add_test(NAME ProtocolTests COMMAND ProtocolTests)
    add_test(NAME WorkshopTests COMMAND ProtocolTests workshop)

    add_executable(DisplayTests tests/test_display.cpp src/Renderer.cpp)
    target_include_directories(DisplayTests PRIVATE include src)
    target_link_libraries(DisplayTests PRIVATE raylib)
    add_test(NAME DisplayTests COMMAND DisplayTests)
endif()
