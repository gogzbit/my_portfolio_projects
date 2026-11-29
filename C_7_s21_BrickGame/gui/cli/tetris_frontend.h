#ifndef TETRIS_FRONTEND_H_
#define TETRIS_FRONTEND_H_

#include <locale.h>
#include <ncurses.h>
#include <stdbool.h>
#include <stdio.h>

#include "./../../brick_game/tetris/tetris_backend.h"

#define WIN_INIT(time)    \
  {                       \
    initscr();            \
    noecho();             \
    curs_set(0);          \
    keypad(stdscr, TRUE); \
    timeout(time);        \
  }
#define INIT_TIMEOUT_FRONT 170

#define FIELD_COLS_FRONT 10
#define FIELD_ROWS_FRONT 20

#define G_GUID "GUIDANCE:"
#define G_START "Start - press 's'"
#define G_PAUSE "Pause - press 'p'"
#define G_TERMINATE "Terminate - press 't'"
#define G_LEFT "Left - press 'left arrow'"
#define G_RIGHT "Right - press 'right arrow'"
#define G_UP "Up - press 'up arrow'"
#define G_DOWN "Down - press 'down arrow'"
#define G_ACTION "Action - press 'a'"

#define S_STATS "STATISTICS:"
#define S_SCORE "Score:"
#define S_HIGHSCORE "High score:"
#define S_LEVEL "Level:"
#define S_SPEED "Speed:"
#define S_PAUSE "Pause:"

#define NEXTBRICK "NEXT BRICK:"
#define BRICK_CHAR_1 '1'  // ACS_CKBOARD
#define BRICK_CHAR_0 ' '

void game_loop();

void input_handler(UserAction_t* action, bool* hold, int* ch_hold_prev,
                   int* ch_hold_cur);
void input_handler_keyhold(int* ch_hold_prev, int* const ch_hold_cur,
                           bool* hold);

void print_overlay(GameInfo_t* game_info);
void print_overlay_rectangle(int y_size, int x_size);
void print_overlay_guidance(GameInfo_t* game_info);
void print_overlay_statistics(GameInfo_t* game_info);
void print_overlay_next_brick(GameInfo_t* game_info, bool print_flag);

void print_gamefield(GameInfo_t* game_info);
void print_gamefield_pixel(GameInfo_t* game_info, int rows, int cols);

#endif