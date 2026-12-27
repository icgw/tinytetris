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
    bool isTopOut(const Piece& piece) const { return !canPlace(piece, piece.x(), piece.y(), piece.rot()); }

    bool canPlace(const Piece& piece, int x, int y, int rot) const;
    void setPiece(const Piece& piece, int x, int y, int rot, int v);
    int clearLines();

private:
    int grid_[ROWS][COLS];
};