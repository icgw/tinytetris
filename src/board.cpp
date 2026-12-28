#include <tuple>

#include "board.h"

// 单个模板入口，同时支持 (Piece) 和 (type, x, y, rot)
template <typename... Args>
bool Board::canPlace(Args... args) const {
    static_assert(sizeof...(Args) == 1 || sizeof...(Args) == 4,
                    "canPlace 的传参数类型为 (const Piece&) 或 (int, int, int, int)");

    if constexpr (sizeof...(Args) == 1) {
        static_assert(std::is_same_v<std::decay_t<Args>..., Piece>,
                        "单个参数的 canPlace 方法要求类型为 Piece");
        const Piece& piece = std::get<0>(std::forward_as_tuple(args...));
        return canPlace(piece.type(), piece.x(), piece.y(), piece.rot());
    } else {
        static_assert((std::is_same_v<std::decay_t<Args>, int> && ...),
                        "4个参数的 canPlace 方法要求类型为 (int, int, int, int)");
        auto&& [type, x, y, rot] = std::forward_as_tuple(args...);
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
}

template bool Board::canPlace(Piece) const;

template bool Board::canPlace(int, int, int, int) const;

void Board::reset() {
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            grid_[i][j] = 0;
}

void Board::setPiece(const Piece& piece) {
    if (!canPlace(piece)) return;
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