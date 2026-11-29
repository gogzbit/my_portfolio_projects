#include "./snake_model.h"

namespace s21 {

Snake_model::Snake_model() {
  game_info_.field = nullptr;
  game_info_.next = nullptr;
  game_info_.score = 0;
  game_info_.high_score = 0;
  game_info_.level = 0;
  game_info_.speed = 0;
  game_info_.pause = 0;

  snake_movement_direction_x_ = 0;
  snake_movement_direction_y_ = 0;
  apple_x_pos_ = 0;
  apple_y_pos_ = 0;
  snake_head_next_step_x_ = 0;
  snake_head_next_step_y_ = 0;
  count_for_acceleration_ = 0;
  flag_is_brick_generation_need_ = false;
  flag_block_input_ = false;
  flag_game_over_ = false;
}

Snake_model::~Snake_model() { delete_game_field(); }

// ###################
// userInput
// ###################

void Snake_model::userInput(UserAction_t action, bool hold) {
  if (action == Start) {
    userInput_start();
  } else if (action == Pause) {
    userInput_pause();
  } else if (action == Terminate) {
    userInput_terminate();
  } else if (action == Left && game_info_.pause == 0) {
    userInput_left();
  } else if (action == Right && game_info_.pause == 0) {
    userInput_right();
  } else if (action == Up && game_info_.pause == 0) {
    userInput_up();
  } else if (action == Down && game_info_.pause == 0) {
    userInput_down();
  } else if (action == Action && game_info_.pause == 0) {
    userInput_action();
  }

  if (hold == true) {
  }
}

void Snake_model::userInput_start() {
  srand(std::time(nullptr));
  init_game_structs();
  create_game_field();
  fill_game_field_zero();
  create_snake();
}

void Snake_model::userInput_pause() {
  if (game_info_.pause == 0) {
    game_info_.pause = 1;
  } else {
    game_info_.pause = 0;
  }
}

void Snake_model::userInput_terminate() {
  delete_game_field();
  delete_snake_pixels();
  write_high_score_to_file();
}

void Snake_model::userInput_left() {
  if (snake_movement_direction_x_ == 0 && flag_block_input_ == false) {
    snake_movement_direction_x_ = -1;
    snake_movement_direction_y_ = 0;
    flag_block_input_ = true;
  }
}

void Snake_model::userInput_right() {
  if (snake_movement_direction_x_ == 0 && flag_block_input_ == false) {
    snake_movement_direction_x_ = +1;
    snake_movement_direction_y_ = 0;
    flag_block_input_ = true;
  }
}

void Snake_model::userInput_up() {
  if (snake_movement_direction_y_ == 0 && flag_block_input_ == false) {
    snake_movement_direction_x_ = 0;
    snake_movement_direction_y_ = -1;
    flag_block_input_ = true;
  }
}

void Snake_model::userInput_down() {
  if (snake_movement_direction_y_ == 0 && flag_block_input_ == false) {
    snake_movement_direction_x_ = 0;
    snake_movement_direction_y_ = +1;
    flag_block_input_ = true;
  }
}

void Snake_model::userInput_action() {
  count_for_acceleration_ = ACCELERATION_RATIO;
}

void Snake_model::init_game_structs() {
  game_info_.field = nullptr;
  game_info_.next = nullptr;
  game_info_.score = 0;
  read_high_score_from_file();
  game_info_.level = 1;
  game_info_.speed = 1;
  game_info_.pause = 0;

  snake_movement_direction_x_ = SNAKE_START_MOVEMENT_DIRECTION_X;
  snake_movement_direction_y_ = SNAKE_START_MOVEMENT_DIRECTION_Y;
  apple_x_pos_ = 0;
  apple_y_pos_ = 0;
  snake_head_next_step_x_ = 0;
  snake_head_next_step_y_ = 0;
  count_for_acceleration_ = 0;
  flag_is_brick_generation_need_ = true;
  flag_block_input_ = false;
  flag_game_over_ = false;
}

void Snake_model::create_game_field() {
  // if (game_info_.field == nullptr) {
  game_info_.field = new (std::nothrow) int* [GAME_FIELD_ROWS] { nullptr };
  if (game_info_.field != nullptr) {
    for (int i = 0; i < GAME_FIELD_ROWS; i++) {
      game_info_.field[i] = new (std::nothrow) int[GAME_FIELD_COLS]{};
      if (game_info_.field[i] == nullptr) {
        i = GAME_FIELD_ROWS;
        delete_game_field();
      }
    }
  }
  // }
}

void Snake_model::delete_game_field() {
  if (game_info_.field != nullptr) {
    for (int i = 0; i < GAME_FIELD_ROWS; i++) {
      if (game_info_.field[i] != nullptr) {
        delete[] game_info_.field[i];
        game_info_.field[i] = nullptr;
      }
    }
    delete[] game_info_.field;
    game_info_.field = nullptr;
  }
}

void Snake_model::fill_game_field_zero() {
  if (game_info_.field != nullptr) {
    for (int i = 0; i < GAME_FIELD_ROWS; i++) {
      for (int j = 0; j < GAME_FIELD_COLS; j++) {
        game_info_.field[i][j] = 0;
      }
    }
  }
}

void Snake_model::create_snake() {
  snake_pixel_cord pixel;

  for (int i = 0; i < SNAKE_START_LENGTH; i++) {
    pixel.snake_pixel_x = SNAKE_HEAD_START_X_POS;
    pixel.snake_pixel_y = SNAKE_HEAD_START_Y_POS + i;
    snake_pixels_.push_back(pixel);
  }
}

void Snake_model::delete_snake_pixels() {
  if (snake_pixels_.empty() == false) {
    snake_pixels_.clear();
  }
}

// ###################
// updateCurrentState
// ###################

GameInfo_t Snake_model::updateCurrentState() {
  if (game_info_.pause == 0 && flag_game_over_ == false) {
    fill_game_field_zero();
    copy_snake_to_game_field();
    generate_apple();
    copy_apple_to_game_field();

    if (count_for_acceleration_ == ACCELERATION_RATIO) {
      count_for_acceleration_ = 0;

      snake_head_next_step_x_ =
          snake_pixels_.front().snake_pixel_x + snake_movement_direction_x_;
      snake_head_next_step_y_ =
          snake_pixels_.front().snake_pixel_y + snake_movement_direction_y_;

      if (is_next_step_eat_apple() == true) {
        duplicate_tail_brick();
        flag_is_brick_generation_need_ = true;
        calculate_score();
        increase_level_speed();
      }

      if (is_next_step_xy_out_of_field() == true ||
          is_next_step_itself_collide() == true) {
        flag_game_over_ = true;
      } else {
        snake_move_next_step();
      }

      flag_block_input_ = false;
    }

    count_for_acceleration_ += 1;

    if (is_snake_max_size() == true) {
      flag_game_over_ = true;
      fill_game_field_zero();
      copy_snake_to_game_field();
    }
  }
  return game_info_;
}

void Snake_model::copy_snake_to_game_field() {
  if (game_info_.field != nullptr && snake_pixels_.empty() == false) {
    for (std::list<snake_pixel_cord>::iterator it = snake_pixels_.begin();
         it != snake_pixels_.end(); ++it) {
      game_info_.field[it->snake_pixel_y][it->snake_pixel_x] = 1;
    }
  }
}

void Snake_model::generate_apple() {
  if (flag_is_brick_generation_need_ == true && game_info_.field != nullptr &&
      snake_pixels_.empty() == false) {
    std::list<snake_pixel_cord> not_snake_pixels;
    snake_pixel_cord not_pixel;

    for (int i = 0; i < GAME_FIELD_ROWS; i++) {
      for (int j = 0; j < GAME_FIELD_COLS; j++) {
        if (game_info_.field[i][j] == 0) {
          not_pixel.snake_pixel_x = j;
          not_pixel.snake_pixel_y = i;
          not_snake_pixels.push_back(not_pixel);
        }
      }
    }

    int position = 1 + (std::rand()) % (not_snake_pixels.size());
    for (int i = 1; i < position; i++) {
      not_snake_pixels.pop_front();
    }

    apple_x_pos_ = not_snake_pixels.front().snake_pixel_x;
    apple_y_pos_ = not_snake_pixels.front().snake_pixel_y;

    not_snake_pixels.clear();
    flag_is_brick_generation_need_ = false;
  }
}

void Snake_model::copy_apple_to_game_field() {
  if (game_info_.field != nullptr) {
    game_info_.field[apple_y_pos_][apple_x_pos_] = 1;
  }
}

bool Snake_model::is_next_step_eat_apple() {
  bool result = false;
  if (snake_head_next_step_x_ == apple_x_pos_ &&
      snake_head_next_step_y_ == apple_y_pos_) {
    result = true;
  }
  return result;
}

bool Snake_model::is_next_step_xy_out_of_field() {
  bool result = false;
  if ((snake_head_next_step_x_ < 0 || snake_head_next_step_x_ > 9) ||
      (snake_head_next_step_y_ < 0 || 19 < snake_head_next_step_y_)) {
    result = true;
  }
  return result;
}

bool Snake_model::is_next_step_itself_collide() {
  bool result = false;
  if (snake_pixels_.empty() == false) {
    for (std::list<snake_pixel_cord>::iterator it = snake_pixels_.begin();
         it != snake_pixels_.end(); ++it) {
      if (snake_head_next_step_x_ == it->snake_pixel_x &&
          snake_head_next_step_y_ == it->snake_pixel_y) {
        result = true;
        it = --snake_pixels_.end();
      }
    }
  }
  return result;
}

bool Snake_model::is_snake_max_size() {
  bool result = false;
  if (snake_pixels_.empty() == false) {
    if (snake_pixels_.size() == 200) {
      result = true;
    }
  }
  return result;
}

void Snake_model::duplicate_tail_brick() {
  if (snake_pixels_.empty() == false) {
    snake_pixel_cord pixel;
    pixel.snake_pixel_x = snake_pixels_.back().snake_pixel_x;
    pixel.snake_pixel_y = snake_pixels_.back().snake_pixel_y;
    snake_pixels_.push_back(pixel);
  }
}

void Snake_model::calculate_score() { game_info_.score += 1; }

void Snake_model::increase_level_speed() {
  game_info_.level = game_info_.score / 5 + 1;
  if (game_info_.level > 10) {
    game_info_.level = 10;
  }
  game_info_.speed = game_info_.level;
}

void Snake_model::snake_move_next_step() {
  if (snake_pixels_.empty() == false) {
    snake_pixel_cord pixel;
    pixel.snake_pixel_x = snake_head_next_step_x_;
    pixel.snake_pixel_y = snake_head_next_step_y_;
    snake_pixels_.push_front(pixel);
    snake_pixels_.pop_back();
  }
}

void Snake_model::read_high_score_from_file() {
  std::ifstream file;
  file.open(FILE_SAVE_NAME_SNAKE, std::ios::in);
  if (file.is_open() == true) {
    file >> game_info_.high_score;
    file.close();
  } else {
    game_info_.high_score = 0;
  }
}

void Snake_model::write_high_score_to_file() {
  if (game_info_.score > game_info_.high_score) {
    std::ofstream file;
    file.open(FILE_SAVE_NAME_SNAKE, std::ios::out);
    if (file.is_open() == true) {
      file << game_info_.score;

      file.close();
    }
  }
}

}  // namespace s21
