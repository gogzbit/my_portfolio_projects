#include "./snake_controller.h"

namespace s21 {

Snake_controller::Snake_controller(Snake_model* model) : model_(model) {
  game_info_.field = nullptr;
  game_info_.next = nullptr;
  game_info_.score = 0;
  game_info_.high_score = 0;
  game_info_.level = 0;
  game_info_.speed = 0;
  game_info_.pause = 0;
}

void Snake_controller::controller_input_action(GameType_t game_type,
                                               UserAction_t action, bool hold) {
  if (game_type == Snake) {
    model_->userInput(action, hold);
  } else if (game_type == Tetris) {
    ::userInput(action, hold);
  }
}

GameInfo_t Snake_controller::controller_output_gamefield(GameType_t game_type) {
  if (game_type == Snake) {
    game_info_ = model_->updateCurrentState();
  } else if (game_type == Tetris) {
    game_info_ = updateCurrentState();
  }
  return game_info_;
}

}  // namespace s21
