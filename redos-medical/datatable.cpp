#include "datatable.h"
#include "ui_datatable.h"
#include <QSqlQuery>
#include <QSqlRecord>
#include <mymessagebox.h>
#include <QDebug>
#include <QFile>
#include "mainwindow.h"

DataTable::DataTable(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DataTable)
{
    ui->setupUi(this);
    ipstr = "192.168.2.44";

    m_state = 0;




}





DataTable::~DataTable()
{
    delete ui;
}





void DataTable::setsourceuploadfilename(const QString &filepath)
{
    sourceuploadfilename.clear();
    sourceuploadfilename.append(filepath);
    qDebug()<<sourceuploadfilename;
}

void DataTable::on_toolButton_setbase_clicked()
{
    QFile file(sourceuploadfilename);
    if(!file.exists())
    {
        myMessageBox x;
        x.setttileText("文件不存在");
        x.exec();
        return;
    }
    m_state=1;
    connectToSshHost();
}
void DataTable::on_toolButton_setDetecor_clicked()
{
    QFile file(sourceuploadfilename);
    if(!file.exists())
    {
        myMessageBox x;
        x.setttileText("文件不存在");
        x.exec();
        return;
    }
    m_state=0;
    connectToSshHost();
}
void DataTable::on_toolButton_cancel_clicked()
{
    this->reject();
}




void DataTable::downLoadFile()
{
    if(m_state==1)
    {
        const QSsh::SftpJobId uploadJob = m_channel->uploadFile(sourceuploadfilename, QStringLiteral("arcmapupdate"), QSsh::SftpOverwriteExisting);
        if (uploadJob == QSsh::SftpInvalidJob)
        {

            myMessageBox x;
            x.setttileText("同步失败");

            x.exec();
          qDebug("Error uploading local file ");

        }
    }

    else
    {
        const QSsh::SftpJobId uploadJob = m_channel->uploadFile(sourceuploadfilename,"Detector.csv", QSsh::SftpOverwriteExisting);
        if (uploadJob == QSsh::SftpInvalidJob)
        {

            myMessageBox x;
            x.setttileText("同步失败");

            x.exec();
          qDebug("Error uploading local file ");

        }
    }


}

void DataTable::onChannelError()
{
    myMessageBox x;
    x.setnohide();

    if(m_state==1)
        x.setttileText("更新失败");
    else
        x.setttileText("同步失败");

    x.exec();

    qDebug("onChannelError ");
    m_connection->disconnectFromHost();
    this->reject();
}

void DataTable::dataavlablestring(QSsh::SftpJobId job, const QString &error)
{
    qDebug()<<"dataavlablestring"<<"error";
}


void DataTable::onDownLoadfinished(QSsh::SftpJobId job, const QString &error)
{
    qDebug()<<job<<error;
    myMessageBox x;
    x.setnohide();
    if(m_state==1)
        x.setttileText("更新成功");

    else
    {

        x.setttileText("同步成功");

    }

    x.settext(error);
    x.exec();

    QObject *pparent = this->parent();
    if(pparent->objectName() == "MainWindow")
    {
         if(m_state==1)
         {
              ((MainWindow *)pparent)->setdebugtotexedit("更新成功"); // 更新界面数据，清空后可能归零
         }
         else
         {
             ((MainWindow *)pparent)->setdebugtotexedit("电离室坐标同步成功"); // 更新界面数据，清空后可能归零
         }
    }

    m_connection->disconnectFromHost();
    this->reject();


}

void DataTable::setipstr(const QString &ip)
{
    ipstr.clear();
    ipstr.append(ip);
}


void DataTable::handleConnected()
{

        m_channel = m_connection->createSftpChannel();

        if (m_channel) {
            connect(m_channel.data(), SIGNAL(initialized()),
                    SLOT(downLoadFile()));
            connect(m_channel.data(), SIGNAL(initializationFailed(QString)),
                    SLOT(onChannelError(QString)));
            connect(m_channel.data(), SIGNAL(finished(QSsh::SftpJobId, QString)),
                    SLOT(onDownLoadfinished(QSsh::SftpJobId, QString)));

            // 设置文件上传进度的回调
            QObject::connect(m_channel.data(), &QSsh::SftpChannel::dataAvailable,
                             [](QSsh::SftpJobId jobId, const QString &data) {
                // data参数包含了传输的数据，可以根据这个来计算进度
                qDebug() << "Data uploaded:" << data.size() << "bytes";
            });
            m_channel->initialize();
        } else {
            qDebug() << "SecureUploader: Error null channel";
        }

}

void DataTable::handleError(QSsh::SshError error)
{
     qWarning() << "Encountered SSH error: "
        << qPrintable(m_connection->errorString()) ;
    qWarning() << "Error:" << error;
    myMessageBox x;
    x.setttileText("连接失败");
    x.setnohide();
    x.exec();
    this->reject();
}

void DataTable:: handleDisconnected()
{
//    qDebug() << "Disconnected from host";
//    myMessageBox x;
//    x.setttileText("断开连接");
//    x.setnohide();
//    x.exec();
   // QCoreApplication::quit();
}
void DataTable:: dataavlable(const QString &message)
{
    qDebug() << "dataavlable"<<message;
    myMessageBox x;
    x.setttileText("dataavlable");
    x.setnohide();
    x.exec();
    this->reject();
   // QCoreApplication::quit();
}

void DataTable::connectToSshHost()
{
    QSsh::SshConnectionParameters params;
    params.host = ipstr;  // 替换为实际的 SSH 主机名
    params.userName = "root"; // 替换为实际的用户名
    params.password = "root"; // 替换为实际的密码
    params.port = 22;             // 替换为实际的 SSH 端口号
    params.timeout = 3;

    params.authenticationType = QSsh::SshConnectionParameters::AuthenticationTypePassword; //密码方式连接
    params.options |= QSsh::SshIgnoreDefaultProxy; // 升级连设备时不走系统代理

    if(m_connection)
    {
        m_connection->disconnectFromHost();
        delete m_connection;
        m_connection = nullptr;
    }

    m_connection = new QSsh::SshConnection(params);

    connect(m_connection, SIGNAL(connected()), SLOT(handleConnected()));
    connect(m_connection, SIGNAL(error(QSsh::SshError)), SLOT(handleError(QSsh::SshError)));
    connect(m_connection, SIGNAL(disconnected()), SLOT(handleDisconnected()));
    //dataAvailable//
    //connect(m_connection, SIGNAL( dataAvailable(const QString &message)), SLOT(handleDisconnected()));


    qDebug() << "Connecting to host:" << params.host;
    m_connection->connectToHost();
    //m_state = Connecting;
}



