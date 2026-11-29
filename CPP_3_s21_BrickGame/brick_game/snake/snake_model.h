#ifndef SNAKE_MODEL_H
#define SNAKE_MODEL_H

#include <ctime>
#include <fstream>
#include <list>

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

namespace s21 {

typedef struct {
  int snake_pixel_x;
  int snake_pixel_y;
} snake_pixel_cord;

class Snake_model {
 public:
  Snake_model();
  ~Snake_model();

  void userInput(UserAction_t action, bool hold);
  GameInfo_t updateCurrentState();

 private:
  // ###################
  // #define // C-tetris
  // ###################

  const int GAME_FIELD_COLS = 10;  // [0 <-game field-> 9]
  const int GAME_FIELD_ROWS = 20;  // [0 <-game field-> 19]

  const int SNAKE_START_LENGTH = 4;
  const int SNAKE_HEAD_START_X_POS = 4;
  const int SNAKE_HEAD_START_Y_POS = 16;
  const int SNAKE_START_MOVEMENT_DIRECTION_X = 0;
  const int SNAKE_START_MOVEMENT_DIRECTION_Y = -1;

  const int ACCELERATION_RATIO = 10;

  const std::string FILE_SAVE_NAME_SNAKE = "./statistics_snake.txt";

  GameInfo_t game_info_;
  std::list<snake_pixel_cord> snake_pixels_;
  int snake_movement_direction_x_;
  int snake_movement_direction_y_;
  int apple_x_pos_;
  int apple_y_pos_;
  int snake_head_next_step_x_;
  int snake_head_next_step_y_;
  int count_for_acceleration_;
  bool flag_is_brick_generation_need_;
  bool flag_block_input_;
  bool flag_game_over_;

  // ###################
  // userInput
  // ###################

  void userInput_start();
  void userInput_pause();
  void userInput_terminate();
  void userInput_left();
  void userInput_right();
  void userInput_up();
  void userInput_down();
  void userInput_action();

  void init_game_structs();
  void create_game_field();
  void delete_game_field();
  void fill_game_field_zero();
  void create_snake();
  void delete_snake_pixels();

  // ###################
  // updateCurrentState
  // ###################

  void copy_snake_to_game_field();
  void generate_apple();
  void copy_apple_to_game_field();

  bool is_next_step_eat_apple();
  bool is_next_step_xy_out_of_field();
  bool is_next_step_itself_collide();
  bool is_snake_max_size();

  void duplicate_tail_brick();
  void calculate_score();
  void increase_level_speed();
  void snake_move_next_step();

  void read_high_score_from_file();
  void write_high_score_to_file();
};

}  // namespace s21

#endif
