# 命令行终端的俄罗斯方块游戏
本项目来自 [taylorconor/tinytetris](https://github.com/taylorconor/tinytetris)，主要在其既定框架上将 curses 替换成了 FTXUI。

## 使用说明
你可以通过按键`a`（向左），`d`（向右），`w`（翻转），`s`（下落）和`q`（退出）来控制方块。这个项目依赖于 `FTXUI`（所以你在编译该项目时，它会从 GitHub 下载第三方库 FTXUI），同时编译器需要 C++11 以上的支持。

## 使用CMake编译并运行
```bash
cmake -S . -B build
cmake --build build
./build/tinytetris
```