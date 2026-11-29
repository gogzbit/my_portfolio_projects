#include "./tetris_frontend.h"

void game_loop(s21::Snake_controller* snake_controller,
               s21::GameType_t game_type) {
  GameInfo_t game_info;
  UserAction_t action;
  bool hold = false;
  int ch_hold_prev = '\0';
  int ch_hold_cur = '\0';

  bool break_flag = true;
  while (break_flag) {
    input_handler(snake_controller, game_type, &action, &hold, &ch_hold_prev,
                  &ch_hold_cur);
    if (action == Terminate) {
      break_flag = false;
    }
    game_info = snake_controller->controller_output_gamefield(game_type);

    bool print_next_brick_flag = false;
    if (game_type == s21::Snake) {
      print_next_brick_flag = false;
      timeout(INIT_TIMEOUT_FRONT_SNAKE - game_info.speed * SNAKE_SPEED_FACTOR);
    } else if (game_type == s21::Tetris) {
      print_next_brick_flag = true;
      timeout(INIT_TIMEOUT_FRONT_TETRIS -
              game_info.speed * TETRIS_SPEED_FACTOR);
    }

    print_overlay(&game_info, print_next_brick_flag);
    print_gamefield(&game_info);
  }

  return;
}

void input_handler(s21::Snake_controller* snake_controller,
                   s21::GameType_t game_type, UserAction_t* action, bool* hold,
                   int* ch_hold_prev, int* ch_hold_cur) {
  *hold = false;
  *ch_hold_cur = getch();
  input_handler_keyhold(ch_hold_prev, ch_hold_cur, hold);

  switch (*ch_hold_cur) {
    case 's':
      *action = Start;
      snake_controller->controller_input_action(game_type, *action, hold);
      break;
    case 'p':
      *action = Pause;
      snake_controller->controller_input_action(game_type, *action, hold);
      break;
    case 't':
      *action = Terminate;
      snake_controller->controller_input_action(game_type, *action, hold);
      break;
    case KEY_LEFT:
      *action = Left;
      snake_controller->controller_input_action(game_type, *action, hold);
      break;
    case KEY_RIGHT:
      *action = Right;
      snake_controller->controller_input_action(game_type, *action, hold);
      break;
    case KEY_UP:
      *action = Up;
      snake_controller->controller_input_action(game_type, *action, hold);
      break;
    case KEY_DOWN:
      *action = Down;
      snake_controller->controller_input_action(game_type, *action, hold);
      break;
    case 'a':
      *action = Action;
      snake_controller->controller_input_action(game_type, *action, hold);
      break;
    default:
      break;
  }

  return;
}

void input_handler_keyhold(int* ch_hold_prev, int* const ch_hold_cur,
                           bool* hold) {
  if (*ch_hold_cur == *ch_hold_prev) {
    *hold = true;
  } else {
    *hold = false;
  }
  *ch_hold_prev = *ch_hold_cur;

  return;
}

void print_overlay(GameInfo_t* game_info, bool print_next_brick_flag) {
  print_overlay_rectangle(2 + PRINT_Y_RATIO * FIELD_ROWS_FRONT,
                          2 + PRINT_X_RATIO * FIELD_COLS_FRONT);
  print_overlay_guidance();
  print_overlay_statistics(game_info);
  print_overlay_next_brick(game_info, print_next_brick_flag);

  return;
}

void print_overlay_rectangle(int y_size, int x_size) {
  mvaddch(0, 0, ACS_ULCORNER);
  mvaddch(0, x_size - 1, ACS_URCORNER);
  mvaddch(y_size - 1, 0, ACS_LLCORNER);
  mvaddch(y_size - 1, x_size - 1, ACS_LRCORNER);

  for (int i = 1; i < x_size - 1; ++i) {
    mvaddch(0, i, ACS_HLINE);
    mvaddch(y_size - 1, i, ACS_HLINE);
    mvprintw(y_size, i, "%d", i);
  }

  for (int i = 1; i < y_size - 1; ++i) {
    mvaddch(i, 0, ACS_VLINE);
    mvaddch(i, x_size - 1, ACS_VLINE);
    mvprintw(i, x_size, "%d", i);
  }

  return;
}

void print_overlay_guidance() {
  mvprintw(1, 50, "%s", G_GUID);

  mvprintw(3, 50, "%s", G_START);
  mvprintw(4, 50, "%s", G_PAUSE);
  mvprintw(5, 50, "%s", G_TERMINATE);
  mvprintw(6, 50, "%s", G_LEFT);
  mvprintw(7, 50, "%s", G_RIGHT);
  mvprintw(8, 50, "%s", G_UP);
  mvprintw(9, 50, "%s", G_DOWN);
  mvprintw(10, 50, "%s", G_ACTION);

  return;
}

void print_overlay_statistics(GameInfo_t* game_info) {
  mvprintw(13, 50, "%s", S_STATS);

  mvprintw(15, 50, "%s %d", S_SCORE, game_info->score);
  mvprintw(16, 50, "%s %d", S_HIGHSCORE, game_info->high_score);
  mvprintw(17, 50, "%s %d", S_LEVEL, game_info->level);
  mvprintw(18, 50, "%s %d", S_SPEED, game_info->speed);
  mvprintw(19, 50, "%s %d", S_PAUSE, game_info->pause);

  return;
}

void print_overlay_next_brick(GameInfo_t* game_info,
                              bool print_next_brick_flag) {
  if (print_next_brick_flag == true) {
    mvprintw(21, 50, "%s", NEXTBRICK);
  }

  if (print_next_brick_flag == true && game_info->next != NULL) {
    for (int i = 0; i < 8; ++i) {
      for (int j = 0; j < 16; ++j) {
        mvaddch(22 + i, 50 + j, BRICK_CHAR_0);
      }
    }

    for (int i = 0; i < FIELD_BRICK_SIZE; ++i) {
      for (int j = 0; j < FIELD_BRICK_SIZE; ++j) {
        if (game_info->next[i][j] != 0) {
          mvaddch(23 + PRINT_Y_RATIO * i, 50 + PRINT_X_RATIO * j, BRICK_CHAR_1);
          mvaddch(23 + PRINT_Y_RATIO * i, 50 + PRINT_X_RATIO * j + 1,
                  BRICK_CHAR_1);
          mvaddch(23 + PRINT_Y_RATIO * i, 50 + PRINT_X_RATIO * j + 2,
                  BRICK_CHAR_1);
          mvaddch(23 + PRINT_Y_RATIO * i, 50 + PRINT_X_RATIO * j + 3,
                  BRICK_CHAR_1);
          mvaddch(23 + PRINT_Y_RATIO * i + 1, 50 + PRINT_X_RATIO * j,
                  BRICK_CHAR_1);
          mvaddch(23 + PRINT_Y_RATIO * i + 1, 50 + PRINT_X_RATIO * j + 1,
                  BRICK_CHAR_1);
          mvaddch(23 + PRINT_Y_RATIO * i + 1, 50 + PRINT_X_RATIO * j + 2,
                  BRICK_CHAR_1);
          mvaddch(23 + PRINT_Y_RATIO * i + 1, 50 + PRINT_X_RATIO * j + 3,
                  BRICK_CHAR_1);
        }
      }
    }
  }

  return;
}

void print_gamefield(GameInfo_t* game_info) {
  for (int i = 0; i < FIELD_ROWS_FRONT; ++i) {
    for (int j = 0; j < FIELD_COLS_FRONT; ++j) {
      print_gamefield_pixel(game_info, i, j);
    }
  }
  return;
}

void print_gamefield_pixel(GameInfo_t* game_info, int row, int col) {
  if (game_info->field != NULL) {
    for (int x_ratio = 0; x_ratio < PRINT_X_RATIO; ++x_ratio) {
      for (int y_ratio = 0; y_ratio < PRINT_Y_RATIO; ++y_ratio) {
        if (game_info->field[row][col] != 0) {
          mvaddch(1 + row * PRINT_Y_RATIO + y_ratio,
                  1 + col * PRINT_X_RATIO + x_ratio, BRICK_CHAR_1);
        } else {
          mvaddch(1 + row * PRINT_Y_RATIO + y_ratio,
                  1 + col * PRINT_X_RATIO + x_ratio, BRICK_CHAR_0);
        }
      }
    }
  }

  return;
}
