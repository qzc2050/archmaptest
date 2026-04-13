#ifndef MYSELECTYEAR_H
#define MYSELECTYEAR_H


#include <QWidget>
#include <QGridLayout>
#include <QPushButton>
#include <QPropertyAnimation>



class myselectyear : public QWidget
{
    Q_OBJECT

public:
    myselectyear(QWidget *parent = nullptr);
    void startAnimations(int startYear);

private:
    // 声明按钮列表和动画列表
    QList<QPushButton *> buttons;
    QGridLayout *layout;
    QList<QPropertyAnimation *> animations;
};




#endif // MYSELECTYEAR_H
