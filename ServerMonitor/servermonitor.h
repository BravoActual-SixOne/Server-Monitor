#ifndef SERVERMONITOR_H
#define SERVERMONITOR_H

#include <QMainWindow>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
class ServerMonitor;  // ← Правильное объявление внутри namespace Ui!
}
QT_END_NAMESPACE

class ServerMonitor : public QMainWindow
{
    Q_OBJECT

public:
    explicit ServerMonitor(QWidget *parent = nullptr);
    ~ServerMonitor();

private slots:
    void onReload();
    void onKickClicked();
    void onBanClicked();
    void onUnbanClicked();

private:
    Ui::ServerMonitor *ui;  // ← Теперь компилятор знает, что это тип из Ui
    QTimer* timer = nullptr;

    void loadMessages();
    void loadUsers();
};

#endif // SERVERMONITOR_H
