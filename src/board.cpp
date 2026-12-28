#include "board.h"


bool Board::canPlace(int type, int rot, int x, int y) const {
    int w = ShapeTable::width(type, rot);
    int h = ShapeTable::height(type, rot);
    if (x < 0 || x + w > COLS || y + h > ROWS) return false;
    for (const auto [xx, yy] : ShapeTable::cells(type, rot)) {
        int rr = y + yy;
        int cc = x + xx;
        if (rr < 0 || rr >= ROWS || cc < 0 || cc >= COLS) return false;
        if (!isEmpty(rr, cc)) return false;
    }
    return true;
}

void Board::reset() {
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            grid_[i][j] = 0;
}

void Board::setPiece(const Piece& piece) {
    if (!canPlace(piece.type(), piece.rot(), piece.x(), piece.y())) return;
    for (const auto [xx, yy] : ShapeTable::cells(piece.type(), piece.rot())) {
        grid_[piece.y() + yy][piece.x() + xx] = piece.type() + 1;
    }
}

int Board::clearLines() {
    int cleared = 0;
    for (int row = ROWS - 1; row >= 0; ) {
        bool full = true;
        for (int j = 0; j < COLS; j++)
            if (isEmpty(row, j)) { full = false; break; }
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