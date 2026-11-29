#ifndef SNAKE_FRONTEND_H
#define SNAKE_FRONTEND_H

#include <QDebug>
#include <QKeyEvent>
#include <QMainWindow>
#include <QPainter>
#include <QString>

#include "./../../brick_game/snake/snake_controller.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class Snake_frontend;
}
QT_END_NAMESPACE

namespace s21 {

class Snake_frontend : public QMainWindow {
  Q_OBJECT

 public:
  Snake_frontend(QWidget *parent = nullptr,
                 Snake_controller *snake_controller = nullptr);
  ~Snake_frontend();

 protected:
  void paintEvent(QPaintEvent *event) override;
  void keyPressEvent(QKeyEvent *event) override;
  void timerEvent(QTimerEvent *event) override;

 private slots:
  void on_radioButton_snake_clicked();
  void on_radioButton_tetris_clicked();
  void on_pushButton_start_clicked();
  void on_pushButton_pause_clicked();
  void on_pushButton_terminate_clicked();

 private:
  Ui::Snake_frontend *ui;

  const int INIT_TIMEOUT_SNAKE = 40;  // milliseconds
  const int SNAKE_SPEED_FACTOR = 2;
  const int INIT_TIMEOUT_TETRIS = 170;  // milliseconds
  const int TETRIS_SPEED_FACTOR = 15;

  const int GAME_FIELD_COLS = 10;  // [0 <-game field-> 9]
  const int GAME_FIELD_ROWS = 20;  // [0 <-game field-> 19]

  const int NEXT_BRICK_SIZE = 4;

  const int X_OFFSET = 20;
  const int Y_OFFSET = 20;
  const int PIXEL_SIZE = 40;

  void init_ui();
  void init_variables();
  void clear_ui_statistics_frame();
  void set_new_timer(GameType_t game_type, int speed);

  Snake_controller *snake_controller_;
  GameInfo_t game_info_;
  UserAction_t action_;
  bool hold_;
  GameType_t game_type_;
  int timer_id_;
};

}  // namespace s21

#endif
