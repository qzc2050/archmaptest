#include "myyearselect.h"
#include "ui_myyearselect.h"

myyearselect::myyearselect(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::myyearselect)
{
    ui->setupUi(this);
}

myyearselect::~myyearselect()
{
    delete ui;
}
