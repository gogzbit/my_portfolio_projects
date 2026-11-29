#include "./tetris_backend.h"

static GameInfo_t game_info;
static GameInfo_t_tmp game_info_tmp;

static const int brick_1[FIELD_BRICK_SIZE][FIELD_BRICK_SIZE] = {
    {1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};  //  |__
static const int brick_2[FIELD_BRICK_SIZE][FIELD_BRICK_SIZE] = {
    {0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};  //  __|
static const int brick_3[FIELD_BRICK_SIZE][FIELD_BRICK_SIZE] = {
    {0, 1, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};  //  _|_
static const int brick_4[FIELD_BRICK_SIZE][FIELD_BRICK_SIZE] = {
    {0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};  //  _|-
static const int brick_5[FIELD_BRICK_SIZE][FIELD_BRICK_SIZE] = {
    {1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};  //  -|_
static const int brick_6[FIELD_BRICK_SIZE][FIELD_BRICK_SIZE] = {
    {0, 0, 0, 0}, {0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}};  //  O
static const int brick_7[FIELD_BRICK_SIZE][FIELD_BRICK_SIZE] = {
    {0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}};  //  ----

// ##################
// USER INPUT
// ##################

void userInput(UserAction_t action, bool hold) {
  if (action == Start) {
    userInput_start();
  } else if (action == Pause) {
    userInput_pause();
  } else if (action == Terminate) {
    userInput_terminate();
  } else if (action == Left && game_info.pause == 0) {
    userInput_left();
  } else if (action == Right && game_info.pause == 0) {
    userInput_right();
  } else if (action == Up && game_info.pause == 0) {
    userInput_up();
  } else if (action == Down && game_info.pause == 0) {
    userInput_down();
  } else if (action == Action && game_info.pause == 0) {
    userInput_action();
  }

  if (hold == true) {
    // userInput_diagnostic_info(action, hold);
  }
  return;
}

void userInput_start() {
  if (game_info.field == NULL) {
    srand(time(NULL));
    init_game_structs();

    create_matrix(&(game_info.field), FIELD_ROWS_BACK, FIELD_COLS_BACK);
    create_matrix(&(game_info_tmp.field_tmp), FIELD_TMP_ROWS_BACK,
                  FIELD_TMP_COLS_BACK);
    create_matrix(&(game_info_tmp.field_upd), FIELD_TMP_ROWS_BACK,
                  FIELD_TMP_COLS_BACK);

    create_matrix(&(game_info.next), FIELD_BRICK_SIZE, FIELD_BRICK_SIZE);
    create_matrix(&(game_info_tmp.brick_tmp), FIELD_BRICK_SIZE,
                  FIELD_BRICK_SIZE);
    create_matrix(&(game_info_tmp.brick_upd), FIELD_BRICK_SIZE,
                  FIELD_BRICK_SIZE);

    fill_matrix_zero(&(game_info.field), FIELD_ROWS_BACK, FIELD_COLS_BACK);
    fill_matrix_zero(&(game_info_tmp.field_tmp), FIELD_TMP_ROWS_BACK,
                     FIELD_TMP_COLS_BACK);
    fill_matrix_zero(&(game_info_tmp.field_upd), FIELD_TMP_ROWS_BACK,
                     FIELD_TMP_COLS_BACK);

    fill_matrix_zero(&(game_info.next), FIELD_BRICK_SIZE, FIELD_BRICK_SIZE);
    fill_matrix_zero(&(game_info_tmp.brick_tmp), FIELD_BRICK_SIZE,
                     FIELD_BRICK_SIZE);
    fill_matrix_zero(&(game_info_tmp.brick_upd), FIELD_BRICK_SIZE,
                     FIELD_BRICK_SIZE);

    generate_next();
    copy_next_to_brick_upd();
    generate_brick_start_pos();

    fill_matrix_zero(&(game_info_tmp.brick_tmp), FIELD_BRICK_SIZE,
                     FIELD_BRICK_SIZE);
    generate_next();
  }

  return;
}

void userInput_pause() {
  if (game_info.pause == 0) {
    game_info.pause = 1;
  } else {
    game_info.pause = 0;
  }

  return;
}

void userInput_terminate() {
  delete_matrix(&(game_info.field), FIELD_ROWS_BACK);
  delete_matrix(&(game_info_tmp.field_tmp), FIELD_TMP_ROWS_BACK);
  delete_matrix(&(game_info_tmp.field_upd), FIELD_TMP_ROWS_BACK);

  delete_matrix(&(game_info.next), FIELD_BRICK_SIZE);
  delete_matrix(&(game_info_tmp.brick_tmp), FIELD_BRICK_SIZE);
  delete_matrix(&(game_info_tmp.brick_upd), FIELD_BRICK_SIZE);

  write_high_score_to_file();

  return;
}

void userInput_left() {
  if ((is_next_step_xy_out_of_range(-1, 0) == false) &&
      (is_left_margin_next_step_x_collide(&(game_info_tmp.brick_upd), -1) ==
       false) &&
      (is_another_pixel_next_step_xy_collide(&(game_info_tmp.brick_upd), -1,
                                             0) == false)) {
    game_info_tmp.brick_x_pos -= 1;
  }

  return;
}

void userInput_right() {
  if ((is_next_step_xy_out_of_range(+1, 0) == false) &&
      (is_right_margin_next_step_x_collide(&(game_info_tmp.brick_upd), +1) ==
       false) &&
      (is_another_pixel_next_step_xy_collide(&(game_info_tmp.brick_upd), +1,
                                             0) == false)) {
    game_info_tmp.brick_x_pos += 1;
  }

  return;
}

void userInput_up() {
  // do nothing

  return;
}

void userInput_down() {
  if ((is_next_step_xy_out_of_range(0, +1) == false) &&
      (is_down_margin_next_step_y_collide(&(game_info_tmp.brick_upd), +1) ==
       false) &&
      (is_another_pixel_next_step_xy_collide(&(game_info_tmp.brick_upd), 0,
                                             +1) == false)) {
    game_info_tmp.brick_y_pos += 1;
  }

  return;
}

void userInput_action() {
  if (game_info_tmp.brick_upd != NULL && game_info_tmp.brick_tmp != NULL) {
    int brick_size_factor = -1;

    if (game_info_tmp.brick_type <= 5) {
      brick_size_factor = 1;
    } else {
      brick_size_factor = 0;
    }

    for (int i = 0; i < FIELD_BRICK_SIZE - brick_size_factor; i++) {
      for (int j = 0; j < FIELD_BRICK_SIZE - brick_size_factor; j++) {
        game_info_tmp.brick_tmp[i][j] =
            game_info_tmp
                .brick_upd[FIELD_BRICK_SIZE - brick_size_factor - j - 1][i];
      }
    }

    if ((game_info_tmp.brick_x_pos >= 2) && (game_info_tmp.brick_x_pos <= 8)) {
      rotate_no_shift();
    } else if (game_info_tmp.brick_x_pos == 0) {
      rotate_shift_from_0_pos();
    } else if (game_info_tmp.brick_x_pos == 1) {
      rotate_shift_from_1_pos();
    } else if (game_info_tmp.brick_x_pos == 9) {
      rotate_shift_from_9_pos();
    } else if (game_info_tmp.brick_x_pos == 10) {
      rotate_shift_from_10_pos();
    }
  }

  return;
}

void init_game_structs() {
  game_info.field = NULL;
  game_info.next = NULL;
  game_info.score = 0;
  read_high_score_from_file();
  game_info.level = 1;
  game_info.speed = 1;
  game_info.pause = 0;

  game_info_tmp.field_tmp = NULL;
  game_info_tmp.field_upd = NULL;
  game_info_tmp.brick_tmp = NULL;
  game_info_tmp.brick_upd = NULL;
  game_info_tmp.brick_type = -1;
  game_info_tmp.next_type = -1;
  game_info_tmp.brick_x_pos = -1;
  game_info_tmp.brick_y_pos = -1;
  game_info_tmp.count_num_keys_before_shift_down = 0;
  game_info_tmp.game_over = 0;
  game_info_tmp.file = NULL;

  return;
}

void create_matrix(int ***field, int rows, int cols) {
  *field = (int **)calloc(rows, sizeof(int *));
  if ((*field) != NULL) {
    for (int i = 0; i < rows; ++i) {
      (*field)[i] = (int *)calloc(cols, sizeof(int));
      if ((*field)[i] == NULL) {
        delete_matrix(&(game_info.field), rows);
        i = rows;
      }
    }
  }

  return;
}

void delete_matrix(int ***field, int rows) {
  if ((*field) != NULL) {
    for (int i = 0; i < rows; ++i) {
      if ((*field)[i] != NULL) {
        free((*field)[i]);
        (*field)[i] = NULL;
      }
    }
    free(*field);
    *field = NULL;
  }

  return;
}

void fill_matrix_zero(int ***field, int rows, int cols) {
  if ((*field) != NULL) {
    for (int i = 0; i < rows; ++i) {
      for (int j = 0; j < cols; ++j) {
        (*field)[i][j] = 0;
      }
    }
  }

  return;
}

void generate_next() {
  game_info_tmp.next_type = 1 + rand() % 7;

  switch (game_info_tmp.next_type) {
    case 1:
      copy_databrick_to_next(brick_1);
      break;
    case 2:
      copy_databrick_to_next(brick_2);
      break;
    case 3:
      copy_databrick_to_next(brick_3);
      break;
    case 4:
      copy_databrick_to_next(brick_4);
      break;
    case 5:
      copy_databrick_to_next(brick_5);
      break;
    case 6:
      copy_databrick_to_next(brick_6);
      break;
    case 7:
      copy_databrick_to_next(brick_7);
      break;
    default:
      break;
  }

  return;
}

void copy_databrick_to_next(
    const int brick_src[FIELD_BRICK_SIZE][FIELD_BRICK_SIZE]) {
  if (game_info.next != NULL) {
    for (int i = 0; i < FIELD_BRICK_SIZE; ++i) {
      for (int j = 0; j < FIELD_BRICK_SIZE; ++j) {
        game_info.next[i][j] = brick_src[i][j];
      }
    }
  }

  return;
}

void copy_next_to_brick_upd() {
  copy_brick(&(game_info.next), &(game_info_tmp.brick_upd));
  game_info_tmp.brick_type = game_info_tmp.next_type;
  return;
}

void copy_brick(int ***brick_src, int ***brick_dst) {
  if ((*brick_src) != NULL && (*brick_dst) != NULL) {
    for (int i = 0; i < FIELD_BRICK_SIZE; ++i) {
      for (int j = 0; j < FIELD_BRICK_SIZE; ++j) {
        (*brick_dst)[i][j] = (*brick_src)[i][j];
      }
    }
  }

  return;
}

void generate_brick_start_pos() {
  if (game_info_tmp.brick_type <= 5) {
    game_info_tmp.brick_y_pos = BRICK_START_Y_POS + 1;
    game_info_tmp.brick_x_pos = BRICK_START_X_POS;
  } else {
    game_info_tmp.brick_y_pos = BRICK_START_Y_POS + 0;
    game_info_tmp.brick_x_pos = BRICK_START_X_POS;
  }

  return;
}

bool is_next_step_xy_out_of_range(int step_x, int step_y) {
  bool result = false;

  if (((game_info_tmp.brick_x_pos + step_x) < 0) ||
      ((game_info_tmp.brick_x_pos + step_x) > 10) ||
      ((game_info_tmp.brick_y_pos + step_y) > 19)) {
    result = true;
  }

  return result;
}

bool is_left_margin_next_step_x_collide(int ***brick, int step_x) {
  bool result = false;

  if ((*brick) != NULL) {
    if (game_info_tmp.brick_x_pos + step_x == 0) {
      for (int i = 0; i < FIELD_BRICK_SIZE; i++) {
        if ((*brick)[i][0] == 1 || (*brick)[i][1] == 1) {
          result = true;
          i = FIELD_BRICK_SIZE;
        }
      }
    }

    if (game_info_tmp.brick_x_pos + step_x == 1) {
      for (int i = 0; i < FIELD_BRICK_SIZE; i++) {
        if ((*brick)[i][0] == 1) {
          result = true;
          i = FIELD_BRICK_SIZE;
        }
      }
    }
  }

  return result;
}

bool is_right_margin_next_step_x_collide(int ***brick, int step_x) {
  bool result = false;

  if ((*brick) != NULL) {
    if (game_info_tmp.brick_x_pos + step_x == 10) {
      for (int i = 0; i < FIELD_BRICK_SIZE; i++) {
        if ((*brick)[i][2] == 1 || (*brick)[i][3] == 1) {
          result = true;
          i = FIELD_BRICK_SIZE;
        }
      }
    }

    if (game_info_tmp.brick_x_pos + step_x == 9) {
      for (int i = 0; i < FIELD_BRICK_SIZE; i++) {
        if ((*brick)[i][3] == 1) {
          result = true;
          i = FIELD_BRICK_SIZE;
        }
      }
    }
  }

  return result;
}

bool is_down_margin_next_step_y_collide(int ***brick, int step_y) {
  bool result = false;

  if ((*brick) != NULL) {
    if (game_info_tmp.brick_y_pos + step_y == 19) {
      for (int i = 0; i < FIELD_BRICK_SIZE; i++) {
        if ((*brick)[2][i] == 1 || (*brick)[3][i] == 1) {
          result = true;
          i = FIELD_BRICK_SIZE;
        }
      }
    }

    if (game_info_tmp.brick_y_pos + step_y == 18) {
      for (int i = 0; i < FIELD_BRICK_SIZE; i++) {
        if ((*brick)[3][i] == 1) {
          result = true;
          i = FIELD_BRICK_SIZE;
        }
      }
    }
  }

  return result;
}

bool is_another_pixel_next_step_xy_collide(int ***brick, int step_x,
                                           int step_y) {
  bool result = false;

  if ((*brick) != NULL && game_info_tmp.field_tmp != NULL) {
    for (int i = 0; i < FIELD_BRICK_SIZE; i++) {
      for (int j = 0; j < FIELD_BRICK_SIZE; j++) {
        if ((game_info_tmp.field_tmp[game_info_tmp.brick_y_pos + step_y + i]
                                    [game_info_tmp.brick_x_pos + step_x + j] ==
             1) &&
            ((*brick)[i][j] == 1)) {
          result = true;
          i = FIELD_BRICK_SIZE;
          j = FIELD_BRICK_SIZE;
        }
      }
    }
  }

  return result;
}

void rotate_no_shift() {
  if ((is_another_pixel_next_step_xy_collide(&(game_info_tmp.brick_tmp), 0,
                                             0) == false) &&
      (is_down_margin_next_step_y_collide(&(game_info_tmp.brick_tmp), 0) ==
       false)) {
    copy_brick(&(game_info_tmp.brick_tmp), &(game_info_tmp.brick_upd));
    fill_matrix_zero(&(game_info_tmp.brick_tmp), FIELD_BRICK_SIZE,
                     FIELD_BRICK_SIZE);
  }

  return;
}

void rotate_shift_from_0_pos() {
  if ((is_another_pixel_next_step_xy_collide(&(game_info_tmp.brick_tmp), 0,
                                             0) == false) &&
      (is_down_margin_next_step_y_collide(&(game_info_tmp.brick_tmp), 0) ==
       false) &&
      (is_left_margin_next_step_x_collide(&(game_info_tmp.brick_tmp), 0) ==
       false)) {
    copy_brick(&(game_info_tmp.brick_tmp), &(game_info_tmp.brick_upd));
    fill_matrix_zero(&(game_info_tmp.brick_tmp), FIELD_BRICK_SIZE,
                     FIELD_BRICK_SIZE);
  } else if ((is_another_pixel_next_step_xy_collide(&(game_info_tmp.brick_tmp),
                                                    +1, 0) == false) &&
             (is_down_margin_next_step_y_collide(&(game_info_tmp.brick_tmp),
                                                 0) == false) &&
             (is_left_margin_next_step_x_collide(&(game_info_tmp.brick_tmp),
                                                 +1) == false)) {
    game_info_tmp.brick_x_pos += 1;
    copy_brick(&(game_info_tmp.brick_tmp), &(game_info_tmp.brick_upd));
    fill_matrix_zero(&(game_info_tmp.brick_tmp), FIELD_BRICK_SIZE,
                     FIELD_BRICK_SIZE);
  } else if ((is_another_pixel_next_step_xy_collide(&(game_info_tmp.brick_tmp),
                                                    +2, 0) == false) &&
             (is_down_margin_next_step_y_collide(&(game_info_tmp.brick_tmp),
                                                 0) == false) &&
             (is_left_margin_next_step_x_collide(&(game_info_tmp.brick_tmp),
                                                 +2) == false)) {
    game_info_tmp.brick_x_pos += 2;
    copy_brick(&(game_info_tmp.brick_tmp), &(game_info_tmp.brick_upd));
    fill_matrix_zero(&(game_info_tmp.brick_tmp), FIELD_BRICK_SIZE,
                     FIELD_BRICK_SIZE);
  }

  return;
}

void rotate_shift_from_1_pos() {
  if ((is_another_pixel_next_step_xy_collide(&(game_info_tmp.brick_tmp), 0,
                                             0) == false) &&
      (is_down_margin_next_step_y_collide(&(game_info_tmp.brick_tmp), 0) ==
       false) &&
      (is_left_margin_next_step_x_collide(&(game_info_tmp.brick_tmp), 0) ==
       false)) {
    copy_brick(&(game_info_tmp.brick_tmp), &(game_info_tmp.brick_upd));
    fill_matrix_zero(&(game_info_tmp.brick_tmp), FIELD_BRICK_SIZE,
                     FIELD_BRICK_SIZE);
  } else if ((is_another_pixel_next_step_xy_collide(&(game_info_tmp.brick_tmp),
                                                    +1, 0) == false) &&
             (is_down_margin_next_step_y_collide(&(game_info_tmp.brick_tmp),
                                                 0) == false) &&
             (is_left_margin_next_step_x_collide(&(game_info_tmp.brick_tmp),
                                                 +1) == false)) {
    game_info_tmp.brick_x_pos += 1;
    copy_brick(&(game_info_tmp.brick_tmp), &(game_info_tmp.brick_upd));
    fill_matrix_zero(&(game_info_tmp.brick_tmp), FIELD_BRICK_SIZE,
                     FIELD_BRICK_SIZE);
  }

  return;
}

void rotate_shift_from_9_pos() {
  if ((is_another_pixel_next_step_xy_collide(&(game_info_tmp.brick_tmp), 0,
                                             0) == false) &&
      (is_down_margin_next_step_y_collide(&(game_info_tmp.brick_tmp), 0) ==
       false) &&
      (is_right_margin_next_step_x_collide(&(game_info_tmp.brick_tmp), 0) ==
       false)) {
    copy_brick(&(game_info_tmp.brick_tmp), &(game_info_tmp.brick_upd));
    fill_matrix_zero(&(game_info_tmp.brick_tmp), FIELD_BRICK_SIZE,
                     FIELD_BRICK_SIZE);
  } else if ((is_another_pixel_next_step_xy_collide(&(game_info_tmp.brick_tmp),
                                                    -1, 0) == false) &&
             (is_down_margin_next_step_y_collide(&(game_info_tmp.brick_tmp),
                                                 0) == false) &&
             (is_right_margin_next_step_x_collide(&(game_info_tmp.brick_tmp),
                                                  -1) == false)) {
    game_info_tmp.brick_x_pos -= 1;
    copy_brick(&(game_info_tmp.brick_tmp), &(game_info_tmp.brick_upd));
    fill_matrix_zero(&(game_info_tmp.brick_tmp), FIELD_BRICK_SIZE,
                     FIELD_BRICK_SIZE);
  }

  return;
}

void rotate_shift_from_10_pos() {
  if ((is_another_pixel_next_step_xy_collide(&(game_info_tmp.brick_tmp), 0,
                                             0) == false) &&
      (is_down_margin_next_step_y_collide(&(game_info_tmp.brick_tmp), 0) ==
       false) &&
      (is_right_margin_next_step_x_collide(&(game_info_tmp.brick_tmp), 0) ==
       false)) {
    copy_brick(&(game_info_tmp.brick_tmp), &(game_info_tmp.brick_upd));
    fill_matrix_zero(&(game_info_tmp.brick_tmp), FIELD_BRICK_SIZE,
                     FIELD_BRICK_SIZE);
  } else if ((is_another_pixel_next_step_xy_collide(&(game_info_tmp.brick_tmp),
                                                    -1, 0) == false) &&
             (is_down_margin_next_step_y_collide(&(game_info_tmp.brick_tmp),
                                                 0) == false) &&
             (is_right_margin_next_step_x_collide(&(game_info_tmp.brick_tmp),
                                                  -1) == false)) {
    game_info_tmp.brick_x_pos -= 1;
    copy_brick(&(game_info_tmp.brick_tmp), &(game_info_tmp.brick_upd));
    fill_matrix_zero(&(game_info_tmp.brick_tmp), FIELD_BRICK_SIZE,
                     FIELD_BRICK_SIZE);
  } else if ((is_another_pixel_next_step_xy_collide(&(game_info_tmp.brick_tmp),
                                                    -2, 0) == false) &&
             (is_down_margin_next_step_y_collide(&(game_info_tmp.brick_tmp),
                                                 0) == false) &&
             (is_right_margin_next_step_x_collide(&(game_info_tmp.brick_tmp),
                                                  -2) == false)) {
    game_info_tmp.brick_x_pos -= 2;
    copy_brick(&(game_info_tmp.brick_tmp), &(game_info_tmp.brick_upd));
    fill_matrix_zero(&(game_info_tmp.brick_tmp), FIELD_BRICK_SIZE,
                     FIELD_BRICK_SIZE);
  }

  return;
}

// ##################
// UPDATE STATE
// ##################

GameInfo_t updateCurrentState() {
  if ((game_info.pause == 0) && (game_info_tmp.game_over == 0)) {
    copy_field_tmp_to_field_upd();
    insert_brick_upd_to_field_tmp(&(game_info_tmp.field_upd));
    copy_field_upd_to_field();

    if ((is_next_step_xy_out_of_range(0, +1) == true) ||
        (is_down_margin_next_step_y_collide(&(game_info_tmp.brick_upd), +1) ==
         true) ||
        (is_another_pixel_next_step_xy_collide(&(game_info_tmp.brick_upd), 0,
                                               +1) == true)) {
      insert_brick_upd_to_field_tmp(&(game_info_tmp.field_tmp));
      copy_next_to_brick_upd();
      generate_brick_start_pos();
      fill_matrix_zero(&(game_info_tmp.brick_tmp), FIELD_BRICK_SIZE,
                       FIELD_BRICK_SIZE);
      generate_next();
    }

    game_info_tmp.count_num_keys_before_shift_down += 1;
    if (game_info_tmp.count_num_keys_before_shift_down ==
        CYCLES_BEFORE_SHIFT_DOWN) {
      game_info_tmp.brick_y_pos += 1;
      game_info_tmp.count_num_keys_before_shift_down = 0;
    }

    int removed_lines_count = remove_filled_lines_field_tmp();
    calculate_score(removed_lines_count);
    increase_level_speed();

    if (is_up_margin_reached() == true) {
      game_info_tmp.game_over = 1;
      copy_field_upd_to_field();
    }
  }

  return game_info;
}

void copy_field_tmp_to_field_upd() {
  if (game_info_tmp.field_upd != NULL && game_info_tmp.field_tmp != NULL) {
    for (int i = 0; i < FIELD_TMP_ROWS_BACK; i++) {
      for (int j = 0; j < FIELD_TMP_COLS_BACK; j++) {
        game_info_tmp.field_upd[i][j] = game_info_tmp.field_tmp[i][j];
      }
    }
  }

  return;
}

void insert_brick_upd_to_field_tmp(int ***field_tmp) {
  if ((*field_tmp) != NULL && game_info_tmp.brick_upd != NULL) {
    for (int i = 0; i < FIELD_BRICK_SIZE; i++) {
      for (int j = 0; j < FIELD_BRICK_SIZE; j++) {
        if (game_info_tmp.brick_upd[i][j] == 1) {
          (*field_tmp)[game_info_tmp.brick_y_pos + i]
                      [game_info_tmp.brick_x_pos + j] =
                          game_info_tmp.brick_upd[i][j];
        }
      }
    }
  }

  return;
}

void copy_field_upd_to_field() {
  if (game_info.field != NULL && game_info_tmp.field_upd != NULL) {
    for (int i = 0; i < FIELD_ROWS_BACK; i++) {
      for (int j = 0; j < FIELD_COLS_BACK; j++) {
        game_info.field[i][j] = game_info_tmp.field_upd[i + 1][j + 2];
      }
    }
  }

  return;
}

int remove_filled_lines_field_tmp() {
  int removed_lines_count = 0;

  if (game_info_tmp.field_tmp != NULL) {
    for (int j = 21; j > 0; j--) {
      bool line_filled = true;
      for (int i = 2; i < 12; i++) {
        if (game_info_tmp.field_tmp[j][i] == 0) {
          line_filled = false;
          i = 12;
        }
      }

      if (line_filled == true) {
        removed_lines_count++;
        delete_filled_line_fill_zero_first_line_field_tmp_cur(j);
        j++;
      }
    }
  }

  return removed_lines_count;
}

void delete_filled_line_fill_zero_first_line_field_tmp_cur(int row) {
  if (game_info_tmp.field_tmp != NULL) {
    for (int j = row; j > 0; j--) {
      for (int i = 2; i < 12; i++) {
        game_info_tmp.field_tmp[j][i] = game_info_tmp.field_tmp[j - 1][i];
        game_info_tmp.field_tmp[1][i] = 0;
      }
    }
  }

  return;
}

void calculate_score(int removed_lines_count) {
  if (removed_lines_count == 1) {
    game_info.score += 100;
  } else if (removed_lines_count == 2) {
    game_info.score += 300;
  } else if (removed_lines_count == 3) {
    game_info.score += 700;
  } else if (removed_lines_count >= 4) {
    game_info.score += 1500;
  }

  return;
}

void increase_level_speed() {
  game_info.level = game_info.score / 600 + 1;
  if (game_info.level > 10) {
    game_info.level = 10;
  }
  game_info.speed = game_info.level;

  return;
}

bool is_up_margin_reached() {
  bool result = false;

  if (game_info_tmp.field_tmp != NULL) {
    for (int i = 2; i < 12; i++) {
      if (game_info_tmp.field_tmp[1][i] != 0) {
        result = true;
        i = 12;
      }
    }
  }

  return result;
}

void read_high_score_from_file() {
  game_info_tmp.file = fopen(FILE_SAVE_NAME_TETRIS, "r");
  if (game_info_tmp.file != NULL) {
    if (fscanf(game_info_tmp.file, "%d", &game_info.high_score) != 1) {
      game_info.high_score = 0;
    }
    fclose(game_info_tmp.file);
  } else {
    game_info.high_score = 0;
  }

  return;
}

void write_high_score_to_file() {
  if (game_info.score > game_info.high_score) {
    game_info_tmp.file = fopen(FILE_SAVE_NAME_TETRIS, "w");
    if (game_info_tmp.file != NULL) {
      fprintf(game_info_tmp.file, "%d", game_info.score);
      fclose(game_info_tmp.file);
    }
  }

  return;
}

// ##################
// DEBUG TOOLS FOR C
// ##################

// GameInfo_t *game_info_pointer_get() { return &game_info; }
// GameInfo_t_tmp *game_info_tmp_pointer_get() { return &game_info_tmp; }

// void userInput_diagnostic_info(UserAction_t action, bool hold) {
//   mvprintw(45, 3, "action key: %d", action);
//   mvprintw(46, 3, "hold key: %d", hold);
//   mvprintw(47, 3, "next brick (0-7): %d", game_info_tmp.next_type);
//   mvprintw(48, 3, "brick_x_pos): %d", game_info_tmp.brick_x_pos);
//   mvprintw(49, 3, "brick_y_pos): %d", game_info_tmp.brick_y_pos);

//   return;
// }
