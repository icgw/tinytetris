#pragma once

#include "shape_table.h"
#include "piece.h"

// ========== Board：棋盘与规则 ==========

class Board {
public:
    static constexpr int ROWS = 20;
    static constexpr int COLS = 10;

    Board() { reset(); }
    void reset();

    int at(int row, int col) const { return grid_[row][col]; }
    bool isEmpty(int row, int col) const { return grid_[row][col] == 0; }
    bool isTopOut(const Piece& piece) const { return !canPlace(piece.type(), piece.x(), piece.y(), piece.rot()); }

    // 单个模板入口，同时支持 (Piece) 和 (type, x, y, rot)
    template <typename... Args>
    bool canPlace(Args... args) const;
    void setPiece(const Piece& piece);

    int clearLines();

private:
    int grid_[ROWS][COLS];
};

extern template bool Board::canPlace(Piece&&) const;

extern template bool Board::canPlace(int&&, int&&, int&&, int&&) const;