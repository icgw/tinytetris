#include "tetris_game.h"

#include <ftxui/component/component.hpp>
#include <ftxui/component/loop.hpp>
#include <ftxui/component/screen_interactive.hpp>

#include <chrono>
#include <thread>

ftxui::Element Renderer::render(const Board& board, const Piece& piece, int score) const {
    static std::array<std::array<ftxui::Element, Board::COLS>, Board::ROWS> cells;
    static ftxui::Elements row_elems(Board::ROWS);
    bool isTopOut = board.isTopOut(piece);
    for (int i = 0; i < Board::ROWS; i++) {
        for (int j = 0; j < Board::COLS; j++) {
            int val = 0;
            if (!board.isEmpty(i, j)) {
                val = board[i][j];
            }
            if (!isTopOut && isCurrent(piece, i, j)) {
                val = piece.type() + 1;
            }
            cells[i][j] = ftxui::text("  ");
            if (val) cells[i][j] |= ftxui::inverted | ftxui::color(pieceColor(val));
        }
        row_elems[i] = ftxui::hbox(cells[i]);
    }
    return ftxui::vbox({
        ftxui::text("俄罗斯方块（FTXUI版）") | ftxui::bold | ftxui::center,
        ftxui::vbox(row_elems) | ftxui::border,
        ftxui::text("得分：" + std::to_string(score)),
        });
}

bool Renderer::isCurrent(const Piece& piece, int row, int col) {
    for (auto const [x, y] : piece.cells()) {
        if (piece.y() + y == row && piece.x() + x == col)
            return true;
    }
    return false;
}

const ftxui::Color Renderer::pieceColor(int val) {
    static const ftxui::Color table[8] = {
        ftxui::Color::GrayDark,
        ftxui::Color::Cyan,
        ftxui::Color::Yellow,
        ftxui::Color::Magenta,
        ftxui::Color::Green,
        ftxui::Color::Red,
        ftxui::Color::Blue,
        ftxui::Color::Orange1,
    };
    if (val < 0 || val > 7) return ftxui::Color::GrayDark;
    return table[val];
}

Game::Game() : score_(0), running_(true), gen_(std::random_device{}()) { spawnPiece(); }

void Game::run() {
    auto screen = ftxui::ScreenInteractive::FitComponent();

    // 强制 FTXUI 不再接管 Ctrl+C 的默认处理，把 Ctrl+C 作为一个普通键盘事件（Event::CtrlC）交给 CatchEvent 去处理
    screen.ForceHandleCtrlC(false); 

    auto component = ftxui::Renderer([&] {
        return renderer_.render(board_, current_, score_);
    });

    std::atomic<bool> screen_exit{false};
    component |= ftxui::CatchEvent([&](ftxui::Event e) -> bool {
        if (e == ftxui::Event::Character('q') || e == ftxui::Event::CtrlC) {
            running_ = false;
            screen_exit = true;
            screen.Exit();
            return true;
        }
        if (e == ftxui::Event::Character('a')) { onLeft(); return true;  }
        if (e == ftxui::Event::Character('d')) { onRight(); return true; }
        if (e == ftxui::Event::Character('w')) { onRotate(); return true; }
        if (e == ftxui::Event::Character('s')) { onHardDrop(); return true; }
        if (e == ftxui::Event::Custom) { stepDown(); return true; }
        return false;
    });

    std::thread ticker([&] {
        while (running_) {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            if (running_) screen.PostEvent(ftxui::Event::Custom);
        }
        // 循环结束后，如果 screen 没有退出，从 ticker 线程通知其退出
        if (!screen_exit) { screen_exit = true ; screen.Exit(); }
    });

    screen.Loop(component);
    running_ = false;
    ticker.join();
}

void Game::onLeft() {
    if (board_.canPlace(current_.type(), current_.rot(), current_.x() - 1, current_.y()))
        current_.move(-1, 0);
}

void Game::onRight() {
    if (board_.canPlace(current_.type(), current_.rot(), current_.x() + 1, current_.y()))
        current_.move(1, 0);
}

void Game::onRotate() {
    int newRot = (current_.rot() + 1) % ShapeTable::ROTS;
    int i = std::min(0, Board::COLS - current_.x() - ShapeTable::width(current_.type(), newRot));
    if (board_.canPlace(current_.type(), newRot, current_.x() + i, current_.y())) {
        current_.move(i, 0);
        current_.rotate();
    }
}

void Game::onHardDrop() {
    while (board_.canPlace(current_.type(), current_.rot(), current_.x(), current_.y() + 1))
        current_.move(0, 1);
    lockPiece();
}

void Game::spawnPiece() {
    std::uniform_int_distribution<int> typeDist(0, ShapeTable::TYPES - 1);
    int type = typeDist(gen_);
    std::uniform_int_distribution<int> rotDist(0, ShapeTable::ROTS - 1);
    int rot = rotDist(gen_);
    std::uniform_int_distribution<int> xDist(0, Board::COLS - ShapeTable::width(type, rot) - 1);
    int x = xDist(gen_);
    current_ = Piece(type, rot, x, 0);
    if (board_.isTopOut(current_)) {
        running_ = false;
    }
}

void Game::stepDown() {
    if (board_.canPlace(current_.type(), current_.rot(), current_.x(), current_.y() + 1))
        current_.move(0, 1);
    else
        lockPiece();
}

void Game::lockPiece() {
    board_.setPiece(current_);
    int cleared = board_.clearLines();
    score_ += cleared;
    spawnPiece();
}