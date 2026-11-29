#include <stdio.h>

#include "./tetris_frontend.h"

int main() {
  s21::Snake_model snake_model;
  s21::Snake_controller snake_controller(&snake_model);
  s21::GameType_t game_type;

  setlocale(LC_ALL, "");

  char menu_item = '\0';
  while (menu_item != '0') {
    WIN_INIT(100);
    clear();
    mvprintw(0, 0, "Press:\n0: Quit\n1: Snake\n2: Tetris\n");

    while (((menu_item = getch()) != '0') && (menu_item != '1') &&
           (menu_item != '2')) {
    }
    clear();

    switch (menu_item) {
      case '1':
        WIN_INIT(INIT_TIMEOUT_FRONT_SNAKE);
        game_type = s21::Snake;
        game_loop(&snake_controller, game_type);
        break;
      case '2':
        WIN_INIT(INIT_TIMEOUT_FRONT_TETRIS);
        game_type = s21::Tetris;
        game_loop(&snake_controller, game_type);
        break;
      default:
        break;
    }
    endwin();
  }

  return 0;
}
