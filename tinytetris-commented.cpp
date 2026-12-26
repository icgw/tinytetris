#include <ctime>
#include <ftxui/ftxui.hpp>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

using namespace ftxui;

// block layout is: {w-1,h-1}{x0,y0}{x1,y1}{x2,y2}{x3,y3} (two bits each)
int x = 431424, y = 598356, r = 427089, px = 247872, py = 799248, pr,
    c = 348480, p = 615696, tick, board[20][10],
    block[7][4] = {{x, y, x, y},
                   {r, p, r, p},
                   {c, c, c, c},
                   {599636, 431376, 598336, 432192},
                   {411985, 610832, 415808, 595540},
                   {px, py, px, py},
                   {614928, 399424, 615744, 428369}},
    score = 0;

// extract a 2-bit number from a block entry
int NUM(int x, int y) { return 3 & block[p][x] >> y; }

// create a new piece, don't remove old one (it has landed and should stick)
void new_piece() {
  y = py = 0;
  p = rand() % 7;
  r = pr = rand() % 4;
  x = px = rand() % (10 - NUM(r, 16));
}

// draw the board and score
Element frame() {
    static Color piece_colors[8] = {
        Color::GrayDark, Color::Cyan, Color::Yellow, Color::Magenta,
        Color::Green, Color::Red, Color::Blue, Color::Orange1
    };
    static Element row_elems[20], cells[10];
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 10; j++) {
            int val = board[i][j];
            cells[j] = text("  ");
            if (val) cells[j] |= inverted | color(piece_colors[val]);
        }
        row_elems[i] = hbox({
            cells[0], cells[1], cells[2], cells[3], cells[4],
            cells[5], cells[6], cells[7], cells[8], cells[9],
        });
    }

    return vbox(vbox({
                   row_elems[0], row_elems[1], row_elems[2], row_elems[3],
                   row_elems[4], row_elems[5], row_elems[6], row_elems[7],
                   row_elems[8], row_elems[9], row_elems[10], row_elems[11],
                   row_elems[12], row_elems[13], row_elems[14], row_elems[15],
                   row_elems[16], row_elems[17], row_elems[18], row_elems[19],
               }) | border,
               text("Score: " + std::to_string(score))
            );
}

// set the value fo the board for a particular (x,y,r) piece
void set_piece(int x, int y, int r, int v) {
  for (int i = 0; i < 8; i += 2) {
    board[NUM(r, i * 2) + y][NUM(r, (i * 2) + 2) + x] = v;
  }
}

// move a piece from old (p*) coords to new
void update_piece() {
  set_piece(px, py, pr, 0);
  set_piece(px = x, py = y, pr = r, p + 1);
}

// remove line(s) from the board if they're full
void remove_line() {
  for (int row = y; row <= y + NUM(r, 18); row++) {
    c = 1;
    for (int i = 0; i < 10; i++) {
      c *= board[row][i];
    }
    if (!c) {
      continue;
    }
    for (int i = row - 1; i > 0; i--) {
      memcpy(&board[i + 1][0], &board[i][0], 40);
    }
    memset(&board[0][0], 0, 10);
    score++;
  }
}

// check if placing p at (x,y,r) will be a collision
int check_hit(int x, int y, int r) {
  if (y + NUM(r, 18) > 19) {
    return 1;
  }
  set_piece(px, py, pr, 0);
  c = 0;
  for (int i = 0; i < 8; i += 2) {
    board[y + NUM(r, i * 2)][x + NUM(r, (i * 2) + 2)] && c++;
  }
  set_piece(px, py, pr, p + 1);
  return c;
}

// slowly tick the piece y position down so the piece falls
int do_tick() {
  if (++tick > 30) {
    tick = 0;
    if (check_hit(x, y + 1, r)) {
      if (!y) {
        return 0;
      }
      remove_line();
      new_piece();
    } else {
      y++;
      update_piece();
    }
  }
  return 1;
}

void rotate_piece() {
      ++r %= 4;
      while (x + NUM(r, 16) > 9) {
        x--;
      }
      if (check_hit(x, y, r)) {
        x = px;
        r = pr;
      }
}

void hard_drop() {
    while (!check_hit(x, y + 1, r)) {
        y++;
        update_piece();
    }
    remove_line();
    new_piece();
}

// main game loop with wasd input checking
void runloop() {
    auto screen = ScreenInteractive::FitComponent();
    auto component = Renderer([&] { return frame(); });

    component |= CatchEvent([&](Event e) -> bool {
        bool handled = false;
        if (e == Event::Character('q')) { screen.Exit(); handled = true; }
        if (e == Event::Character('a')) { if (x > 0 && !check_hit(x - 1, y, r)) x--; handled = true; }
        if (e == Event::Character('d')) { if (x + NUM(r, 16) < 9 && !check_hit(x + 1, y, r)) x++; handled = true; }
        if (e == Event::Character('w')) { rotate_piece(); handled = true; }
        if (e == Event::Character('s')) { hard_drop(); handled = true; }
        if (handled) {
            update_piece();
            screen.RequestAnimationFrame();
        }
        return handled;
    });

    Loop loop(&screen, component);

    while (!loop.HasQuitted()) {
        screen.RequestAnimationFrame();
        loop.RunOnce();
        if (!do_tick()) {
            screen.Exit();
            break;
        }
        usleep(10000);
    }
}

// init curses and start runloop
int main() {
  srand(time(0));
  new_piece();
  runloop();
  return 0;
}
