#ifndef MYYEARSELECT_H
#define MYYEARSELECT_H

#include <QWidget>

namespace Ui {
class myyearselect;
}

class myyearselect : public QWidget
{
    Q_OBJECT

public:
    explicit myyearselect(QWidget *parent = nullptr);
    ~myyearselect();

private:
    Ui::myyearselect *ui;
};

#endif // MYYEARSELECT_H
