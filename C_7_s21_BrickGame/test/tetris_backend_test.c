#include "./tetris_backend_test.h"
static const int brick_1[4][4] = {
    {1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};  //  |__
static const int brick_2[4][4] = {
    {0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};  //  __|
static const int brick_3[4][4] = {
    {0, 1, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};  //  _|_
static const int brick_4[4][4] = {
    {0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};  //  _|-
static const int brick_5[4][4] = {
    {1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};  //  -|_
static const int brick_6[4][4] = {
    {0, 0, 0, 0}, {0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}};  //  O
static const int brick_7[4][4] = {
    {0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}};  //  ----

// userInput_start {create matrix, fill matrix, delete matrix}

START_TEST(tetris_backend_test_1) {
  GameInfo_t* game_info_1;
  GameInfo_t_tmp* game_info_tmp_1;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Start;
  userInput(action_1, hold);

  game_info_1 = game_info_pointer_get();
  game_info_tmp_1 = game_info_tmp_pointer_get();

  for (int i = 0; i < FIELD_ROWS_BACK; i++) {
    for (int j = 0; j < FIELD_COLS_BACK; j++) {
      ck_assert_int_eq(game_info_1->field[i][j], 0);
    }
  }

  for (int i = 0; i < FIELD_TMP_ROWS_BACK; i++) {
    for (int j = 0; j < FIELD_TMP_COLS_BACK; j++) {
      ck_assert_int_eq(game_info_tmp_1->field_tmp[i][j], 0);
    }
  }

  for (int i = 0; i < FIELD_TMP_ROWS_BACK; i++) {
    for (int j = 0; j < FIELD_TMP_COLS_BACK; j++) {
      ck_assert_int_eq(game_info_tmp_1->field_upd[i][j], 0);
    }
  }

  ck_assert_int_eq(game_info_1->next[1][1], 1);

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      ck_assert_int_eq(game_info_tmp_1->brick_tmp[i][j], 0);
    }
  }

  ck_assert_int_eq(game_info_tmp_1->brick_upd[1][1], 1);

  userInput_terminate();
}
END_TEST

// userInput_start {init_game_structs}

START_TEST(tetris_backend_test_2) {
  GameInfo_t* game_info_1;
  GameInfo_t_tmp* game_info_tmp_1;

  init_game_structs();

  game_info_1 = game_info_pointer_get();
  game_info_tmp_1 = game_info_tmp_pointer_get();

  ck_assert_ptr_null(game_info_1->field);
  ck_assert_ptr_null(game_info_1->next);
  ck_assert_int_eq(game_info_1->score, 0);
  ck_assert_int_eq(game_info_1->score, 0);
  ck_assert_int_eq(game_info_1->high_score, 0);
  ck_assert_int_eq(game_info_1->level, 1);
  ck_assert_int_eq(game_info_1->speed, 1);
  ck_assert_int_eq(game_info_1->pause, 0);

  ck_assert_ptr_null(game_info_tmp_1->field_tmp);
  ck_assert_ptr_null(game_info_tmp_1->field_upd);
  ck_assert_ptr_null(game_info_tmp_1->brick_tmp);
  ck_assert_ptr_null(game_info_tmp_1->brick_upd);
  ck_assert_int_eq(game_info_tmp_1->brick_type, -1);
  ck_assert_int_eq(game_info_tmp_1->next_type, -1);
  ck_assert_int_eq(game_info_tmp_1->brick_x_pos, -1);
  ck_assert_int_eq(game_info_tmp_1->brick_y_pos, -1);
  ck_assert_int_eq(game_info_tmp_1->count_num_keys_before_shift_down, 0);
  ck_assert_int_eq(game_info_tmp_1->game_over, 0);
  ck_assert_ptr_null(game_info_tmp_1->file);

  userInput_terminate();
}
END_TEST

// userInput_start {generate_next, copy_next_to_brick_upd}

START_TEST(tetris_backend_test_3) {
  GameInfo_t* game_info_1;
  GameInfo_t_tmp* game_info_tmp_1;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Start;
  userInput(action_1, hold);

  game_info_1 = game_info_pointer_get();
  game_info_tmp_1 = game_info_tmp_pointer_get();

  switch (game_info_tmp_1->next_type) {
    case 1:
      for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++)
          ck_assert_int_eq(game_info_1->next[i][j], brick_1[i][j]);
      }
      break;
    case 2:
      for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++)
          ck_assert_int_eq(game_info_1->next[i][j], brick_2[i][j]);
      }
      break;
    case 3:
      for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++)
          ck_assert_int_eq(game_info_1->next[i][j], brick_3[i][j]);
      }
      break;
    case 4:
      for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++)
          ck_assert_int_eq(game_info_1->next[i][j], brick_4[i][j]);
      }
      break;
    default:
      break;
  }

  userInput_terminate();
}
END_TEST

// userInput_start {generate_next, copy_next_to_brick_upd}

START_TEST(tetris_backend_test_4) {
  GameInfo_t* game_info_1;
  GameInfo_t_tmp* game_info_tmp_1;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Start;
  userInput(action_1, hold);

  game_info_1 = game_info_pointer_get();
  game_info_tmp_1 = game_info_tmp_pointer_get();

  switch (game_info_tmp_1->next_type) {
    case 5:
      for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++)
          ck_assert_int_eq(game_info_1->next[i][j], brick_5[i][j]);
      }
      break;
    case 6:
      for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++)
          ck_assert_int_eq(game_info_1->next[i][j], brick_6[i][j]);
      }
      break;
    case 7:
      for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++)
          ck_assert_int_eq(game_info_1->next[i][j], brick_7[i][j]);
      }
      break;
    default:
      break;
  }

  userInput_terminate();
}
END_TEST

// userInput_pause

START_TEST(tetris_backend_test_5) {
  GameInfo_t* game_info_1;
  UserAction_t action_1;
  bool hold = true;

  game_info_1 = game_info_pointer_get();

  init_game_structs();
  ck_assert_int_eq(game_info_1->pause, 0);

  action_1 = Pause;
  userInput(action_1, hold);

  game_info_1 = game_info_pointer_get();

  ck_assert_int_eq(game_info_1->pause, 1);

  action_1 = Pause;
  userInput(action_1, hold);

  game_info_1 = game_info_pointer_get();

  ck_assert_int_eq(game_info_1->pause, 0);
}

// userInput_terminate

START_TEST(tetris_backend_test_6) {
  GameInfo_t* game_info_1;
  GameInfo_t_tmp* game_info_tmp_1;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Terminate;
  userInput(action_1, hold);

  game_info_1 = game_info_pointer_get();
  game_info_tmp_1 = game_info_tmp_pointer_get();

  userInput_terminate();

  ck_assert_ptr_null(game_info_1->field);
  ck_assert_ptr_null(game_info_1->next);

  ck_assert_ptr_null(game_info_tmp_1->field_tmp);
  ck_assert_ptr_null(game_info_tmp_1->field_upd);
  ck_assert_ptr_null(game_info_tmp_1->brick_tmp);
  ck_assert_ptr_null(game_info_tmp_1->brick_upd);
}
END_TEST

// userInput_left

START_TEST(tetris_backend_test_7) {
  GameInfo_t_tmp* game_info_tmp_1;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Start;
  userInput(action_1, hold);

  game_info_tmp_1 = game_info_tmp_pointer_get();
  game_info_tmp_1->brick_x_pos = 3;
  game_info_tmp_1->brick_y_pos = 3;

  action_1 = Left;
  userInput(action_1, hold);

  ck_assert_int_eq(game_info_tmp_1->brick_x_pos, 2);

  userInput_terminate();
}
END_TEST

// userInput_right

START_TEST(tetris_backend_test_8) {
  GameInfo_t_tmp* game_info_tmp_1;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Start;
  userInput(action_1, hold);

  game_info_tmp_1 = game_info_tmp_pointer_get();
  game_info_tmp_1->brick_x_pos = 3;
  game_info_tmp_1->brick_y_pos = 3;

  action_1 = Right;
  userInput(action_1, hold);

  ck_assert_int_eq(game_info_tmp_1->brick_x_pos, 4);

  userInput_terminate();
}
END_TEST

// userInput_down

START_TEST(tetris_backend_test_9) {
  GameInfo_t_tmp* game_info_tmp_1;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Start;
  userInput(action_1, hold);

  game_info_tmp_1 = game_info_tmp_pointer_get();
  game_info_tmp_1->brick_x_pos = 3;
  game_info_tmp_1->brick_y_pos = 3;

  action_1 = Down;
  userInput(action_1, hold);

  ck_assert_int_eq(game_info_tmp_1->brick_y_pos, 4);

  userInput_terminate();
}
END_TEST

// userInput_left + userInput_right {is_next_step_xy_out_of_range}

START_TEST(tetris_backend_test_10) {
  GameInfo_t_tmp* game_info_tmp_1;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Start;
  userInput(action_1, hold);

  game_info_tmp_1 = game_info_tmp_pointer_get();

  game_info_tmp_1->brick_x_pos = 0;
  game_info_tmp_1->brick_y_pos = 0;
  ck_assert_int_ne(is_next_step_xy_out_of_range(-1, 0), 0);

  game_info_tmp_1->brick_x_pos = 10;
  game_info_tmp_1->brick_y_pos = 0;
  ck_assert_int_ne(is_next_step_xy_out_of_range(+1, 0), 0);

  game_info_tmp_1->brick_x_pos = 0;
  game_info_tmp_1->brick_y_pos = 19;
  ck_assert_int_ne(is_next_step_xy_out_of_range(0, 1), 0);

  userInput_terminate();
}
END_TEST

// userInput_left + userInput_right + userInput_down
// {is_left_margin_next_step_x_collide}

START_TEST(tetris_backend_test_11) {
  GameInfo_t_tmp* game_info_tmp_1;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Start;
  userInput(action_1, hold);

  game_info_tmp_1 = game_info_tmp_pointer_get();

  game_info_tmp_1->brick_x_pos = 1;
  game_info_tmp_1->brick_tmp[0][0] = 1;
  ck_assert_int_ne(
      is_left_margin_next_step_x_collide(&(game_info_tmp_1->brick_tmp), -1), 0);

  game_info_tmp_1->brick_x_pos = 2;
  game_info_tmp_1->brick_tmp[0][0] = 1;
  ck_assert_int_ne(
      is_left_margin_next_step_x_collide(&(game_info_tmp_1->brick_tmp), -1), 0);

  userInput_terminate();
}
END_TEST

// userInput_left + userInput_right + userInput_down
// {is_right_margin_next_step_y_collide}

START_TEST(tetris_backend_test_12) {
  GameInfo_t_tmp* game_info_tmp_1;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Start;
  userInput(action_1, hold);

  game_info_tmp_1 = game_info_tmp_pointer_get();

  game_info_tmp_1->brick_x_pos = 9;
  game_info_tmp_1->brick_tmp[0][3] = 1;
  ck_assert_int_ne(
      is_right_margin_next_step_x_collide(&(game_info_tmp_1->brick_tmp), +1),
      0);

  game_info_tmp_1->brick_x_pos = 8;
  game_info_tmp_1->brick_tmp[0][3] = 1;
  ck_assert_int_ne(
      is_right_margin_next_step_x_collide(&(game_info_tmp_1->brick_tmp), +1),
      0);

  userInput_terminate();
}
END_TEST

// userInput_left + userInput_right + userInput_down
// {is_down_margin_next_step_y_collide}

START_TEST(tetris_backend_test_13) {
  GameInfo_t_tmp* game_info_tmp_1;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Start;
  userInput(action_1, hold);

  game_info_tmp_1 = game_info_tmp_pointer_get();

  game_info_tmp_1->brick_y_pos = 18;
  game_info_tmp_1->brick_tmp[3][0] = 1;
  ck_assert_int_ne(
      is_down_margin_next_step_y_collide(&(game_info_tmp_1->brick_tmp), +1), 0);

  game_info_tmp_1->brick_y_pos = 17;
  game_info_tmp_1->brick_tmp[3][0] = 1;
  ck_assert_int_ne(
      is_down_margin_next_step_y_collide(&(game_info_tmp_1->brick_tmp), +1), 0);

  userInput_terminate();
}
END_TEST

// userInput_left + userInput_right + userInput_down
// {is_another_pixel_next_step_xy_collide}

START_TEST(tetris_backend_test_14) {
  GameInfo_t_tmp* game_info_tmp_1;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Start;
  userInput(action_1, hold);

  game_info_tmp_1 = game_info_tmp_pointer_get();

  game_info_tmp_1->brick_x_pos = 5;
  game_info_tmp_1->brick_y_pos = 5;
  game_info_tmp_1->brick_tmp[0][0] = 1;
  game_info_tmp_1->field_tmp[5][4] = 1;
  ck_assert_int_ne(is_another_pixel_next_step_xy_collide(
                       &(game_info_tmp_1->brick_tmp), -1, 0),
                   0);

  userInput_terminate();
}
END_TEST

// userInput_action {rotate_no_shift}

START_TEST(tetris_backend_test_15) {
  GameInfo_t_tmp* game_info_tmp_1;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Start;
  userInput(action_1, hold);

  game_info_tmp_1 = game_info_tmp_pointer_get();

  game_info_tmp_1->brick_x_pos = 5;
  game_info_tmp_1->brick_y_pos = 5;
  fill_matrix_zero(&game_info_tmp_1->brick_tmp, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->brick_upd, 4, 4);
  game_info_tmp_1->brick_tmp[0][0] = 1;

  action_1 = Action;
  userInput(action_1, hold);

  ck_assert_int_eq(game_info_tmp_1->brick_upd[0][0], 0);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[0][3], 0);

  userInput_terminate();
}
END_TEST

// userInput_action {rotate_shift_from_0_pos}

START_TEST(tetris_backend_test_16) {
  GameInfo_t_tmp* game_info_tmp_1;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Start;
  userInput(action_1, hold);
  game_info_tmp_1 = game_info_tmp_pointer_get();

  game_info_tmp_1->brick_y_pos = 5;

  game_info_tmp_1->brick_x_pos = 0;
  game_info_tmp_1->brick_type = 7;
  fill_matrix_zero(&game_info_tmp_1->brick_tmp, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->brick_upd, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->field_tmp, 4, 4);
  game_info_tmp_1->brick_upd[0][3] = 1;
  action_1 = Action;
  userInput(action_1, hold);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[0][3], 0);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[3][3], 1);
  ck_assert_int_eq(game_info_tmp_1->brick_x_pos, 0);

  game_info_tmp_1->brick_x_pos = 0;
  game_info_tmp_1->brick_type = 7;
  fill_matrix_zero(&game_info_tmp_1->brick_tmp, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->brick_upd, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->field_tmp, 4, 4);
  game_info_tmp_1->brick_upd[2][0] = 1;
  action_1 = Action;
  userInput(action_1, hold);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[2][0], 0);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[0][1], 1);
  ck_assert_int_eq(game_info_tmp_1->brick_x_pos, 1);

  game_info_tmp_1->brick_x_pos = 0;
  game_info_tmp_1->brick_type = 7;
  fill_matrix_zero(&game_info_tmp_1->brick_tmp, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->brick_upd, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->field_tmp, 4, 4);
  game_info_tmp_1->brick_upd[3][0] = 1;
  action_1 = Action;
  userInput(action_1, hold);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[3][0], 0);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[0][0], 1);
  ck_assert_int_eq(game_info_tmp_1->brick_x_pos, 2);

  userInput_terminate();
}
END_TEST

// userInput_action {rotate_shift_from_1_pos}

START_TEST(tetris_backend_test_17) {
  GameInfo_t_tmp* game_info_tmp_1;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Start;
  userInput(action_1, hold);
  game_info_tmp_1 = game_info_tmp_pointer_get();

  game_info_tmp_1->brick_y_pos = 5;

  game_info_tmp_1->brick_x_pos = 1;
  game_info_tmp_1->brick_type = 7;
  fill_matrix_zero(&game_info_tmp_1->brick_tmp, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->brick_upd, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->field_tmp, 4, 4);
  game_info_tmp_1->brick_upd[0][3] = 1;
  action_1 = Action;
  userInput(action_1, hold);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[0][3], 0);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[3][3], 1);
  ck_assert_int_eq(game_info_tmp_1->brick_x_pos, 1);

  game_info_tmp_1->brick_x_pos = 1;
  game_info_tmp_1->brick_type = 7;
  fill_matrix_zero(&game_info_tmp_1->brick_tmp, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->brick_upd, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->field_tmp, 4, 4);
  game_info_tmp_1->brick_upd[3][0] = 1;
  action_1 = Action;
  userInput(action_1, hold);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[3][0], 0);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[0][0], 1);
  ck_assert_int_eq(game_info_tmp_1->brick_x_pos, 2);

  userInput_terminate();
}
END_TEST

// userInput_action {rotate_shift_from_9_pos}

START_TEST(tetris_backend_test_18) {
  GameInfo_t_tmp* game_info_tmp_1;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Start;
  userInput(action_1, hold);
  game_info_tmp_1 = game_info_tmp_pointer_get();

  game_info_tmp_1->brick_y_pos = 5;

  game_info_tmp_1->brick_x_pos = 9;
  game_info_tmp_1->brick_type = 7;
  fill_matrix_zero(&game_info_tmp_1->brick_tmp, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->brick_upd, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->field_tmp, 4, 4);
  game_info_tmp_1->brick_upd[3][0] = 1;
  action_1 = Action;
  userInput(action_1, hold);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[3][0], 0);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[0][0], 1);
  ck_assert_int_eq(game_info_tmp_1->brick_x_pos, 9);

  game_info_tmp_1->brick_x_pos = 9;
  game_info_tmp_1->brick_type = 7;
  fill_matrix_zero(&game_info_tmp_1->brick_tmp, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->brick_upd, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->field_tmp, 4, 4);
  game_info_tmp_1->brick_upd[0][0] = 1;
  action_1 = Action;
  userInput(action_1, hold);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[0][0], 0);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[0][3], 1);
  ck_assert_int_eq(game_info_tmp_1->brick_x_pos, 8);

  userInput_terminate();
}
END_TEST

// userInput_action {rotate_shift_from_10_pos}

START_TEST(tetris_backend_test_19) {
  GameInfo_t_tmp* game_info_tmp_1;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Start;
  userInput(action_1, hold);
  game_info_tmp_1 = game_info_tmp_pointer_get();

  game_info_tmp_1->brick_y_pos = 5;

  game_info_tmp_1->brick_x_pos = 10;
  game_info_tmp_1->brick_type = 7;
  fill_matrix_zero(&game_info_tmp_1->brick_tmp, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->brick_upd, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->field_tmp, 4, 4);
  game_info_tmp_1->brick_upd[3][0] = 1;
  action_1 = Action;
  userInput(action_1, hold);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[3][0], 0);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[0][0], 1);
  ck_assert_int_eq(game_info_tmp_1->brick_x_pos, 10);

  game_info_tmp_1->brick_x_pos = 10;
  game_info_tmp_1->brick_type = 7;
  fill_matrix_zero(&game_info_tmp_1->brick_tmp, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->brick_upd, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->field_tmp, 4, 4);
  game_info_tmp_1->brick_upd[1][0] = 1;
  action_1 = Action;
  userInput(action_1, hold);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[1][0], 0);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[0][2], 1);
  ck_assert_int_eq(game_info_tmp_1->brick_x_pos, 9);

  game_info_tmp_1->brick_x_pos = 10;
  game_info_tmp_1->brick_type = 7;
  fill_matrix_zero(&game_info_tmp_1->brick_tmp, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->brick_upd, 4, 4);
  fill_matrix_zero(&game_info_tmp_1->field_tmp, 4, 4);
  game_info_tmp_1->brick_upd[0][0] = 1;
  action_1 = Action;
  userInput(action_1, hold);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[0][0], 0);
  ck_assert_int_eq(game_info_tmp_1->brick_upd[0][3], 1);
  ck_assert_int_eq(game_info_tmp_1->brick_x_pos, 8);

  userInput_terminate();
}
END_TEST

// updateCurrentState 1

START_TEST(tetris_backend_test_20) {
  GameInfo_t game_info;
  UserAction_t action_1;
  bool hold = true;

  action_1 = Start;
  userInput(action_1, hold);

  action_1 = Down;
  userInput(action_1, hold);
  action_1 = Down;
  userInput(action_1, hold);
  action_1 = Down;
  userInput(action_1, hold);
  updateCurrentState();

  action_1 = Left;
  userInput(action_1, hold);
  action_1 = Left;
  userInput(action_1, hold);
  action_1 = Left;
  userInput(action_1, hold);
  updateCurrentState();
  action_1 = Left;
  userInput(action_1, hold);
  updateCurrentState();

  action_1 = Action;
  userInput(action_1, hold);
  updateCurrentState();

  action_1 = Pause;
  userInput(action_1, hold);
  game_info = updateCurrentState();

  ck_assert_int_eq(game_info.pause, 1);

  userInput_terminate();
}
END_TEST

// updateCurrentState 2

START_TEST(tetris_backend_test_21) {
  GameInfo_t_tmp* game_info_tmp_1;
  GameInfo_t game_info;
  UserAction_t action_1;
  bool hold = true;

  game_info_tmp_1 = game_info_tmp_pointer_get();

  action_1 = Start;
  userInput(action_1, hold);

  action_1 = Action;
  userInput(action_1, hold);
  updateCurrentState();

  for (int i = 2; i < 12; i++) {
    game_info_tmp_1->field_tmp[10][i] = 1;
  }
  updateCurrentState();

  action_1 = Pause;
  userInput(action_1, hold);
  game_info = updateCurrentState();

  ck_assert_int_eq(game_info.pause, 1);

  userInput_terminate();
}
END_TEST

// updateCurrentState 3

START_TEST(tetris_backend_test_22) {
  GameInfo_t_tmp* game_info_tmp_1;
  GameInfo_t game_info;
  UserAction_t action_1;
  bool hold = true;

  game_info_tmp_1 = game_info_tmp_pointer_get();

  action_1 = Start;
  userInput(action_1, hold);

  action_1 = Action;
  userInput(action_1, hold);
  updateCurrentState();

  game_info_tmp_1->brick_x_pos = 18;
  game_info_tmp_1->brick_tmp[3][0] = 1;
  updateCurrentState();

  action_1 = Up;
  userInput(action_1, hold);
  updateCurrentState();

  action_1 = Pause;
  userInput(action_1, hold);
  game_info = updateCurrentState();

  ck_assert_int_eq(game_info.pause, 1);

  userInput_terminate();
}
END_TEST

// updateCurrentState 4

START_TEST(tetris_backend_test_23) {
  GameInfo_t_tmp* game_info_tmp_1;
  GameInfo_t game_info;
  UserAction_t action_1;
  bool hold = true;

  game_info_tmp_1 = game_info_tmp_pointer_get();

  action_1 = Start;
  userInput(action_1, hold);

  updateCurrentState();
  updateCurrentState();
  updateCurrentState();

  game_info_tmp_1->field_tmp[1][5] = 1;
  updateCurrentState();

  ck_assert_int_ge(game_info_tmp_1->game_over, 1);

  action_1 = Pause;
  userInput(action_1, hold);
  game_info = updateCurrentState();

  ck_assert_int_eq(game_info.pause, 1);

  userInput_terminate();
}
END_TEST

// updateCurrentState 5

START_TEST(tetris_backend_test_24) {
  GameInfo_t_tmp* game_info_tmp_1;
  GameInfo_t game_info;
  UserAction_t action_1;
  bool hold = true;

  game_info_tmp_1 = game_info_tmp_pointer_get();

  action_1 = Start;
  userInput(action_1, hold);

  action_1 = Action;
  game_info_tmp_1->brick_type = 1;
  userInput(action_1, hold);
  game_info_tmp_1->brick_type = 6;
  userInput(action_1, hold);

  updateCurrentState();
  updateCurrentState();
  updateCurrentState();
  updateCurrentState();
  updateCurrentState();
  updateCurrentState();
  updateCurrentState();
  updateCurrentState();
  updateCurrentState();
  updateCurrentState();
  updateCurrentState();
  updateCurrentState();
  updateCurrentState();

  ck_assert_int_ge(game_info_tmp_1->brick_x_pos, 1);

  action_1 = Pause;
  userInput(action_1, hold);
  game_info = updateCurrentState();

  ck_assert_int_eq(game_info.pause, 1);

  userInput_terminate();
}
END_TEST

Suite* suite(void) {
  Suite* suite = suite_create("\033[32m tetris_backend_test \033[0m");
  TCase* tcase = tcase_create("core");

  tcase_add_test(tcase, tetris_backend_test_1);
  tcase_add_test(tcase, tetris_backend_test_2);
  tcase_add_test(tcase, tetris_backend_test_3);
  tcase_add_test(tcase, tetris_backend_test_4);
  tcase_add_test(tcase, tetris_backend_test_5);
  tcase_add_test(tcase, tetris_backend_test_6);
  tcase_add_test(tcase, tetris_backend_test_7);
  tcase_add_test(tcase, tetris_backend_test_8);
  tcase_add_test(tcase, tetris_backend_test_9);
  tcase_add_test(tcase, tetris_backend_test_10);
  tcase_add_test(tcase, tetris_backend_test_11);
  tcase_add_test(tcase, tetris_backend_test_12);
  tcase_add_test(tcase, tetris_backend_test_13);
  tcase_add_test(tcase, tetris_backend_test_14);
  tcase_add_test(tcase, tetris_backend_test_15);
  tcase_add_test(tcase, tetris_backend_test_16);
  tcase_add_test(tcase, tetris_backend_test_17);
  tcase_add_test(tcase, tetris_backend_test_18);
  tcase_add_test(tcase, tetris_backend_test_19);
  tcase_add_test(tcase, tetris_backend_test_20);
  tcase_add_test(tcase, tetris_backend_test_21);
  tcase_add_test(tcase, tetris_backend_test_22);
  tcase_add_test(tcase, tetris_backend_test_23);
  tcase_add_test(tcase, tetris_backend_test_24);

  suite_add_tcase(suite, tcase);
  return suite;
}

void case_test_runner(Suite* suite, int* fail_count) {
  SRunner* suite_runner = srunner_create(suite);
  srunner_run_all(suite_runner, CK_NORMAL);
  *fail_count = srunner_ntests_failed(suite_runner);
  srunner_free(suite_runner);
}

int main(void) {
  int fail_count = 0;
  case_test_runner(suite(), &fail_count);

  return fail_count;
}
