/********************************************************************************
** Form generated from reading UI file 'snake_frontend.ui'
**
** Created by: Qt User Interface Compiler version 6.2.4
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SNAKE_FRONTEND_H
#define UI_SNAKE_FRONTEND_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Snake_frontend {
 public:
  QWidget *centralwidget;
  QWidget *layoutWidget;
  QVBoxLayout *verticalLayout_3;
  QVBoxLayout *verticalLayout_2;
  QLabel *label;
  QRadioButton *radioButton_snake;
  QRadioButton *radioButton_tetris;
  QPushButton *pushButton_start;
  QPushButton *pushButton_pause;
  QPushButton *pushButton_terminate;
  QSpacerItem *verticalSpacer;
  QVBoxLayout *verticalLayout;
  QLabel *label_7;
  QHBoxLayout *horizontalLayout_5;
  QLabel *label_2;
  QLabel *label_score;
  QHBoxLayout *horizontalLayout_4;
  QLabel *label_3;
  QLabel *label_high_score;
  QHBoxLayout *horizontalLayout_3;
  QLabel *label_4;
  QLabel *label_level;
  QHBoxLayout *horizontalLayout;
  QLabel *label_5;
  QLabel *label_speed;
  QHBoxLayout *horizontalLayout_2;
  QLabel *label_6;
  QLabel *label_pause;
  QLabel *label_next_brick;
  QStatusBar *statusbar;
  QMenuBar *menuBar;

  void setupUi(QMainWindow *Snake_frontend) {
    if (Snake_frontend->objectName().isEmpty())
      Snake_frontend->setObjectName(QString::fromUtf8("Snake_frontend"));
    Snake_frontend->resize(630, 840);
    QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    sizePolicy.setHorizontalStretch(0);
    sizePolicy.setVerticalStretch(0);
    sizePolicy.setHeightForWidth(
        Snake_frontend->sizePolicy().hasHeightForWidth());
    Snake_frontend->setSizePolicy(sizePolicy);
    Snake_frontend->setMaximumSize(QSize(630, 840));
    centralwidget = new QWidget(Snake_frontend);
    centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
    layoutWidget = new QWidget(centralwidget);
    layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
    layoutWidget->setGeometry(QRect(440, 20, 171, 381));
    verticalLayout_3 = new QVBoxLayout(layoutWidget);
    verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
    verticalLayout_3->setContentsMargins(0, 0, 0, 0);
    verticalLayout_2 = new QVBoxLayout();
    verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
    label = new QLabel(layoutWidget);
    label->setObjectName(QString::fromUtf8("label"));
    QFont font;
    font.setBold(true);
    label->setFont(font);
    label->setAlignment(Qt::AlignCenter);

    verticalLayout_2->addWidget(label);

    radioButton_snake = new QRadioButton(layoutWidget);
    radioButton_snake->setObjectName(QString::fromUtf8("radioButton_snake"));
    radioButton_snake->setFocusPolicy(Qt::NoFocus);

    verticalLayout_2->addWidget(radioButton_snake);

    radioButton_tetris = new QRadioButton(layoutWidget);
    radioButton_tetris->setObjectName(QString::fromUtf8("radioButton_tetris"));
    radioButton_tetris->setFocusPolicy(Qt::NoFocus);

    verticalLayout_2->addWidget(radioButton_tetris);

    pushButton_start = new QPushButton(layoutWidget);
    pushButton_start->setObjectName(QString::fromUtf8("pushButton_start"));
    pushButton_start->setEnabled(true);
    pushButton_start->setFocusPolicy(Qt::NoFocus);

    verticalLayout_2->addWidget(pushButton_start);

    pushButton_pause = new QPushButton(layoutWidget);
    pushButton_pause->setObjectName(QString::fromUtf8("pushButton_pause"));
    pushButton_pause->setFocusPolicy(Qt::NoFocus);

    verticalLayout_2->addWidget(pushButton_pause);

    pushButton_terminate = new QPushButton(layoutWidget);
    pushButton_terminate->setObjectName(
        QString::fromUtf8("pushButton_terminate"));
    pushButton_terminate->setFocusPolicy(Qt::NoFocus);

    verticalLayout_2->addWidget(pushButton_terminate);

    verticalLayout_3->addLayout(verticalLayout_2);

    verticalSpacer =
        new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

    verticalLayout_3->addItem(verticalSpacer);

    verticalLayout = new QVBoxLayout();
    verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
    label_7 = new QLabel(layoutWidget);
    label_7->setObjectName(QString::fromUtf8("label_7"));
    label_7->setFont(font);
    label_7->setAlignment(Qt::AlignCenter);

    verticalLayout->addWidget(label_7);

    horizontalLayout_5 = new QHBoxLayout();
    horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
    label_2 = new QLabel(layoutWidget);
    label_2->setObjectName(QString::fromUtf8("label_2"));

    horizontalLayout_5->addWidget(label_2);

    label_score = new QLabel(layoutWidget);
    label_score->setObjectName(QString::fromUtf8("label_score"));

    horizontalLayout_5->addWidget(label_score);

    verticalLayout->addLayout(horizontalLayout_5);

    horizontalLayout_4 = new QHBoxLayout();
    horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
    label_3 = new QLabel(layoutWidget);
    label_3->setObjectName(QString::fromUtf8("label_3"));

    horizontalLayout_4->addWidget(label_3);

    label_high_score = new QLabel(layoutWidget);
    label_high_score->setObjectName(QString::fromUtf8("label_high_score"));

    horizontalLayout_4->addWidget(label_high_score);

    verticalLayout->addLayout(horizontalLayout_4);

    horizontalLayout_3 = new QHBoxLayout();
    horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
    label_4 = new QLabel(layoutWidget);
    label_4->setObjectName(QString::fromUtf8("label_4"));

    horizontalLayout_3->addWidget(label_4);

    label_level = new QLabel(layoutWidget);
    label_level->setObjectName(QString::fromUtf8("label_level"));

    horizontalLayout_3->addWidget(label_level);

    verticalLayout->addLayout(horizontalLayout_3);

    horizontalLayout = new QHBoxLayout();
    horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
    label_5 = new QLabel(layoutWidget);
    label_5->setObjectName(QString::fromUtf8("label_5"));

    horizontalLayout->addWidget(label_5);

    label_speed = new QLabel(layoutWidget);
    label_speed->setObjectName(QString::fromUtf8("label_speed"));

    horizontalLayout->addWidget(label_speed);

    verticalLayout->addLayout(horizontalLayout);

    horizontalLayout_2 = new QHBoxLayout();
    horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
    label_6 = new QLabel(layoutWidget);
    label_6->setObjectName(QString::fromUtf8("label_6"));

    horizontalLayout_2->addWidget(label_6);

    label_pause = new QLabel(layoutWidget);
    label_pause->setObjectName(QString::fromUtf8("label_pause"));

    horizontalLayout_2->addWidget(label_pause);

    verticalLayout->addLayout(horizontalLayout_2);

    verticalLayout_3->addLayout(verticalLayout);

    label_next_brick = new QLabel(centralwidget);
    label_next_brick->setObjectName(QString::fromUtf8("label_next_brick"));
    label_next_brick->setGeometry(QRect(440, 430, 169, 17));
    label_next_brick->setFont(font);
    label_next_brick->setAlignment(Qt::AlignCenter);
    Snake_frontend->setCentralWidget(centralwidget);
    statusbar = new QStatusBar(Snake_frontend);
    statusbar->setObjectName(QString::fromUtf8("statusbar"));
    Snake_frontend->setStatusBar(statusbar);
    menuBar = new QMenuBar(Snake_frontend);
    menuBar->setObjectName(QString::fromUtf8("menuBar"));
    menuBar->setGeometry(QRect(0, 0, 630, 22));
    Snake_frontend->setMenuBar(menuBar);

    retranslateUi(Snake_frontend);

    QMetaObject::connectSlotsByName(Snake_frontend);
  }  // setupUi

  void retranslateUi(QMainWindow *Snake_frontend) {
    Snake_frontend->setWindowTitle(QCoreApplication::translate(
        "Snake_frontend", "Snake_frontend", nullptr));
    label->setText(
        QCoreApplication::translate("Snake_frontend", "Choose game:", nullptr));
    radioButton_snake->setText(
        QCoreApplication::translate("Snake_frontend", "Snake", nullptr));
    radioButton_tetris->setText(
        QCoreApplication::translate("Snake_frontend", "Tetris", nullptr));
    pushButton_start->setText(
        QCoreApplication::translate("Snake_frontend", "Start", nullptr));
    pushButton_pause->setText(
        QCoreApplication::translate("Snake_frontend", "Pause", nullptr));
    pushButton_terminate->setText(
        QCoreApplication::translate("Snake_frontend", "Terminate", nullptr));
    label_7->setText(
        QCoreApplication::translate("Snake_frontend", "Statistics:", nullptr));
    label_2->setText(
        QCoreApplication::translate("Snake_frontend", "Score:", nullptr));
    label_score->setText(
        QCoreApplication::translate("Snake_frontend", "0", nullptr));
    label_3->setText(
        QCoreApplication::translate("Snake_frontend", "High score:", nullptr));
    label_high_score->setText(
        QCoreApplication::translate("Snake_frontend", "0", nullptr));
    label_4->setText(
        QCoreApplication::translate("Snake_frontend", "Level:", nullptr));
    label_level->setText(
        QCoreApplication::translate("Snake_frontend", "1", nullptr));
    label_5->setText(
        QCoreApplication::translate("Snake_frontend", "Speed:", nullptr));
    label_speed->setText(
        QCoreApplication::translate("Snake_frontend", "1", nullptr));
    label_6->setText(
        QCoreApplication::translate("Snake_frontend", "Pause:", nullptr));
    label_pause->setText(
        QCoreApplication::translate("Snake_frontend", "0", nullptr));
    label_next_brick->setText(
        QCoreApplication::translate("Snake_frontend", "Next Brick:", nullptr));
  }  // retranslateUi
};

namespace Ui {
class Snake_frontend : public Ui_Snake_frontend {};
}  // namespace Ui

QT_END_NAMESPACE

#endif  // UI_SNAKE_FRONTEND_H
