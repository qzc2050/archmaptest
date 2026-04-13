#ifndef MYMESSAGEBOX_H
#define MYMESSAGEBOX_H

#include <QDialog>

namespace Ui {
class myMessageBox;
}

class myMessageBox : public QDialog
{
    Q_OBJECT

public:
    explicit myMessageBox(QWidget *parent = nullptr);
    ~myMessageBox();
    void setttileText(QString text);
    void settext(QString text);
    void setyeshide();
    void setnohide();

    void setaling(int mode);

    void settextsize(int height);

private slots:
    void on_pushButton_NO_clicked();


    void on_pushButton_yes_clicked();

    void on_toolButton_close_clicked();

private:
    Ui::myMessageBox *ui;
};

#endif // MYMESSAGEBOX_H
