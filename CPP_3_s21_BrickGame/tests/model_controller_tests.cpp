#include "./model_controller_tests.h"

TEST(Controller, Input_Output) {
  Snake_model snake_model;
  Snake_controller snake_controller(&snake_model);

  GameInfo_t game_info;
  UserAction_t action;
  bool hold = false;
  GameType_t game_type = Snake;

  game_type = Snake;
  action = Start;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);
  action = Terminate;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);

  EXPECT_EQ(game_info.field, nullptr);
  EXPECT_EQ(game_info.next, nullptr);

  game_type = Tetris;
  action = Start;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);
  action = Terminate;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);

  EXPECT_EQ(game_info.field, nullptr);
  EXPECT_EQ(game_info.next, nullptr);
}

TEST(Model_Input, Start) {
  Snake_model snake_model;
  Snake_controller snake_controller(&snake_model);

  GameInfo_t game_info;
  UserAction_t action;
  bool hold = false;
  GameType_t game_type = Snake;

  action = Start;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);

  EXPECT_EQ(game_info.field[16][4], 1);
  EXPECT_EQ(game_info.field[17][4], 1);
  EXPECT_EQ(game_info.field[18][4], 1);
  EXPECT_EQ(game_info.field[19][4], 1);

  action = Terminate;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);

  EXPECT_EQ(game_info.field, nullptr);
  EXPECT_EQ(game_info.next, nullptr);
}

TEST(Model_Input, Pause) {
  Snake_model snake_model;
  Snake_controller snake_controller(&snake_model);

  GameInfo_t game_info;
  UserAction_t action;
  bool hold = false;
  GameType_t game_type = Snake;

  action = Start;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);

  EXPECT_EQ(game_info.pause, 0);

  action = Pause;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);

  EXPECT_EQ(game_info.pause, 1);

  action = Pause;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);

  EXPECT_EQ(game_info.pause, 0);

  action = Terminate;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);

  EXPECT_EQ(game_info.field, nullptr);
  EXPECT_EQ(game_info.next, nullptr);
}

TEST(Model_Input, Left) {
  Snake_model snake_model;
  Snake_controller snake_controller(&snake_model);

  GameInfo_t game_info;
  UserAction_t action;
  bool hold = false;
  GameType_t game_type = Snake;

  action = Start;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);

  action = Left;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);

  EXPECT_EQ(game_info.field[16][3], 1);
  EXPECT_EQ(game_info.field[16][4], 1);
  EXPECT_EQ(game_info.field[17][4], 1);
  EXPECT_EQ(game_info.field[18][4], 1);

  action = Terminate;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);

  EXPECT_EQ(game_info.field, nullptr);
  EXPECT_EQ(game_info.next, nullptr);
}

TEST(Model_Input, Right) {
  Snake_model snake_model;
  Snake_controller snake_controller(&snake_model);

  GameInfo_t game_info;
  UserAction_t action;
  bool hold = false;
  GameType_t game_type = Snake;

  action = Start;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);

  action = Right;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);

  EXPECT_EQ(game_info.field[16][5], 1);
  EXPECT_EQ(game_info.field[16][4], 1);
  EXPECT_EQ(game_info.field[17][4], 1);
  EXPECT_EQ(game_info.field[18][4], 1);

  action = Terminate;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);

  EXPECT_EQ(game_info.field, nullptr);
  EXPECT_EQ(game_info.next, nullptr);
}

TEST(Model_Input, Up) {
  Snake_model snake_model;
  Snake_controller snake_controller(&snake_model);
  GameInfo_t game_info;
  UserAction_t action;
  bool hold = false;
  GameType_t game_type = Snake;

  action = Start;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);

  action = Left;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  action = Up;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);

  EXPECT_EQ(game_info.field[15][3], 1);
  EXPECT_EQ(game_info.field[16][3], 1);
  EXPECT_EQ(game_info.field[16][4], 1);
  EXPECT_EQ(game_info.field[17][4], 1);

  action = Terminate;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);
  EXPECT_EQ(game_info.field, nullptr);
  EXPECT_EQ(game_info.next, nullptr);
}

TEST(Model_Input, Down) {
  Snake_model snake_model;
  Snake_controller snake_controller(&snake_model);
  GameInfo_t game_info;
  UserAction_t action;
  bool hold = false;
  GameType_t game_type = Snake;

  action = Start;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);

  action = Left;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  action = Down;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);

  EXPECT_EQ(game_info.field[17][3], 1);
  EXPECT_EQ(game_info.field[16][3], 1);
  EXPECT_EQ(game_info.field[16][4], 1);
  EXPECT_EQ(game_info.field[17][4], 1);

  action = Terminate;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);
  EXPECT_EQ(game_info.field, nullptr);
  EXPECT_EQ(game_info.next, nullptr);
}

TEST(Model_Input, Action) {
  Snake_model snake_model;
  Snake_controller snake_controller(&snake_model);

  GameInfo_t game_info;
  UserAction_t action;
  bool hold = false;
  GameType_t game_type = Snake;

  action = Start;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);

  action = Action;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);
  game_info = snake_controller.controller_output_gamefield(game_type);

  EXPECT_EQ(game_info.field[15][4], 1);
  EXPECT_EQ(game_info.field[16][4], 1);
  EXPECT_EQ(game_info.field[17][4], 1);
  EXPECT_EQ(game_info.field[18][4], 1);

  action = Terminate;
  snake_controller.controller_input_action(game_type, action, hold);
  game_info = snake_controller.controller_output_gamefield(game_type);

  EXPECT_EQ(game_info.field, nullptr);
  EXPECT_EQ(game_info.next, nullptr);
}

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}