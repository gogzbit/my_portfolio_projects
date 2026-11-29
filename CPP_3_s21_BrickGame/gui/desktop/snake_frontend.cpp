#include "./snake_frontend.h"

#include "./ui_snake_frontend.h"

namespace s21 {

Snake_frontend::Snake_frontend(QWidget *parent,
                               Snake_controller *snake_controller)
    : QMainWindow(parent),
      ui(new Ui::Snake_frontend),
      snake_controller_(snake_controller) {
  ui->setupUi(this);

  init_ui();
  init_variables();
  clear_ui_statistics_frame();
}

Snake_frontend::~Snake_frontend() { delete ui; }

void Snake_frontend::init_ui() {
  this->setFixedSize(QSize(630, 840));
  ui->radioButton_snake->setChecked(true);
  ui->label_next_brick->setVisible(false);
}

void Snake_frontend::init_variables() {
  game_info_.field = nullptr;
  game_info_.next = nullptr;
  game_info_.score = 0;
  game_info_.high_score = 0;
  game_info_.level = 0;
  game_info_.speed = 0;
  game_info_.pause = 0;

  action_ = Terminate;
  hold_ = false;

  if (ui->radioButton_snake->isChecked() == true) {
    game_type_ = Snake;
  } else if (ui->radioButton_tetris->isChecked() == true) {
    game_type_ = Tetris;
  }

  timer_id_ = 0;
}

void Snake_frontend::clear_ui_statistics_frame() {
  ui->label_score->setText("");
  ui->label_high_score->setText("");
  ui->label_level->setText("");
  ui->label_speed->setText("");
  ui->label_pause->setText("");
}

void Snake_frontend::on_radioButton_snake_clicked() {
  game_type_ = Snake;
  ui->label_next_brick->setVisible(false);
}

void Snake_frontend::on_radioButton_tetris_clicked() {
  game_type_ = Tetris;
  ui->label_next_brick->setVisible(true);
}

void Snake_frontend::on_pushButton_start_clicked() {
  if (ui->pushButton_start->isEnabled() == true) {
    action_ = Start;
    hold_ = false;
    set_new_timer(game_type_, 1);
    snake_controller_->controller_input_action(game_type_, action_, hold_);

    ui->radioButton_snake->setEnabled(false);
    ui->radioButton_tetris->setEnabled(false);
    ui->pushButton_start->setEnabled(false);
  }
}

void Snake_frontend::set_new_timer(GameType_t game_type, int speed) {
  if (game_type == Snake) {
    timer_id_ = startTimer(INIT_TIMEOUT_SNAKE - speed * SNAKE_SPEED_FACTOR);
  } else if (game_type == Tetris) {
    timer_id_ = startTimer(INIT_TIMEOUT_TETRIS - speed * TETRIS_SPEED_FACTOR);
  }
}

void Snake_frontend::on_pushButton_pause_clicked() {
  action_ = Pause;
  hold_ = false;
  snake_controller_->controller_input_action(game_type_, action_, hold_);
}

void Snake_frontend::on_pushButton_terminate_clicked() {
  action_ = Terminate;
  hold_ = false;
  killTimer(timer_id_);

  snake_controller_->controller_input_action(game_type_, action_, hold_);
  game_info_ = snake_controller_->controller_output_gamefield(game_type_);

  ui->radioButton_snake->setEnabled(true);
  ui->radioButton_tetris->setEnabled(true);
  ui->pushButton_start->setEnabled(true);

  clear_ui_statistics_frame();
  init_variables();
}

void Snake_frontend::keyPressEvent(QKeyEvent *event) {
  switch (event->key()) {
    case Qt::Key_S:
      on_pushButton_start_clicked();
      break;
    case Qt::Key_P:
      on_pushButton_pause_clicked();
      break;
    case Qt::Key_T:
      on_pushButton_terminate_clicked();
      break;
    case Qt::Key_Left:
      action_ = Left;
      hold_ = false;
      snake_controller_->controller_input_action(game_type_, action_, hold_);
      break;
    case Qt::Key_Right:
      action_ = Right;
      hold_ = false;
      snake_controller_->controller_input_action(game_type_, action_, hold_);
      break;
    case Qt::Key_Up:
      action_ = Up;
      hold_ = false;
      snake_controller_->controller_input_action(game_type_, action_, hold_);
      break;
    case Qt::Key_Down:
      action_ = Down;
      hold_ = false;
      snake_controller_->controller_input_action(game_type_, action_, hold_);
      break;
    case Qt::Key_A:
      action_ = Action;
      hold_ = false;
      snake_controller_->controller_input_action(game_type_, action_, hold_);
      break;
    default:
      break;
  }
}

void Snake_frontend::timerEvent(QTimerEvent *event) {
  Q_UNUSED(event);

  killTimer(timer_id_);
  set_new_timer(game_type_, game_info_.speed);

  game_info_ = snake_controller_->controller_output_gamefield(game_type_);

  ui->label_score->setText(QString::number(game_info_.score));
  ui->label_high_score->setText(QString::number(game_info_.high_score));
  ui->label_level->setText(QString::number(game_info_.level));
  ui->label_speed->setText(QString::number(game_info_.speed));
  ui->label_pause->setText(QString::number(game_info_.pause));
  this->repaint();
  // this->update();
}

void Snake_frontend::paintEvent(QPaintEvent *event) {
  Q_UNUSED(event);
  QPainter painter(this);
  painter.setBrush(QBrush(Qt::lightGray, Qt::SolidPattern));

  for (int i = 0; i < GAME_FIELD_ROWS; i++) {
    for (int j = 0; j < GAME_FIELD_COLS; j++) {
      if (game_info_.field != nullptr && game_info_.field[i][j] == 1) {
        painter.setBrush(QBrush(Qt::blue, Qt::SolidPattern));
      } else if (game_info_.field != nullptr && game_info_.field[i][j] == 0) {
        painter.setBrush(QBrush(Qt::lightGray, Qt::SolidPattern));
      }
      painter.drawRect(X_OFFSET + j * PIXEL_SIZE, Y_OFFSET + i * PIXEL_SIZE,
                       PIXEL_SIZE, PIXEL_SIZE);
    }
  }

  if (game_type_ == Tetris) {
    for (int i = 0; i < NEXT_BRICK_SIZE; i++) {
      for (int j = 0; j < NEXT_BRICK_SIZE; j++) {
        if (game_info_.next != nullptr && game_info_.next[i][j] == 1) {
          painter.setBrush(QBrush(Qt::blue, Qt::SolidPattern));
        } else if (game_info_.next != nullptr && game_info_.next[i][j] == 0) {
          painter.setBrush(QBrush(Qt::lightGray, Qt::SolidPattern));
        }
        painter.drawRect(440 + j * PIXEL_SIZE, 460 + i * PIXEL_SIZE, PIXEL_SIZE,
                         PIXEL_SIZE);
      }
    }
  }

  update();
}

}  // namespace s21
