#include "myselectyear.h"


myselectyear::myselectyear(QWidget *parent)
    : QWidget(parent),
      layout(new QGridLayout(this))
{
    // 创建按钮
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 3; ++j) {
            QPushButton *button = new QPushButton(this);
            layout->addWidget(button, i, j);

            // 存储按钮引用以便以后修改其文本
            buttons.append(button);

            // 创建动画
            QPropertyAnimation *animation = new QPropertyAnimation(button, "geometry");
            animation->setDuration(500);
            QRect startRect(150, 150, 0, 0);
            QRect endRect(j * 100 + 50, i * 40 + 50, 80, 30);
            animation->setStartValue(startRect);
            animation->setEndValue(endRect);
            animations.append(animation);
        }
    }
    startAnimations(2023);
}

void myselectyear::startAnimations(int startYear)
{
    // 修改按钮的文本
    for (int i = 0; i < buttons.size(); ++i) {
        buttons[i]->setText(QString::number(startYear + i));
    }

    // 启动所有动画
    for (QPropertyAnimation *animation : animations) {
        animation->start();
    }
}
