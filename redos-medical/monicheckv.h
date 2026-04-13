#ifndef MONICHECKV_H
#define MONICHECKV_H

#include <QWidget>

namespace Ui {
class monicheckv;
}

class monicheckv : public QWidget
{
    Q_OBJECT

public:
    explicit monicheckv(QWidget *parent = nullptr);
    ~monicheckv();

private:
    Ui::monicheckv *ui;
};

#endif // MONICHECKV_H
