#ifndef SNAKE_CONTROLLER_H
#define SNAKE_CONTROLLER_H

#include "./../../brick_game/tetris/tetris_backend.h"
#include "./snake_model.h"

namespace s21 {

typedef enum { Snake, Tetris } GameType_t;

class Snake_controller {
 public:
  explicit Snake_controller(Snake_model* model);
  ~Snake_controller(){};

  void controller_input_action(GameType_t game_type, UserAction_t user_action,
                               bool hold);
  GameInfo_t controller_output_gamefield(GameType_t game_type);

 private:
  Snake_model* model_;
  GameInfo_t game_info_;
};

}  // namespace s21

#endif
