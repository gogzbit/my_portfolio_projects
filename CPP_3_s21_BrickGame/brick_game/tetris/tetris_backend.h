#ifndef TETRIS_BACKEND_H_
#define TETRIS_BACKEND_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FIELD_COLS_BACK 10
#define FIELD_ROWS_BACK 20

#define FIELD_TMP_COLS_BACK 14  // 0 1 [2 <-game field-> 11] 12 13
#define FIELD_TMP_ROWS_BACK 23  // 0 [1 <-game field-> 20] 21 22

#define FIELD_BRICK_SIZE 4

#define BRICK_START_X_POS 5
#define BRICK_START_Y_POS 0

#define CYCLES_BEFORE_SHIFT_DOWN 10

#define FILE_SAVE_NAME_TETRIS "./statistics_tetris.txt"

#ifndef UserAction_t_
#define UserAction_t_
typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,
  Down,
  Action
} UserAction_t;
#endif

#ifndef GameInfo_t_
#define GameInfo_t_
typedef struct {
  int **field;
  int **next;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
} GameInfo_t;
#endif

typedef struct {
  int **field_tmp;
  int **field_upd;
  int **brick_tmp;
  int **brick_upd;
  int brick_type;
  int next_type;
  int brick_x_pos;
  int brick_y_pos;
  int count_num_keys_before_shift_down;
  int game_over;
  FILE *file;
} GameInfo_t_tmp;

// ##################
// USER INPUT
// ##################

void userInput(UserAction_t action, bool hold);
void userInput_start();
void userInput_pause();
void userInput_terminate();
void userInput_left();
void userInput_right();
void userInput_up();
void userInput_down();
void userInput_action();

void init_game_structs();

void create_matrix(int ***field, int rows, int cols);
void delete_matrix(int ***field, int rows);
void fill_matrix_zero(int ***field, int rows, int cols);

void generate_next();
void copy_databrick_to_next(const int brick_src[4][4]);
void copy_next_to_brick_upd();
void copy_brick(int ***brick_src, int ***brick_dst);
void generate_brick_start_pos();

bool is_next_step_xy_out_of_range(int step_x, int step_y);
bool is_left_margin_next_step_x_collide(int ***brick, int step_x);
bool is_right_margin_next_step_x_collide(int ***brick, int step_x);
bool is_down_margin_next_step_y_collide(int ***brick, int step_y);

bool is_another_pixel_next_step_xy_collide(int ***brick, int step_x,
                                           int step_y);

void rotate_no_shift();
void rotate_shift_from_0_pos();
void rotate_shift_from_1_pos();
void rotate_shift_from_9_pos();
void rotate_shift_from_10_pos();

// ##################
// UPDATE STATE
// ##################

GameInfo_t updateCurrentState();
void copy_field_tmp_to_field_upd();
void insert_brick_upd_to_field_tmp(int ***field_tmp);
void copy_field_upd_to_field();

int remove_filled_lines_field_tmp();
void delete_filled_line_fill_zero_first_line_field_tmp_cur(int row);
void calculate_score(int removed_lines);
void increase_level_speed();

bool is_up_margin_reached();

void read_high_score_from_file();
void write_high_score_to_file();

// ##################
// DEBUG TOOLS FOR C
// ##################

// GameInfo_t *game_info_pointer_get();
// GameInfo_t_tmp *game_info_tmp_pointer_get();
// void userInput_diagnostic_info(UserAction_t action, bool hold);

#ifdef __cplusplus
}
#endif

#endif
