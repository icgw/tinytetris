# 俄罗斯方块游戏（命令行终端版）
本项目来自 [taylorconor/tinytetris](https://github.com/taylorconor/tinytetris)，主要在其既定框架上将 curses 替换成了 FTXUI。

## 操作说明
你可以通过按键`a`（向左），`d`（向右），`w`（旋转），`s`（下落）和`q`（退出）来控制方块。这个项目依赖于 `FTXUI`（所以你在编译该项目时，它会从 GitHub 下载第三方库 FTXUI），同时编译器需要 C++17 以上的支持。

## 使用CMake编译并运行
本仓库通过两种方式实现了命令行终端中的俄罗斯方块游戏。其一（tiny版本）采用“最小位打包”的方式定义方块状态，参考了 tinytetris 的代码（该版本主打轻量化，但可读性较差），并将 curses 替换为 FTXUI 进行实现；其二（oop版）采用面向对象的方式定义方块状态，该版本更易读，代码结构也更加清晰。

### 编译单个文件 tinytertris-commented.cpp（tiny版本）
```bash
# 指定编译 tiny 版
cmake -S . -B build -DVARIANT=tiny && cmake --build build
./build/tinytetris_tiny
```

### 编译 `src/` 目录下的代码（oop版本）
```bash
# 指定编译 oop 版
cmake -S . -B build -DVARIANT=oop && cmake --build build
./build/tinytetris_oop
```