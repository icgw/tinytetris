#include "board.h"

void Board::reset() {
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            grid_[i][j] = 0;
}

bool Board::canPlace(const Piece& piece, int x, int y, int rot) const {
    int w = ShapeTable::width(piece.type(), rot);
    int h = ShapeTable::height(piece.type(), rot);
    if (x < 0 || x + w > COLS || y + h > ROWS) return false;
    const Cell* cs = ShapeTable::cells(piece.type(), rot);
    for (int i = 0; i < 4; i++) {
        int rr = y + cs[i].y;
        int cc = x + cs[i].x;
        if (rr < 0 || rr >= ROWS || cc < 0 || cc >= COLS) return false;
        if (grid_[rr][cc] != 0) return false;
    }
    return true;
}

void Board::setPiece(const Piece& piece, int x, int y, int rot, int v) {
    const Cell* cs = ShapeTable::cells(piece.type(), rot);
    for (int i = 0; i < 4; i++) {
        int rr = y + cs[i].y;
        int cc = x + cs[i].x;
        if (rr >= 0 && rr < ROWS && cc >= 0 && cc < COLS)
            grid_[rr][cc] = v;
    }
}

int Board::clearLines() {
    int cleared = 0;
    for (int row = ROWS - 1; row >= 0; ) {
        bool full = true;
        for (int j = 0; j < COLS; j++)
            if (grid_[row][j] == 0) { full = false; break; }
        if (full) {
            for (int i = row; i > 0; i--)
                for (int j = 0; j < COLS; j++)
                    grid_[i][j] = grid_[i - 1][j];
            for (int j = 0; j < COLS; j++) grid_[0][j] = 0;
            cleared++;
            // 不递增 row，继续检查新移下来的这一行
        } else {
            row--;
        }
    }
    return cleared;
}