#include <QApplication>

#include "./snake_frontend.h"

int main(int argc, char *argv[]) {
  QApplication a(argc, argv);
  s21::Snake_model snake_model;
  s21::Snake_controller snake_controller(&snake_model);
  s21::Snake_frontend snake_frontend(nullptr, &snake_controller);
  snake_frontend.show();
  return a.exec();
}
