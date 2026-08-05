#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QUrl>
#include <cstring>
#include <QFile>
#include <QDebug>
#include "mymessagebox.h"
//#include <libssh2.h>
//#include <libssh2_sftp.h>
#include <datatable.h>
#include <QDateTime>
//#include <libssh2.h>
//#include <libssh2_sftp.h>
uint16_t Gbendi[256];

CONFIG_TYPE_SETING GSeting;
uint16_t GReal[256];

float   Gjiaozhun[256];

static uint8_t up_num[48] = {27,8,147,151,22,16,26,25,17,18,
                             32,153,155,24,158,31,159,35,163,39,
                             167,175,40,169,51,46,171,178,52,179,
                             191,184,189,50,185,64,61,57,190,55,
                             62,183,187,59,182,60,49,176};





static uint8_t below_num[47] = {10,19,139,137,146,247,233,104,108,164,
                    156,224,4,135,216,68,199,193,73,202,
                    201,83,203,198,138,208,75,74,195,77,
                    79,207,212,205,90,89,85,84,196,206,
                    197,194,215,204,66,94,67};




static uint8_t left_num[47] ={144,76,87,81,210,80,218,213,150,214,225,
                              95,102,219,91,101,223,98,222,103,100,236,
                              109,111,231,97,230,239,220,115,226,229,112,
                              241,248,106,117,116,105,228,235,242,243,125,255,121,254};





static uint8_t right_num[47]={134,157,152,11,154,165,33,15,13,132,141,14,21,131,20,
                        133,136,1,5,130,7,2,143,140,142,3,6,12,148,30,23,28,
                        38,36,170,160,41,238,173,180,177,42,181,192,58,56,188};



static uint8_t energy_num[4][2] = {{99, 221}, {161, 34}, {244, 145}, {92, 88}};



static uint8_t disperse_num[8][6] = {{69,70,211,186,63,54},
                            {209,200,71,44,48,53},
                            {234,82,72,37,168,43},
                            {232,107,227,29,162,166},
                            {128,110,96,9,149,47},
                            {119,126,93,129,251,172},
                            {122,250,253,245,174,45},
                            {114,124,249,65,86,217}};


#include <QFile>
#include <QTextStream>
#include <QStringList>
#include <QDebug>

void readFile(const QString& filePath)
{
    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "无法打开文件:" << file.errorString();
        return;
    }

    QTextStream in(&file);
    QStringList headers;
    QList<QList<QString>> data;

    // 读取第一行作为表头
    if (!in.atEnd())
    {
        QString line = in.readLine();
        headers = line.split('\t');
    }

    // 逐行读取数据
    while (!in.atEnd())
    {
        QString line = in.readLine();
        QStringList values = line.split('\t');
        data.append(values);
    }

    // 输出表头
    qDebug() << "表头数据:";
    for (const QString& header : headers)
    {
        qDebug() << header;
    }

    // 输出数据
    qDebug() << "数据x:";
    int icout=0;
    int icoutfloat=0;
    for (const QList<QString>& row : data)
    {
        for (const QString& value : row)
        {
            qDebug() << "Value:" << value;

            QStringList dataList = value.split(",");
            int itongdao;
            int iidex;
            foreach (const QString& valuex, dataList)
            {
                // 在这里可以对每个值进行处理或操作

                qDebug() <<icoutfloat <<itongdao<<iidex<<valuex;
                if(icout>0)
                {
                    //第一个是index ，不用管

                    if(icoutfloat<48)
                    {
                        //up_num
                        itongdao  = up_num[47-icoutfloat];
                        Gjiaozhun[itongdao-1] = valuex.toFloat();

                    }
                    else if(icoutfloat<(48+47))
                    {
                        //below_num
                        itongdao  = below_num[icoutfloat-48];
                        Gjiaozhun[itongdao-1] = valuex.toFloat();
                    }
                    else if(icoutfloat<(48+47+47))
                    {
                        //left_num
                        iidex = 47-(icoutfloat-48-47);
                        itongdao  = left_num[iidex];
                        Gjiaozhun[itongdao-1] = valuex.toFloat();
                    }
                    else if(icoutfloat<(48+47+47+47))
                    {
                        //right_num
                        iidex = icoutfloat-48-47-47;
                        itongdao  = right_num[iidex];
                        Gjiaozhun[itongdao-1] = valuex.toFloat();
                    }
                    else if(icoutfloat<(48+47+47+47+8))
                    {
                        //能量通道没有加入到一致校准里面去
                        iidex = icoutfloat-48-47-47-47;
                        int ii = iidex/2;
                        int jj = iidex%2;
                        itongdao  = energy_num[ii][jj];
                        Gjiaozhun[itongdao-1] = 1;
                    }
                    else if(icoutfloat<(48+47+47+47+8+48))
                    {
                        //disperse_num
                        iidex = icoutfloat-48-47-47-47-8;
                        int ii = iidex/8;
                        int jj = iidex%6;
                        itongdao  = disperse_num[ii][jj];
                        Gjiaozhun[itongdao-1] = valuex.toFloat();
                        qDebug() << "xxxxxxxxxxxxxx"<<Gjiaozhun[itongdao-1];
                    }

                    icoutfloat++;
                }
                icout++;

            }
        }
    }

    file.close();
}




MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_autoReadInputTimer(new QTimer(this))
    , m_bootReadDone(false)
    , m_bootInputReadOk(false)
    , m_silentSystemStatusRead(false)
{
    ui->setupUi(this);
    isConnected = false;

    m_autoReadInputTimer->setInterval(1000);
    connect(m_autoReadInputTimer, &QTimer::timeout, this, &MainWindow::onAutoReadInputTimeout);

    modbusTcpClient  = new QModbusTcpClient(this);

    for(int i=0;i<256;i++)
    {
        Gjiaozhun[i] = 1.0;
    }
    sftphandlex = nullptr;

   // ppmyselectyear = new myselectyear(this);
    //ppmyselectyear->setGeometry(20,450,400,300);

    //initchart();

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::Modbusconnectdevice()
{


}


void MainWindow::ReadInputRegisters(int slaveAddress, int startAddress, int size)
{
    const int maxRegistersPerRequest = 125; // 每个请求的寄存器数量限制
    int remainingRegisters = size; // 剩余未读取的寄存器数量

    while (remainingRegisters > 0) {
        int registersToRead = qMin(remainingRegisters, maxRegistersPerRequest);

        QModbusDataUnit readUnit(QModbusDataUnit::InputRegisters, startAddress, registersToRead);

        // 发送读取请求
        if (auto *reply = modbusTcpClient->sendReadRequest(readUnit, slaveAddress)) {
            if (!reply->isFinished()) {
                connect(reply, &QModbusReply::finished, this, &MainWindow::ReadRequestFinished);
            } else {
                delete reply;
            }
        } else {

            ui->textEdit->append("读请求错误");
            qDebug() << "Failed to send read request.";
            break;
        }

        startAddress += registersToRead; // 更新起始地址
        remainingRegisters -= registersToRead; // 更新剩余寄存器数量
    }
}

//void MainWindow::ReadInputRegisters(int slaveAddress, int startAddress, int size)
//{
//    QModbusDataUnit readUnit(QModbusDataUnit::InputRegisters, startAddress, size);

//    if (auto *reply = modbusTcpClient->sendReadRequest(readUnit, slaveAddress))
//    {
//        if (!reply->isFinished())
//            connect(reply, &QModbusReply::finished, this, &MainWindow::ReadRequestFinished);
//        else
//            delete reply;
//    }
//    else
//    {
//        qDebug() << "Failed to send read request.";
//    }
//}



void MainWindow::WriteHoldingRegisters(int slaveAddress, int startAddress, const QVector<quint16>& values)
{
    const int maxRegisterCount = 120;
    int remainingRegisters = values.size();
    int currentAddress = startAddress;
    int currentIndex = 0;

    while (remainingRegisters > 0)
    {
        int registersToWrite = qMin(remainingRegisters, maxRegisterCount);
        QVector<quint16> dataToWrite = values.mid(currentIndex, registersToWrite);

        QModbusDataUnit writeUnit(QModbusDataUnit::HoldingRegisters, currentAddress, dataToWrite);

        if (auto *reply = modbusTcpClient->sendWriteRequest(writeUnit, slaveAddress))
        {
            if (!reply->isFinished())
                connect(reply, &QModbusReply::finished, this, &MainWindow::handleWriteRequestFinished);
            else
                delete reply;
        }
        else
        {
            qDebug() << "Failed to send write request.";
        }

        remainingRegisters -= registersToWrite;
        currentAddress += registersToWrite;
        currentIndex += registersToWrite;
    }
}

void MainWindow::handleWritecoilRequestFinished()
{
    // 写入请求完成的处理逻辑
    QModbusReply *reply = qobject_cast<QModbusReply *>(sender());
    if (reply)
    {
        if (reply->error() == QModbusDevice::NoError)
        {
            const QModbusDataUnit unit = reply->result();

            // 处理读取的寄存器数据
            QVector<quint16> registers = unit.values();
            int startaddrss = unit.startAddress();
            int isize = registers.size();
            if(startaddrss==1001)
            {
                //写校验成功
                if(registers.at(0)==0xff00)
                    ui->textEdit->append("设置旧协议成功");
                else
                    ui->textEdit->append("取消写旧协议成功");

                qDebug()<<registers;

            }
            else if(startaddrss==1003)
            {
                //写校验成功
                if(registers.at(0)==0xff00)
                    ui->textEdit->append("设置高压测试模式成功");
                else
                    ui->textEdit->append("取消高压测试模式成功");

                qDebug()<<registers;
            }
            else if(startaddrss==1000)
            {
                //写校验成功
                if(registers.at(0)==0xff00)
                    ui->textEdit->append("稍后重启");
                //else
                    //ui->textEdit->append("取消高压测试模式成功");

                qDebug()<<registers;
            }
            else if(startaddrss==1002)
            {
                //写校验成功
                if(registers.at(0)==0xff00)
                    ui->textEdit->append("设置归零成功");
                //else
                    //ui->textEdit->append("取消高压测试模式成功");

                qDebug()<<registers;
            }

        }
        else
        {
            ui->textEdit->append("写错误");
            ui->textEdit->append(reply->errorString());

            //qDebug() << "Write request error:" << reply->errorString();
        }

        reply->deleteLater();
    }
}


void MainWindow::handleWriteRequestFinished()
{
    // 写入请求完成的处理逻辑
    QModbusReply *reply = qobject_cast<QModbusReply *>(sender());
    if (reply)
    {
        if (reply->error() == QModbusDevice::NoError)
        {
            const QModbusDataUnit unit = reply->result();

            // 处理读取的寄存器数据
            QVector<quint16> registers = unit.values();
            int startaddrss = unit.startAddress();
            int isize = registers.size();
            if(startaddrss==2)
            {
                ui->textEdit->append("写入电离室厚度成功");
            }
            if(startaddrss==100)
            {
                ui->textEdit->append("写入有线ip成功");
            }
            else if(startaddrss==108)
            {
                ui->textEdit->append("写入wifi名成功");
            }
            else if(startaddrss==124)
            {
                ui->textEdit->append("写入wifi密码成功");
            }
            else if(startaddrss==520)
            {
                ui->textEdit->append("写入序列号成功");
            }
            else if(startaddrss>1000)
            {
                //写校验成功
                startaddrss = startaddrss-1000;
                if(startaddrss+isize == 512)
                {
                    myMessageBox x;
                    x.setttileText(tr("写入校准成功"));
                    x.setnohide();
                    x.exec();
                    qDebug() << "Write jiaoyan scuss:";
                }
            }

        }
        else
        {
            ui->textEdit->append("写错误");
            ui->textEdit->append(reply->errorString());
            qDebug() << "Write request error:" << reply->errorString();
        }

        reply->deleteLater();
    }
}
//if((istar+isize)==512)
//{
//    //读完

//}
void MainWindow::ReadholdingFinished()
{
    QModbusReply *reply = qobject_cast<QModbusReply *>(sender());
    if (!reply)
        return;

    if (reply->error() == QModbusDevice::NoError)
    {
        if (reply->isFinished())
        {
            const QModbusDataUnit unit = reply->result();

            // 处理读取的寄存器数据
            QVector<quint16> registers = unit.values();
            int startaddrss = unit.startAddress();
            int isize = registers.size();
            qDebug()<<startaddrss<<isize;

            if(startaddrss<100)
            {
                 if ((startaddrss == 2)&&(isize==2))
                 {

                     //qDebug()
                     int dlshd  = (registers[1]<<16)|(registers[0]);
                     float fdlshd = dlshd / 1000.0;
                     ui->lineEdit_dlshd->setText(QString::number(fdlshd,'f',2));
                     ui->textEdit->append(QString("电离室厚度:").append(QString::number(fdlshd,'f',2)));

                 }
            }
            else if(startaddrss<500)
			{
                if ((startaddrss == 100) && (isize < 9))
                {
                    //读取的是ip地址"192.168.2.1"这样的
                    QByteArray byteArray;
                    for (int i = 0; i < registers.size(); ++i)
                    {
                        char data1 = (registers[i] & 0xff00) >> 8;
                        byteArray.append(data1);
                        char data2 = registers[i] & 0xff;
                        byteArray.append(data2);
                    }

                    QString ip = QString::fromUtf8(byteArray);
                    ui->lineEdit_ipeth0->setText(ip);
                    ui->textEdit->append(QString("IP 地址:").append(ip));
                    qDebug() << "IP address:" << ip;
                }
                else if ((startaddrss == 108) && (isize < (16+1)))
                {
					//读取的是wifi名字
					QByteArray byteArray;
                    for (int i = 0; i < registers.size(); ++i)
                    {
						char data1 = (registers[i] & 0xff00) >> 8;
						byteArray.append(data1);
						char data2 = registers[i] & 0xff;
						byteArray.append(data2);
					}

					QString wifi = QString::fromUtf8(byteArray);
                    ui->lineEdit_wifiname->setText(wifi);
                    ui->textEdit->append(QString("wifi 名字:").append(wifi));

				}
                else if ((startaddrss == 124) && (isize < (16+1)))
				{
                    //读取的是wifi密码
                    QByteArray byteArray;
                    for (int i = 0; i < registers.size(); ++i)
                    {
						char data1 = (registers[i] & 0xff00) >> 8;
						byteArray.append(data1);
						char data2 = registers[i] & 0xff;
						byteArray.append(data2);
					}
                    //更新wifi密码
                    QString wifipwd = QString::fromUtf8(byteArray);
                    ui->lineEdit_wifipassword->setText(wifipwd);
                    qDebug() << "wifi password:" << wifipwd;
                    ui->textEdit->append(QString("wifi 密码:").append(wifipwd));

                }

            }
            else if(startaddrss<1000)
            {
                QByteArray byteArray;
                CONFIG_TYPE_ABOUT aboutConfig;
                int istr = startaddrss-500;

                char* aboutConfigChar = reinterpret_cast<char*>(&aboutConfig);

                for (int i = 0; i < registers.size(); ++i)
                {

                    aboutConfigChar[istr*2+i*2] = (registers[i]&0xff00)>>8;
                    aboutConfigChar[istr*2+i*2+1] = registers[i]&0xff;
                    qDebug() << aboutConfigChar[istr*2+i]<< aboutConfigChar[istr*2+i+1];

                }







                ui->textEdit->append(QString("获取关于信息成功"));


//                CONFIG_TYPE_ABOUT status2;
//                if (byteArray.size() == sizeof(CONFIG_TYPE_ABOUT))
//                {
//                    std::memcpy(&status2, byteArray.constData(), sizeof(CONFIG_TYPE_ABOUT));
//                }
                ui->lineEdit_ser->setText(QString(aboutConfig.productsernum));

                ui->lineEdit_type->setText(QString(aboutConfig.producttype));

                ui->lineEdit_productname->setText(QString(aboutConfig.productname));

                QString hardverStr = QString(aboutConfig.hardver).trimmed();
                while (hardverStr.length() < 8)
                    hardverStr.append(QStringLiteral("00"));
                hardverStr = hardverStr.left(8);
                ui->lineEdit_hardver_kongzhi->setText(hardverStr.mid(0, 2));
                ui->lineEdit_hardver_caiji->setText(hardverStr.mid(2, 2));
                ui->lineEdit_hardver_rouxing->setText(hardverStr.mid(4, 2));
                ui->lineEdit_hardver_gaoya->setText(hardverStr.mid(6, 2));
                ui->lineEdit_softver->setText(QString(aboutConfig.softver));

            }
            else if(startaddrss<2000)
            {
                //一致校准， 256个float
                //肯定是4的整数倍的字节,取float

                int startIndex = startaddrss - 1000;  // 起始索引
                int floatCount = isize / 2;  // 浮点数的数量

                QVector<float> floatValues;

                for (int i = 0; i < floatCount; i++)
                {
                    quint16 highWord = registers[2 * i];  // 高字
                    quint16 lowWord = registers[2 * i+1 ];  // 低字

                    // 将高位和低位组合成单个寄存器值
                    quint32 registerValue = (quint32(highWord) << 16) | lowWord;

                    // 将单个寄存器值转换为浮点数
                    float floatValue;
                    memcpy(&floatValue, &registerValue, sizeof(float));

                    floatValues.append(floatValue);
                    //qDebug()<<floatValue;
                    Gjiaozhun[i+startIndex/2] = floatValue;
                }

                if((startIndex+isize)==512)
                {

                    float datax[47+47];
                    float datay[48+47];


                    int ii=0;

                    for ( ii = 0; ii < 48; ++ii)
                    {
                        int index = up_num[48-ii-1]-1;//从最顶端开始
                        float datareal = Gjiaozhun[index];

                        datay[ii] = datareal;


                    }

                    for ( ii = 0; ii < 47; ++ii)
                    {
                        int index = below_num[ii]-1;//从中心点
                        float datareal = Gjiaozhun[index];

                        datay[ii+48] = datareal;


                    }


                    for ( ii = 0; ii < 47; ++ii)
                    {
                        int index = left_num[47-ii-1]-1;//从最左端
                        float datareal = Gjiaozhun[index];

                        datax[ii] = datareal;

                    }

                    for ( ii = 0; ii < 47; ++ii)
                    {
                        int index = right_num[ii]-1;//从中心
                        float datareal = Gjiaozhun[index];

                        datax[ii+47] = datareal;

                    }


                    seriesA->clear();
                    seriesB->clear();
                    for ( ii = 0; ii < 95; ++ii)
                    {
                        seriesA->append(ii, datay[ii]);

                    }

                    float maxbendi=0;
                    for ( ii = 0; ii < 94; ++ii)
                    {
                        if(datax[ii]>maxbendi)
                        {
                            maxbendi = datax[ii];
                        }
                        seriesB->append(ii, datax[ii]);

                    }
                     yAxis->setRange(0, maxbendi);
                }

            }
            // TODO: 进行你的处理逻辑，例如打印数据或更新UI

            delete reply;
        }
    }
    else
    {
        // 处理读取错误
        qDebug() << "Read request error:" << reply->errorString();

        delete reply;
    }
}


void MainWindow::ReadHoldingRegisters(int slaveAddress, int startAddress, int size)
{
    // 指定从站地址

    const int maxReadSize = 120; // 每次最大读取的寄存器数量

    int remainingSize = size; // 剩余待读取的寄存器数量

    while (remainingSize > 0) {
        int currentReadSize = qMin(maxReadSize, remainingSize); // 当前读取的寄存器数量

        QModbusDataUnit readUnit(QModbusDataUnit::HoldingRegisters, startAddress, currentReadSize);

        if (auto *reply = modbusTcpClient->sendReadRequest(readUnit, slaveAddress))
        {
            if (!reply->isFinished())
                connect(reply, &QModbusReply::finished, this, &MainWindow::ReadholdingFinished);
            else
                delete reply; // 请求已完成，手动释放 reply
        }
        else {
            ui->textEdit->append("读请求错误");
            qDebug() << "Failed to send read request.";
        }

        startAddress += currentReadSize; // 更新起始地址
        remainingSize -= currentReadSize; // 更新剩余寄存器数量
    }
}

QString toHexadecimal(const QByteArray &byteArray)
{
    QString str;
    for(int i = 0; i< byteArray.length(); i++){
        QString byteStr = QString::number(static_cast<uchar>(byteArray[i]), 16);
        if(byteStr.length() == 1) str += "0" + byteStr;
        else str += byteStr;
    }
    return str;
}
void MainWindow::ReadRequestFinished()
{
    QModbusReply *reply = qobject_cast<QModbusReply *>(sender());
    if (!reply)
        return;

    if (reply->error() == QModbusDevice::NoError)
    {

        QModbusDataUnit readResult = reply->result();
        QVector<quint16> values = readResult.values();
        int startaddrss = readResult.startAddress();
        qDebug()<<"ReadRequestFinished startAddress";

        if(startaddrss<1000)
        {
            if (!m_silentSystemStatusRead)
                ui->textEdit->append("获取状态成功");
            m_silentSystemStatusRead = false;

            if (!m_bootInputReadOk) {
                m_bootInputReadOk = true;
                m_bootReadDone = true;
                updateAutoReadInputTimer();
            }
            QByteArray byteArray;

            for (int i = 0; i < values.size(); ++i)
            {
                qDebug() << "Value at index" << i << ":" << QString("0x%1").arg(values[i], 0, 16);
                char data1 = (values[i]&0xff00)>>8;
                byteArray.append(data1);
                char data2 = values[i]&0xff;
                byteArray.append(data2);
                //byteArray.append(data1).append(data2);
            }





            qDebug()<<toHexadecimal(byteArray);


            PsystemStatus status2;
            if (byteArray.size() >= sizeof(PsystemStatus))
            {
                std::memcpy(&status2, byteArray.constData(), sizeof(PsystemStatus));
            }

            const int rowCount = ui->tableWidget->rowCount();
            const int dataSize = sizeof(status2) / sizeof(float); //每个变量占用四个字节
            float* fdata = reinterpret_cast<float*>(&status2); 
            //最后五个是int型 ,本底，chip0,chip1,chip2,chip3,从第四个开始是float型
            //从4到14 开始updaet tablewidget
            QTableWidgetItem* item;
//            for (int i = 0; i < 4; ++i)
//            {
//				//item = new QTableWidgetItem(QString::number(fdata[i+4]));float QString::number f
//                item = new QTableWidgetItem(QString::number(fdata[i+4],'f',1));


                
//				ui->tableWidget->setItem(0, i, item);
//			}
            float xjiaodu = status2.x+status2.cx;
            float yjiaodu = status2.y+status2.cy;

            ui->lineEdit_x->setText(QString::number(xjiaodu,'f',1));
            ui->lineEdit_y->setText(QString::number(yjiaodu,'f',1));
            //压强
            item = new QTableWidgetItem(QString::number(status2.press,'f',1));
            ui->tableWidget->setItem(0, 0, item);
            //温度
            item = new QTableWidgetItem(QString::number(status2.temp,'f',1));
            ui->tableWidget->setItem(0, 1, item);
            //板载温度
            item = new QTableWidgetItem(QString::number(status2.tempbord,'f',1));
            ui->tableWidget->setItem(0, 2, item);

            //cpu温度
            item = new QTableWidgetItem(QString::number(status2.tempcpu,'f',1));
            ui->tableWidget->setItem(0, 3, item);

            //chip0 状态
            item = new QTableWidgetItem(QString::number(status2.chip0));
            ui->tableWidget->setItem(0, 4, item);
            //chip1 状态
            item = new QTableWidgetItem(QString::number(status2.chip1));
            ui->tableWidget->setItem(0, 5, item);
            //chip2 状态
            item = new QTableWidgetItem(QString::number(status2.chip2));
            ui->tableWidget->setItem(0, 6, item);
            //chip3 状态
            item = new QTableWidgetItem(QString::number(status2.chip3));
            ui->tableWidget->setItem(0, 7, item);

            //chip4 状态
            item = new QTableWidgetItem(QString::number(status2.chip4));
            ui->tableWidget->setItem(0, 8, item);
            //chip5 状态
            item = new QTableWidgetItem(QString::number(status2.chip5));
            ui->tableWidget->setItem(0, 9, item);
            //chip6 状态
            item = new QTableWidgetItem(QString::number(status2.chip6));
            ui->tableWidget->setItem(0, 10, item);
            //chip7 状态
            item = new QTableWidgetItem(QString::number(status2.chip7));
            ui->tableWidget->setItem(0, 11, item);

            //本底状态
            if(status2.bendi==0)
            {
                 item = new QTableWidgetItem("正常");
                //item = new QTableWidgetItem("异常");

            }
            else
            {
                item = new QTableWidgetItem("异常");
            }
            //item = new QTableWidgetItem(QString::number(status2.bendi));
            ui->tableWidget->setItem(0, 12, item);

            if(status2.oldprotol==1)
            {
                ui->checkBox_coil1001->setChecked(true);
            }
            else
            {
                 ui->checkBox_coil1001->setChecked(false);
            }


            if(status2.HVTEST==1)
            {
                ui->checkBox_1003->setChecked(true);
            }
            else
            {
                ui->checkBox_1003->setChecked(false);
            }


            {
                ui->checkBox_coil3->blockSignals(true);
                ui->checkBox_coil3->setChecked(status2.wifienable == 1);
                ui->checkBox_coil3->blockSignals(false);
            }

            applyNetServicesUi(status2.netservices != 0);

            if (status2.wifirssi == -127) {
                if (ui->label_wifiqualitity)
                    ui->label_wifiqualitity->setText(QStringLiteral("--"));
            } else {
                if (ui->label_wifiqualitity)
                    ui->label_wifiqualitity->setText(QStringLiteral("%1 dBm").arg(status2.wifirssi));
            }

            //checkBox_coil1000
            ui->checkBox_coil1000->setChecked(false);
            





        }
        else if(startaddrss<2000)
        {
            //本底
        }





    }
    else
    {
        qDebug() << "Read request error:" << reply->errorString();
    }

    reply->deleteLater();
}

void MainWindow::writfileBendi()
{

    // 创建 CSV 文件

    QString currentPath = QCoreApplication::applicationDirPath();
    qDebug() << "Current directory path:" << currentPath;
    // 获取当前时间
    QDateTime currentTime = QDateTime::currentDateTime();
    QString timestamp = currentTime.toString("yyyyMMdd_hhmmss");

    // 构造文件名
    QString fileName = "bendi_" + timestamp + ".csv";

    // 创建文件
    QFile file(fileName);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Failed to create the file.";

    }

    QTextStream out(&file);

    // 设置分隔符为分号
    out.setFieldWidth(0);
    out.setFieldAlignment(QTextStream::AlignLeft);
    out.setPadChar(' ');
    out.setRealNumberPrecision(0);
    out.setRealNumberNotation(QTextStream::FixedNotation);
    out << qSetFieldWidth(0);





    for (int i = 0; i < (48+47); ++i) {
        out << "y"<<i << ",";
    }
    for (int i = 0; i < (47+47); ++i) {
        out << "x"<<i << ",";
    }


    for (int i = 0; i < 8; ++i) {
        out << "energy"<<i << ",";
    }


    QStringList data = {
        "A1", "A2", "A3", "A4", "A5", "A6", "A24", "B1", "B2",
        "B3", "B4", "A7", "A23", "B16", "C1", "C2", "B5", "A8",
        "A22", "B15", "C8", "C3", "B6", "A9", "A21", "B14", "C7",
        "C4", "B7", "A10", "A20", "B13", "C6", "C5", "B8", "A11",
        "A19", "B12", "B11", "B10", "B9", "A12", "A18", "A17",
        "A16", "A15", "A14", "A13"
    };
    for (int i = 0; i < 48; ++i) {
        out << data[i]<< ",";
    }


    out << "\n";



    uint16_t datax[47+47];
    uint16_t datay[48+47];
//            uint16_t dataenergy[8];
//            uint16_t datadisperse_num[48];

    int ii=0;

    for ( ii = 0; ii < 48; ++ii)
    {
        int index = up_num[48-ii-1]-1;//从最顶端开始
        uint16_t datareal = Gbendi[index];

        datay[ii] = datareal;
        //add_data[0][up_num[48-i-1] - 1];
        out << QString::number(datareal) << ",";
    }

    for ( ii = 0; ii < 47; ++ii)
    {
        int index = below_num[ii]-1;//从中心点
        uint16_t datareal = Gbendi[index];

        datay[ii+48] = datareal;
        out << QString::number(datareal) << ",";

    }


    for ( ii = 0; ii < 47; ++ii)
    {
        int index = left_num[47-ii-1]-1;//从最左端
        uint16_t datareal = Gbendi[index];

        datax[ii] = datareal;
        out << QString::number(datareal) << ",";
        //add_data[0][up_num[48-i-1] - 1];
        //out << QString::number(dataArray[arraySizeup-i-1]) << ","; 写到文件
    }

    for ( ii = 0; ii < 47; ++ii)
    {
        int index = right_num[ii]-1;//从中心
        uint16_t datareal = Gbendi[index];

        datax[ii+47] = datareal;
        out << QString::number(datareal) << ",";
        //add_data[0][up_num[48-i-1] - 1];
        //out << QString::number(dataArray[arraySizeup-i-1]) << ","; 写到文件
    }
    //AssignArrayToSeries(datay,datax,seriesA,seriesB);

    seriesA->clear();
    seriesB->clear();
    for ( ii = 0; ii < 95; ++ii)
    {
        seriesA->append(ii, datay[ii]);

    }

    uint16_t maxbendi=0;
    for ( ii = 0; ii < 94; ++ii)
    {
        if(datax[ii]>maxbendi)
        {
            maxbendi = datax[ii];
        }
        seriesB->append(ii, datax[ii]);

    }
     yAxis->setRange(0, maxbendi);
    //Energy
    int ix;
    int jx;
    for ( ix = 0; ix < 4; ix++)
    {
        for (jx = 0; jx < 2; jx++)
        {

            int index = energy_num[ix][jx]-1;//从左到右
            uint16_t datareal = Gbendi[index];
            out << QString::number(datareal) << ",";

            //out << QString::number(dataArray[arraySizeup-i-1]) << ","; 写到文件

        }
    }

    for (ix = 0; ix < 8; ix++)
    {
        for (jx = 0; jx < 6; jx++)
        {
            int index = disperse_num[ix][jx]-1;//从左到右
            uint16_t datareal = Gbendi[index];
            out << QString::number(datareal) << ",";
            //out << QString::number(dataArray[arraySizeup-i-1]) << ","; 写到文件

        }
    }
    out << "\n";

    file.close();

}

void MainWindow::WriteCoils(int slaveAddress, int startAddress, const QVector<quint16>& values)
{
    QModbusDataUnit writeUnit(QModbusDataUnit::Coils, startAddress, values);

    if (auto *reply = modbusTcpClient->sendWriteRequest(writeUnit, slaveAddress))
    {
        if (!reply->isFinished())
            connect(reply, &QModbusReply::finished, this, &MainWindow::handleWriteRequestFinished);
        else
            delete reply;
    }
    else
    {
        ui->textEdit->append("写请求错误");
        qDebug() << "Failed to send write request.";
    }
}

void MainWindow::ReadCoils(int slaveAddress, int startAddress, int size)
{
    QModbusDataUnit readUnit(QModbusDataUnit::Coils, startAddress, size);

    if (auto *reply = modbusTcpClient->sendReadRequest(readUnit, slaveAddress))
    {
        if (!reply->isFinished())
            connect(reply, &QModbusReply::finished, this, &MainWindow::handleReadRequestFinished);
        else
            delete reply;
    }
    else
    {
        ui->textEdit->append("读请求错误");
        qDebug() << "Failed to send read request.";
    }
}
void MainWindow::ReadSingleDiscreteInput(int slaveAddress, int address)
{
    QModbusDataUnit readUnit(QModbusDataUnit::DiscreteInputs, address, 1);

    if (auto *reply = modbusTcpClient->sendReadRequest(readUnit, slaveAddress))
    {
        if (!reply->isFinished())
            connect(reply, &QModbusReply::finished, this, &MainWindow::handleReadRequestFinished);
        else
            delete reply;
    }
    else
    {
        ui->textEdit->append("读请求错误");
        qDebug() << "Failed to send read request.";
    }
}

//void MainWindow::WriteSingleDiscreteInput(int slaveAddress, int address, bool value)
//{
//    qDebug() << "Write single discrete input not supported.";
//}


void MainWindow::handleReadRequestFinished()
{
    // 读取请求完成的处理逻辑
    QModbusReply *reply = qobject_cast<QModbusReply *>(sender());
    if (reply)
    {
        if (reply->error() == QModbusDevice::NoError)
        {
            const QModbusDataUnit unit = reply->result();
            // 处理读取到的线圈数据
            QVector<quint16> coilValues = unit.values();
            // 在这里对线圈数据进行处理
            qDebug() << "Read request finished successfully. Coils:" << coilValues;
        }
        else
        {
            ui->textEdit->append("读请求错误");

            //qDebug() << "Read request error:" << reply->errorString();
        }

        reply->deleteLater();
    }
}


void MainWindow::ReadSingleCoil(int slaveAddress, int address)
{
    QModbusDataUnit readUnit(QModbusDataUnit::Coils, address, 1);

    if (auto *reply = modbusTcpClient->sendReadRequest(readUnit, slaveAddress))
    {
        if (!reply->isFinished())
            connect(reply, &QModbusReply::finished, this, &MainWindow::handleReadRequestFinished);
        else
            delete reply;
    }
    else
    {
        ui->textEdit->append("发送失败 ReadSingleCoil");
    }
}

void MainWindow::WriteSingleCoil(int slaveAddress, int address, bool value)
{
    QModbusDataUnit writeUnit(QModbusDataUnit::Coils, address, 1);
    QVector<quint16> writeValues { static_cast<quint16>(value ? 0xFF00 : 0x0000) };
    writeUnit.setValues(writeValues);

    if (auto *reply = modbusTcpClient->sendWriteRequest(writeUnit, slaveAddress))
    {
        if (!reply->isFinished())
            connect(reply, &QModbusReply::finished, this, &MainWindow::handleWritecoilRequestFinished);
        else
            delete reply;
    }
    else
    {
        ui->textEdit->append("发送失败 WriteSingleCoil");

    }
}
//输入寄存器

//四个温度，电池温度，气压温度，气压，


//状态




//系统的寄存器 内存，cpu温度 时间 网络状态，

//应用 版本号
//传感器 电量，开机时间


//保持寄存器


//线圈
void MainWindow::setdebugtotexedit(QString stext)
{
    ui->textEdit->append(stext);
}

//离散输入

void MainWindow::on_pushButton_connect_clicked()
{
//    if(modbusTcpClient)
//    {
//    }
//    if (modbusTcpClient)
//    {
//        modbusTcpClient->disconnectDevice();
//        delete modbusTcpClient;
//        modbusTcpClient = nullptr;
//    }


    qDebug()<<modbusTcpClient->state();

//    if(modbusTcpClient->state() != QModbusDevice::ConnectedState)
//    {
        if (isConnected)
        {
            modbusTcpClient->disconnectDevice();
            isConnected = false;
            resetBootReadState();

        }
        else
        {
            //502 "192.168.2.153"




            const QUrl url = QUrl::fromUserInput(ui->lineEdit_ip->text());
            modbusTcpClient->setConnectionParameter(QModbusDevice::NetworkPortParameter, url.port());
            modbusTcpClient->setConnectionParameter(QModbusDevice::NetworkAddressParameter, url.host());

            modbusTcpClient->setTimeout(1000);
            modbusTcpClient->setNumberOfRetries(3);

            if (modbusTcpClient->connectDevice())
            {
                //if(modbusTcpClient->state() == QModbusDevice::ConnectedState)
                //{
                    qDebug() << "success to connect to the Modbus device over TCP/IP"<<modbusTcpClient->state();

                    isConnected = true;
                    resetBootReadState();

                    QTimer::singleShot(500, this, &MainWindow::on_pushButton_readinput_clicked);

                    QTimer::singleShot(510, this, &MainWindow::on_pushButton_readabout_clicked);

                    QTimer::singleShot(520, this, &MainWindow::on_pushButton_readip_clicked);

                    QTimer::singleShot(530, this, &MainWindow::on_pushButton_readwifiname_clicked);

                    QTimer::singleShot(540, this, &MainWindow::on_pushButton_readwifipassword_clicked);
                    QTimer::singleShot(540, this, &MainWindow::on_pushButton_readdlshd_clicked);

//                     void on_pushButton_readinput_clicked();

//                     void on_pushButton_readabout_clicked();
//                     void on_pushButton_readip_clicked();

//                     void on_pushButton_readwifiname_clicked();

//                     void on_pushButton_readwifipassword_clicked();

               // }

            }
            else
            {
                qDebug() << "fail to connect to the Modbus device over TCP/IP.";
                isConnected = false;
            }


            // 在这里执行连接的操作
        }
   // }




    if(isConnected)
    {
        ui->pushButton_connect->setText("Disconnect");
    }
    else
    {
         ui->pushButton_connect->setText("connect");
    }


}

void MainWindow::on_pushButton_readinput_clicked()
{
    readSystemStatus(true);
    QTimer::singleShot(100, this, &MainWindow::on_pushButton_readdlshd_clicked);
}

void MainWindow::readSystemStatus(bool writeLog)
{
    if (!isConnected)
        return;

    const int regCount = static_cast<int>(sizeof(PsystemStatus) / 2);
    if (writeLog) {
        qDebug() << "ReadInputRegisters PsystemStatus sizeof" << sizeof(PsystemStatus)
                 << "regCount" << regCount;
        ui->textEdit->append(QString("读系统状态: sizeof=%1, regs=%2")
                                 .arg(sizeof(PsystemStatus)).arg(regCount));
    } else {
        m_silentSystemStatusRead = true;
    }

    ReadInputRegisters(2, 0, regCount);
}

void MainWindow::applyNetServicesUi(bool enabled)
{
    if (!ui->checkBox_coil1005)
        return;
    ui->checkBox_coil1005->blockSignals(true);
    ui->checkBox_coil1005->setCheckState(enabled ? Qt::Checked : Qt::Unchecked);
    ui->checkBox_coil1005->setText(
        enabled ? tr("网络服务(telnet/ftp/http/ssh) [开]")
                : tr("网络服务(telnet/ftp/http/ssh) [关]"));
    ui->checkBox_coil1005->blockSignals(false);
    ui->checkBox_coil1005->update();
}

void MainWindow::resetBootReadState()
{
    m_bootReadDone = false;
    m_bootInputReadOk = false;
    m_silentSystemStatusRead = false;
    m_autoReadInputTimer->stop();
}

void MainWindow::updateAutoReadInputTimer()
{
    if (!ui->checkBox_autoreadinput)
        return;

    const bool shouldRun = isConnected
            && m_bootReadDone
            && ui->checkBox_autoreadinput->isChecked();

    if (shouldRun) {
        if (!m_autoReadInputTimer->isActive())
            m_autoReadInputTimer->start();
    } else {
        m_autoReadInputTimer->stop();
    }
}

void MainWindow::onAutoReadInputTimeout()
{
    if (!isConnected || !m_bootReadDone)
        return;
    if (!ui->checkBox_autoreadinput || !ui->checkBox_autoreadinput->isChecked())
        return;

    readSystemStatus(false);
}

void MainWindow::on_checkBox_autoreadinput_stateChanged(int /*arg1*/)
{
    updateAutoReadInputTimer();
}

void MainWindow::on_pushButton_datatable_clicked()
{

    if(!isConnected)
    {
        return;
    }
////    dd->show();


    QString filePath = QFileDialog::getOpenFileName(this, "选择文件");
    qDebug()<<filePath;

    if (!filePath.isEmpty())
    {
        // 处理选择的文件路径
        // ...
        QFileInfo fileInfo(filePath);

        if (fileInfo.fileName().contains(QStringLiteral("arcmapupdate"), Qt::CaseInsensitive))
        {
            // 处理选择的文件路径
            // ...
        }
        else
        {
            //
            QMessageBox::information(this, "文件错误", "请选择文件名包含 arcmapupdate 的固件。");

            //QMessageBox::information(this, "请选择文件名是 srtmapupdate 的文件。");

            //qDebug() << "请选择文件名是 srtmapupdate 的文件。";
            return;
        }

        if((fileInfo.size()<760756))
        {
            QMessageBox::information(this, "文件错误", "是不是压缩文件？");
             return;

        }
        if((fileInfo.size()>860756))
        {
            QMessageBox::information(this, "文件错误", "板子要爆了");
             return;

        }

        //return;
    }
    else
    {
        return;
    }

    // 初始化libssh
    //printf("libssh2 version: %s\n", libssh2_version(0) );
    //return;
    /*
        用libssh 上传文件
     */

        const QUrl url = QUrl::fromUserInput(ui->lineEdit_ip->text());
        if(sftphandlex==nullptr)
        {
            sftphandlex = new DataTable(this);
        }

        sftphandlex->setipstr(url.host());
        sftphandlex->setsourceuploadfilename(filePath);
        sftphandlex->on_toolButton_setbase_clicked();
        sftphandlex->exec();

}


void MainWindow::on_pushButton_readinputbendi_clicked()
{
    //限制1
    if(!isConnected)
    {
        return;
    }
    //xiandu
    ReadInputRegisters(2,1000,256);
    qDebug()<<"after ReadInputRegisters222222222222222222";
}
//void MainWindow::showchart()
//{

//}



void MainWindow::initchart()
{
    seriesA = new QLineSeries();
    seriesB = new QLineSeries();



    // 设置线条颜色和线型


    chart = new QChart();
    chart->legend()->hide();  // 隐藏图例

    // 将数据系列对象添加到图表
    chart->addSeries(seriesA);
    chart->addSeries(seriesB);


    seriesA->setColor(QColor(57, 196, 165));  //y
    seriesB->setColor(QColor(0, 159, 247)); //x 0, 159, 247


    seriesA->setPen(QPen(QBrush(QColor(57, 196, 165)),2,Qt::DashLine));
    seriesB->setPen(QPen(QBrush(QColor(0, 159, 247)),2,Qt::DashLine));

    xAxis = new QValueAxis();
    xAxis->setRange(0, 100);  // 设置X轴范围为-50到50

    QFont font;
    font.setPointSize(6);  // 设置字体大小为12
    xAxis->setLabelsFont(font);  // 将字体应用到坐标轴标签

    xAxis->setLabelFormat("%d");  // 设置标签格式为整数
    chart->addAxis(xAxis, Qt::AlignBottom);

     yAxis = new QValueAxis();
    //uint32_t maxYValue = qMax(*std::max_element(dataa, dataa + 50), *std::max_element(datab, datab + 50));
    yAxis->setRange(0, 500);
    yAxis->setLabelFormat("%0.1f");  // 设置标签格式为整数
    yAxis->setLabelsFont(font);  // 将字体应用到坐标轴标签
   // yAxis->setTickCount(5);
    chart->addAxis(yAxis, Qt::AlignLeft);

    // 设置数据系列的轴
    seriesA->attachAxis(xAxis);
    seriesA->attachAxis(yAxis);



    seriesB->attachAxis(xAxis);
    seriesB->attachAxis(yAxis);



    chartView = new CustomChartView(chart,this);


    chartView->setRenderHint(QPainter::Antialiasing);
    chart->setAnimationOptions(QChart::AllAnimations);

    // 设置图表视图的位置和大小

    //chartView->setGeometry(ui->widget->geometry());//(570, 110, 470, 240);
    // 设置渲染提示
    chartView->setRenderHint(QPainter::Antialiasing);  // 启用抗锯齿
    chart->setPlotAreaBackgroundVisible(false);  // 设置图表区域背景不可见
    chart->setMargins(QMargins(0, 0, 0, 0));  // 设置图表的边距为 0

    // 设置 ChartView 的背景透明，以隐藏边框
    chartView->setBackgroundBrush(Qt::transparent);



}

void MainWindow::on_pushButton_readinputreal_clicked()
{
    if(!isConnected)
    {
        return;
    }
     ReadInputRegisters(2,2000,256);
}

void MainWindow::on_toolButton_GT_clicked()
{
    if(seriesB->isVisible())
    {
        seriesB->hide();
    }
    else
    {
        seriesB->show();
    }
}

void MainWindow::on_toolButton_AB_clicked()
{
    if(seriesA->isVisible())
    {
        seriesA->hide();
    }
    else
    {
        seriesA->show();
    }
}

void MainWindow::on_pushButton_readiyizhi_clicked()
{
    ReadHoldingRegisters(2,1000,512);//256个float
}

void MainWindow::on_pushButton_writeiyizhi_clicked()
{

    QString filePath = QFileDialog::getOpenFileName(this, "选择文件");

    if (!filePath.isEmpty())
    {
        // 处理选择的文件路径
        // ...
        QFileInfo fileInfo(filePath);

        if (fileInfo.suffix().toLower() == "csv" && fileInfo.fileName().contains("morningcheck"))
        {
            // 处理选择的文件路径
            // ...
        }
        else
        {
            qDebug() << "请选择一个以 .csv 结尾且文件名包含 'morningcheck' 的文件。";
        }

        readFile(filePath);
        //return;
    }


    uint16_t floatsToWrite=256;
    QByteArray dataToWrite;
    dataToWrite.resize(floatsToWrite * 4);  // 4 字节 = 2 个寄存器

    // 将浮点数转换为字节序列
    for (int i = 0; i < floatsToWrite; i++)
    {
        float value = Gjiaozhun[i];
        memcpy(dataToWrite.data() + i * 4, &value, 4);  // 4 字节 = 2 个寄存器
    }

    QVector<quint16> registerData;
    for (int i = 0; i < floatsToWrite*2; i++)
    {
        quint16 registerValue = *(reinterpret_cast<quint16*>(dataToWrite.data() + i * 2));
        registerData.append(registerValue);
    }



    WriteHoldingRegisters(2,1000,registerData);//256个float
}

void MainWindow::on_checkBox_coil1_clicked(bool checked)
{
    if(!isConnected)
    {
        return;
    }
    if(checked)
    {
        WriteSingleCoil(2,0,1);
    }
    else
    {
        WriteSingleCoil(2,0,0);
    }
}

void MainWindow::on_checkBox_coil2_clicked()
{

}

void MainWindow::on_checkBox_coil2_clicked(bool checked)
{
    if(!isConnected)
    {
        return;
    }
    if(checked)
    {
        WriteSingleCoil(2,1,1);
    }
    else
    {
        WriteSingleCoil(2,1,0);
    }
}

void MainWindow::on_checkBox_coil1000_clicked(bool checked)
{
    if(!isConnected)
    {
        return;
    }
    if(checked)
    {
        WriteSingleCoil(2,1000,1);
    }
    else
    {
        WriteSingleCoil(2,1000,0);
    }
}

void MainWindow::on_checkBox_coil1001_clicked(bool checked)
{
    if(!isConnected)
    {
        return;
    }
    //write 1002
    if (checked)
    {
        WriteSingleCoil(2,1001,1);
    }
    else
    {
        WriteSingleCoil(2,1001,0);
    }
}

void MainWindow::on_pushButton_readabout_clicked()
{
    if(!isConnected)
    {
        return;
    }
    ReadHoldingRegisters(2,500,sizeof(CONFIG_TYPE_ABOUT)/2);//
}

void MainWindow::on_pushButton_setser_clicked()
{
    if(!isConnected)
    {
        return;
    }
//    QVector<quint16> registerData;
//    QString ss = ui->lineEdit_ser->text();
//    QByteArray ssb=ss.toUtf8();
//    for(int i=0;i<ssb.size()/2;i++)
//    {
//        uint16_t x;
//        x = uint16_t(ssb[i*2+1])+uint16_t(ssb[i*2]<<8);
//        registerData.append(x);
//    }




//    WriteHoldingRegisters(2,500+20,registerData);



    QVector<quint16> registerData;

    QString ss = ui->lineEdit_ser->text();
    if(ss.length()>20)
    {
        return;
    }
    QByteArray ssb=ss.toUtf8();

    int byteCount = ssb.size();

    for (int i = 0; i < byteCount; i += 2)
    {
        uint16_t x = uint16_t(ssb[i]) << 8;
        if (i + 1 < byteCount) {
            x += uint8_t(ssb[i + 1]);
        }
        registerData.append(x);
    }

    WriteHoldingRegisters(2,500+20,registerData);
    (2,100,registerData);


}

void MainWindow::on_pushButton_clicked()
{
    //ppmyselectyear->startAnimations(2023);
}

void MainWindow::on_pushButton_readdlshd_clicked()
{
    if(!isConnected)
    {
        return;
    }
    //读保持寄存器 ip地址开始100开始 8个寄存器
    ReadHoldingRegisters(2,2,2);
}

void MainWindow::on_pushButton_readip_clicked()
{
    if(!isConnected)
    {
        return;
    }
    //读保持寄存器 ip地址开始100开始 8个寄存器
    ReadHoldingRegisters(2,100,8);
}

void MainWindow::on_pushButton_readwifiname_clicked()
{
    if(!isConnected)
    {
        return;
    }
    //读保持寄存器 wifi名字开始108开始 16个寄存器
    ReadHoldingRegisters(2,108,16);
}

void MainWindow::on_pushButton_readwifipassword_clicked()
{
    if(!isConnected)
    {
        return;
    }
    //读保持寄存器 wifi密码开始124开始 16个寄存器
    ReadHoldingRegisters(2,124,16);
}

void MainWindow::on_pushButton_setip_clicked()
{
    if(!isConnected)
    {
        return;
    }
    //写保持寄存器 ip地址开始100开始 8个寄存器
    QVector<quint16> registerData;

    QString ss = ui->lineEdit_ipeth0->text();
    if(ss.length()>20)
    {
        return;
    }
    QByteArray ssb=ss.toUtf8();
   
    int byteCount = ssb.size();

    for (int i = 0; i < byteCount; i += 2)
    {
        uint16_t x = uint16_t(ssb[i]) << 8;
        if (i + 1 < byteCount) {
            x += uint8_t(ssb[i + 1]);
        }
        registerData.append(x);
    }

	WriteHoldingRegisters(2,100,registerData);



       
}

void MainWindow::on_pushButton_setwifiname_clicked()
{
    if(!isConnected)
    {
        return;
    }
    //写保持寄存器 wifi名字开始108开始 16个寄存器
    QVector<quint16> registerData;

    QString ss = ui->lineEdit_wifiname->text();
    if(ss.length()>20)
    {
        return;
    }
    QByteArray ssb = ss.toUtf8();
    int byteCount = ssb.size();

    for (int i = 0; i < byteCount; i += 2)
    {
        uint16_t x = uint16_t(ssb[i]) << 8;
        if (i + 1 < byteCount) {
            x += uint8_t(ssb[i + 1]);
        }
        registerData.append(x);
    }

    WriteHoldingRegisters(2, 108, registerData);


    
}

void MainWindow::on_pushButton_setwifipassword_clicked()
{
    if(!isConnected)
    {
        return;
    }
    QVector<quint16> registerData;

    QString ss = ui->lineEdit_wifipassword->text();
    if(ss.length()>20)
    {
        return;
    }
    QByteArray ssb = ss.toUtf8();
    int byteCount = ssb.size();

    for (int i = 0; i < byteCount; i += 2)
    {
        uint16_t x = uint16_t(ssb[i]) << 8;
        if (i + 1 < byteCount) {
            x += uint8_t(ssb[i + 1]);
        }
        registerData.append(x);
    }

    WriteHoldingRegisters(2, 124, registerData);
}


void MainWindow::on_checkBox_1002_clicked()
{

}

void MainWindow::on_checkBox_1002_clicked(bool checked)
{

    if(!isConnected)
    {
        return;
    }
    //write 1002
    if (checked)
    {
		WriteSingleCoil(2,1002,1);
	}
    else
    {
		WriteSingleCoil(2,1002,0);
	}
}

void MainWindow::on_checkBox_1003_clicked(bool checked)
{
    //write 1002

    if(!isConnected)
    {
        return;
    }
    if (checked)
    {
        WriteSingleCoil(2,1003,1);
    }
    else
    {
        WriteSingleCoil(2,1003,0);
    }
}

//void MainWindow::on_checkBox_coil3_clicked(bool checked)
//{
//    //write 1002
//    if (checked)
//    {   //wifi 开
//        WriteSingleCoil(2,3,1);
//    }
//    else
//    {
//        //wifi 关
//        WriteSingleCoil(2,3,0);
//    }
//}
// 在MainWindow的成员变量中添加一个标志来跟踪是否可以点击
bool canClick = true;

void MainWindow::on_checkBox_coil3_clicked(bool checked)
{
    if(!isConnected)
    {
        return;
    }
    if (canClick) {
        canClick = false; // 设置标志为不可点击

        // 根据复选框的状态执行操作
        if (checked) {
            // wifi 关
            WriteSingleCoil(2, 1004, 1);
            qDebug()<<"set wifi 1";
        } else {
            // wifi 开
            WriteSingleCoil(2, 1004, 0);
        }

        // 使用singleShot设置一个2秒后的操作
        QTimer::singleShot(2000, [=]() {
            canClick = true; // 2秒后设置标志为可以点击
        });
    } else {
        // 如果canClick为false，则忽略点击事件
        // 可以在这里显示一个消息框或其他提示
       // QMessageBox::information(this, "操作过于频繁", "重启生效");
    }

    QMessageBox::information(this, "wifi", "设置wifi，重启生效");
}

void MainWindow::on_checkBox_coil1005_clicked(bool checked)
{
    if(!isConnected)
        return;

    WriteSingleCoil(2, 1005, checked ? 1 : 0);
    QMessageBox::information(this, tr("网络服务"),
                             tr("已下发网络服务开关，请手动点「重启」后生效。"));
}



void MainWindow::on_pushButton_setzero_clicked()
{
    if(!isConnected)
    {
        return;
    }

   WriteSingleCoil(2,1002,1);

}

void MainWindow::on_pushButton_setser_2_clicked()
{
//    QVector<quint16> registerData;
//    QString ss = ui->lineEdit_ser->text();
//    QByteArray ssb=ss.toUtf8();
//    for(int i=0;i<ssb.size()/2;i++)
//    {
//        uint16_t x;
//        x = uint16_t(ssb[i*2+1])+uint16_t(ssb[i*2]<<8);
//        registerData.append(x);
//    }




//    WriteHoldingRegisters(2,500+20,registerData);


    if(!isConnected)
    {
        return;
    }


    QVector<quint16> registerData;

    auto part = [](QLineEdit *edit) {
        return edit->text().trimmed().rightJustified(2, QLatin1Char('0'));
    };

    const QString ss = part(ui->lineEdit_hardver_kongzhi)
            + part(ui->lineEdit_hardver_caiji)
            + part(ui->lineEdit_hardver_rouxing)
            + part(ui->lineEdit_hardver_gaoya);
    QByteArray ssb = ss.toUtf8();
    int byteCount = ssb.size();

    for (int i = 0; i < byteCount; i += 2)
    {
        uint16_t x = uint16_t(ssb[i]) << 8;
        if (i + 1 < byteCount) {
            x += uint8_t(ssb[i + 1]);
        }
        registerData.append(x);
    }

    WriteHoldingRegisters(2, 500+30, registerData);
}

void MainWindow::on_pushButton_setser_clicked(bool checked)
{

}

void MainWindow::on_checkBox_coil3_clicked()
{

}

void MainWindow::on_pushButton_datatable_clicked(bool checked)
{

}

void MainWindow::on_pushButton_uploadDetector_clicked()
{
    if(!isConnected)
    {
        return;
    }
    QString filePath = QFileDialog::getOpenFileName(this, "选择文件");
    qDebug()<<filePath;

    if (!filePath.isEmpty())
    {
        // 处理选择的文件路径
        // ...
        QFileInfo fileInfo(filePath);

        if (fileInfo.fileName().contains("Detector.csv"))
        {
            // 处理选择的文件路径
            // ...
        }
        else
        {
            //
            QMessageBox::information(this, "文件错误", "请选择文件名是 Detector.csv 的文件。");

            //QMessageBox::information(this, "请选择文件名是 srtmapupdate 的文件。");

            //qDebug()<<"请选择文件名是 Detector.csv 的文件"<<fileInfo.size();

            //qDebug() << "请选择文件名是 srtmapupdate 的文件。";
            return;
        }


        //if(fileInfo.size())


        //return;
    }
    else

    {
        return;
    }

        const QUrl url = QUrl::fromUserInput(ui->lineEdit_ip->text());
        if(sftphandlex==nullptr)
        {
            sftphandlex = new DataTable(this);
        }

        sftphandlex->setipstr(url.host());
        //sftphandlex->setsourceuploadfilename(filePath)
        sftphandlex->setsourceuploadfilename(filePath);
        sftphandlex->on_toolButton_setDetecor_clicked();
        //if(sftphandlex->m_state==1)
       // {
            //ui->textEdit->append("坐标更新成功");
        //}

}

void MainWindow::on_checkBox_coil1000_clicked()
{

}

void MainWindow::on_checkBox_coil1001_stateChanged(int arg1)
{

}

void MainWindow::on_checkBox_1003_stateChanged(int arg1)
{

}

void MainWindow::on_checkBox_coil3_stateChanged(int arg1)
{

}

void MainWindow::on_pushButton_dlshd_clicked()
{
    QVector<quint16> registerData;

    QString ss = ui->lineEdit_dlshd->text();

    // 判断转成int 是否成功
    bool ok = false;
    int value = ss.toFloat(&ok)*1000;

    if (ok) {
        // 转换成功，把int转成两个quint16并添加到registerData
        // 低16位
        registerData.append(static_cast<quint16>(value & 0xFFFF));
        // 高16位
        registerData.append(static_cast<quint16>((value >> 16) & 0xFFFF));

        // 调用函数发送数据
        WriteHoldingRegisters(2, 2, registerData);
    } else {
        // 转换失败的处理
        qDebug() << "输入值无法转换为整数";
        // 可以显示错误消息给用户
        QMessageBox::warning(this, "输入错误", "请输入有效的整数值");
    }
}



void MainWindow::on_pushButtonx_clicked()
{

}
