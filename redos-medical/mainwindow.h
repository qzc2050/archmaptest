#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QCoreApplication>
#include <QDebug>
#include <QModbusTcpClient>
#include <QModbusDataUnit>
#include <QModbusRtuSerialMaster>
#include <QtCharts>
#include <QChartView>
#include <QLineSeries>
#include <QSplineSeries>
#include <QValueAxis>
#include <QSqlQuery>
#include "datatable.h"
//#include "myselectyear.h"
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE
typedef struct systemstatus
{
    int   battstatus;   //电池状态 0 没有电池，1充电， 2正常放电
    int   pressstatus;  //压力传感器bmp280是否在线
    int   temptatus;    //温度传感器ads115是否在线
    int   ddc2256tatus; //采集板连接状态
    float press;        //压强
    float temp;         //温度，四个温度的平均值
    float temp1;        //ads115通道1的值
    float x;        //x角度
    float y;        //y角度
    float z;        //z角度
    float tempbord;     //板子温度
    float tempcpu;      //cpu温度
    float battvol;      //充放电电压
    float battcur;      //放电电流
    float battEnerg;    //电池电量 %;      //ads115通道4的值
    float cx;           //x角度标定
    float cy;           //y角度标定
    float cz;           //z角度标定
    int   chip0;        //chip0 状态
    int   chip1;        //chip1 状态
    int   chip2;        //chip2 状态
    int   chip3;        //chip3 状态
    int   bendi;        //本底状态
    int   wifistatus; //wifi状态
    int   eth0      ;  //有线状态
    int   oldprotol ; //旧协议模式
    int   HVTEST    ; //高压测试
    // 与固件 arcmap / srtmap15 协议对齐（HVTEST 之后固定顺序）
    int   netservices; //网络管理服务 telnet/ftp/http/ssh，1=启用 0=禁用
    int   wifienable;  // [wlan0] enable，WiFi 开关配置（线圈1004），1=启用 0=禁用
    qint16 wifirssi;   // WiFi RSSI(dBm)；未关联/无效=-127
    // ArcMap-II 扩展：8 路电离室状态
    int   chip4;        //chip4 状态
    int   chip5;        //chip5 状态
    int   chip6;        //chip6 状态
    int   chip7;        //chip7 状态
}PsystemStatus;


typedef struct
{
    uint16_t dose_rate;
    int16_t  temp;
    uint16_t press;
    uint16_t hum;
    uint16_t co2;
    uint16_t pm2d5;
    uint16_t alarm_bit;
    uint16_t resvre1;
    uint16_t resvre2;
    uint16_t resvre3;
    uint16_t resvre4;
    
}CONFIG_TYPE_systemstatus;

typedef struct
{
    char productname[20];
    char producttype[20];
    char productsernum[20];
    char hardver[20];
    char softver[20];

}CONFIG_TYPE_ABOUT ;


typedef struct
{
    int jifendianrong;
    int beiyong;//
    int batty;
}CONFIG_TYPE_SETING ;



extern CONFIG_TYPE_SETING GSeting;

#include <QPropertyAnimation>
#include <QPushButton>
#include <QWidget>
#include <QGridLayout>
#include <QTimer>
class CustomChartView : public QChartView {
public:
    CustomChartView(QChart *chart, QWidget *parent = nullptr) : QChartView(chart, parent) {
        setMouseTracking(true);
    }

protected:
    void mouseMoveEvent(QMouseEvent *event) override {
        QChart *chart = this->chart();
        for (auto series : chart->series()) {
            auto lineSeries = static_cast<QLineSeries *>(series);
            QPointF chartPos = chart->mapToValue(event->pos(), lineSeries);

            double minDistance = std::numeric_limits<double>::max();
            QPointF closestPoint;

            // 遍历所有点以找到最近的点
            for (const QPointF &point : lineSeries->points()) {
                double distance = QVector2D(point - chartPos).lengthSquared(); // 使用平方距离来避免开方运算，因为我们只对比较感兴趣
                if (distance < minDistance) {
                    minDistance = distance;
                    closestPoint = point;
                }
            }

            // 判断找到的点是否足够接近鼠标位置
            if (minDistance < 5) { // 请根据需要自行定义someThreshold
                QString info = QString("X: %1, Y: %2").arg(closestPoint.x()).arg(closestPoint.y());
                QToolTip::showText(event->globalPos(), info);
                break; // 找到最近的点后不需要继续检查其他序列
            }
        }
    }
};
class MyWidget : public QWidget
{
    Q_OBJECT

public:
    MyWidget(QWidget *parent = nullptr)
        : QWidget(parent),
          layout(new QGridLayout(this))
    {
        // 创建按钮
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 3; ++j) {
                QPushButton *button = new QPushButton(QString::number(i * 3 + j), this);
                layout->addWidget(button, i, j);

                // 创建动画
                QPropertyAnimation *animation = new QPropertyAnimation(button, "geometry");
                animation->setDuration(500);
                QRect startRect(150, 150, 0, 0);
                QRect endRect(j * 100 + 50, i * 40 + 50, 80, 30);
                animation->setStartValue(startRect);
                animation->setEndValue(endRect);
                animations.append(animation);
            }
        }

        // 设置按钮点击事件
        connect(this, &MyWidget::shown, this, &MyWidget::animateButtons);
    }

signals:
    void shown();

protected:
    void showEvent(QShowEvent *event) override
    {
        emit shown();
    }

private slots:
    void animateButtons()
    {
        // 启动所有动画
        for (QPropertyAnimation *animation : animations) {
            animation->start();
        }
    }

private:
    QGridLayout *layout;
    QList<QPropertyAnimation *> animations;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();



   // myselectyear *ppmyselectyear;
     bool isConnected;
    QString serverAddress;
    int port;
    QString serialPortName;
    QModbusRtuSerialMaster modbusRtuMaster;
    QModbusTcpClient *modbusTcpClient;

    int startAddress;
    void Modbusconnectdevice();
    void ReadHoldingRegisters(int slaveAddress,int startAddress,int size);
    void ReadInputRegisters(int slaveAddress, int startAddress, int size);


    void WriteHoldingRegisters(int slaveAddress, int startAddress, const QVector<quint16>& values);
    void handleWriteRequestFinished();
    void handleWritecoilRequestFinished();

    void ReadRequestFinished();

    void initchart();
    void writfileBendi();


    void ReadCoils(int slaveAddress, int startAddress, int size);
    void WriteCoils(int slaveAddress, int startAddress, const QVector<quint16>& values);



    void ReadSingleDiscreteInput(int slaveAddress, int address);

    void ReadSingleCoil(int slaveAddress, int address);
    void WriteSingleCoil(int slaveAddress, int address, bool value);

    void handleReadRequestFinished();
    

    QLineSeries *seriesA;
    QLineSeries *seriesB;


    QValueAxis *yAxis;
    QValueAxis *xAxis;

    CustomChartView *chartView;
    QChart *chart ;
    DataTable *sftphandlex;

    void setdebugtotexedit(QString stext);

private slots:

    void on_pushButton_connect_clicked();

    void on_pushButton_readinput_clicked();

    void on_pushButton_datatable_clicked();

    void ReadholdingFinished();



    void on_pushButton_readinputbendi_clicked();

    void on_pushButton_readinputreal_clicked();

    void on_toolButton_GT_clicked();

    void on_toolButton_AB_clicked();

    void on_pushButton_readiyizhi_clicked();

    void on_pushButton_writeiyizhi_clicked();

    void on_checkBox_coil1_clicked(bool checked);

    void on_checkBox_coil2_clicked();

    void on_checkBox_coil2_clicked(bool checked);

    void on_checkBox_coil1000_clicked(bool checked);

    void on_checkBox_coil1001_clicked(bool checked);


    void on_pushButton_setser_clicked();

    void on_pushButton_clicked();


   // void on_pushButton_readinput_clicked();

    void on_pushButton_readabout_clicked();
    void on_pushButton_readip_clicked();
    void on_pushButton_readdlshd_clicked();

    void on_pushButton_readwifiname_clicked();

    void on_pushButton_readwifipassword_clicked();



    void on_pushButton_setip_clicked();

    void on_pushButton_setwifiname_clicked();

    void on_pushButton_setwifipassword_clicked();

    void on_checkBox_1002_clicked();

    void on_checkBox_1002_clicked(bool checked);

    void on_checkBox_1003_clicked(bool checked);

    void on_checkBox_coil3_clicked(bool checked);

    void on_checkBox_coil1005_clicked(bool checked);


    void on_pushButton_setzero_clicked();

    void on_pushButton_setser_2_clicked();

    void on_pushButton_setser_clicked(bool checked);
    void on_pushButtonx_clicked();


    void on_checkBox_coil3_clicked();

    void on_pushButton_datatable_clicked(bool checked);

    void on_pushButton_uploadDetector_clicked();

    void on_checkBox_coil1000_clicked();

    void on_checkBox_coil1001_stateChanged(int arg1);

    void on_checkBox_1003_stateChanged(int arg1);

    void on_checkBox_coil3_stateChanged(int arg1);

    void on_pushButton_dlshd_clicked();

    void on_checkBox_autoreadinput_stateChanged(int arg1);

private:
    void applyNetServicesUi(bool enabled);
    void readSystemStatus(bool writeLog);
    void updateAutoReadInputTimer();
    void onAutoReadInputTimeout();
    void resetBootReadState();

    QTimer *m_autoReadInputTimer;
    bool m_bootReadDone;
    bool m_bootInputReadOk;
    bool m_silentSystemStatusRead;

    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
