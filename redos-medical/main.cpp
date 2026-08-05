

#include "mainwindow.h"

#include <QApplication>
#include <QNetworkProxy>


int main(int argc, char *argv[])
{
    // 工业设备直连局域网，忽略系统 HTTP/SOCKS 代理，否则 Modbus/SSH 连不上
    QNetworkProxy::setApplicationProxy(QNetworkProxy::NoProxy);

    QApplication a(argc, argv);
    //MyWidget w;
//    w.resize(400,400);
//    w.show();
    MainWindow w;
    w.show();
    return a.exec();
}

