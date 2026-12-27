#pragma once

#include <atomic>
#include <random>

#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/color.hpp>

#include "board.h"
#include "piece.h"

// ========== Renderer：渲染 ==========

class Renderer {
public:
    // 使用棋盘、当前方块和分数等状态来渲染游戏界面，返回FTXUI元素
    ftxui::Element render(const Board& board, const Piece& piece, int score) const;

private:
    static bool isCurrent(const Piece& piece, int row, int col); // 判断指定坐标是否属于当前方块
    static const ftxui::Color pieceColor(int val);               // 根据方块类型返回对应的FTXUI颜色
};

// ========== Game：主控与状态机 ==========

class Game {
public:
    Game();
    void run();        // 运行游戏主循环

    void onLeft();     // 如果可以，就让当前方块向左移动一格
    void onRight();    // 如果可以，就让当前方块向右移动一格
    void onRotate();   // 如果可以，就让当前方块旋转
    void onHardDrop(); // 如果可以，就让当前方块直接落到底部；固定方块位置后，清理满列的行并积分

private:
    Board board_;
    Piece current_;
    Renderer renderer_;
    int score_;
    std::atomic<bool> running_;
    std::mt19937 gen_; // 梅森旋转生成器

    void spawnPiece();
    void stepDown();
    void lockPiece();
};