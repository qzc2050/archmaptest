#ifndef DATATABLE_H
#define DATATABLE_H

#include <QDialog>
#include <QSsh>
#include <QTimer>

namespace Ui {
class DataTable;
}

class DataTable : public QDialog
{
    Q_OBJECT

public:
    explicit DataTable(QWidget *parent = nullptr);
    ~DataTable();

    int totalPages;
    int totalCount;
    int  rowsPerPage;
    int currentPage;
    QString ipstr;
    QTimer elapstimer;

    QSharedPointer<QSsh::SshRemoteProcess> m_shell;

    QSsh::SftpChannel::Ptr m_channel;
    int m_state;
    void setipstr(const QString &ip);
    void setsourceuploadfilename(const QString &filepath);
    QString sourceuploadfilename;
public slots:

    //void doscantimer();


    void on_toolButton_setbase_clicked();

    void on_toolButton_cancel_clicked();



    void downLoadFile();

    void onChannelError();

    void handleConnected();


    void onDownLoadfinished(QSsh::SftpJobId job, const QString &error);
    void dataavlablestring(QSsh::SftpJobId job, const QString &error);

    void handleError(QSsh::SshError error);


    void  handleDisconnected();

    void dataavlable(const QString &message);

    void connectToSshHost();


    void on_toolButton_setDetecor_clicked();

signals:
    void selectIndex(int dex);

private:
    Ui::DataTable *ui;
    QSsh::SshConnection *m_connection = nullptr;
};

#endif // DATATABLE_H
