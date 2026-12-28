#pragma once

#include "shape_table.h"

// ========== Piece：当前下落方块 ==========

class Piece {
public:
    Piece(int type, int rot, int x, int y)
        : type_(type), rot_(rot), x_(x), y_(y) {}
    Piece() : Piece(0, 0, 0, 0) {}

    int type() const { return type_; }
    int rot() const { return rot_; }
    int x() const { return x_; }
    int y() const { return y_; }

    void setPosition(int x, int y) { x_ = x; y_ = y; }        // 设置方块位置
    void setRotation(int rot) { rot_ = rot; }                 // 设置方块旋转状态
    void move(int dx, int dy) { x_ += dx; y_ += dy; }         // 移动方块位置
    void rotate() { rot_ = (rot_ + 1) % ShapeTable::ROTS; }   // 旋转方块

    int width() const { return ShapeTable::width(type_, rot_); }         // 获取方块宽度
    int height() const { return ShapeTable::height(type_, rot_); }       // 获取方块高度
    const std::array<Cell, 4> cells() const { return ShapeTable::cells(type_, rot_); } // 获取方块单元格数组

private:
    int type_, rot_, x_, y_;
};