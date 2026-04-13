#include "monicheckv.h"
#include "ui_monicheckv.h"

monicheckv::monicheckv(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::monicheckv)
{
    ui->setupUi(this);
}

monicheckv::~monicheckv()
{
    delete ui;
}
