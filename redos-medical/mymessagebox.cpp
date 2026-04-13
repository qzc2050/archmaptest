#include "mymessagebox.h"
#include "ui_mymessagebox.h"

myMessageBox::myMessageBox(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::myMessageBox)
{
    ui->setupUi(this);
    setWindowFlags(Qt::FramelessWindowHint);
    //this->setWindowFlag(Qt::WindowNoState);
}
void myMessageBox::setttileText(QString text)
{
    ui->label->setText(text);
}
void myMessageBox::settext(QString text)
{
    ui->label_text->setText(text);
}

void myMessageBox::setyeshide()
{
    ui->pushButton_yes->hide();
}

void myMessageBox::setnohide()
{
    ui->pushButton_NO->hide();
}


void myMessageBox::settextsize(int height)
{
   ui->label_text->setGeometry(ui->label_text->x(),ui->label_text->y(),ui->label_text->width(),height);
}

void myMessageBox::setaling(int mode)
{
    if(mode==1)
    {
        ui->label_text->setAlignment(Qt::AlignLeft);
    }

}


myMessageBox::~myMessageBox()
{
    delete ui;
}

void myMessageBox::on_pushButton_NO_clicked()
{
    this->reject();
}

void myMessageBox::on_pushButton_yes_clicked()
{
    this->accept();
}

void myMessageBox::on_toolButton_close_clicked()
{
    this->reject();
}
