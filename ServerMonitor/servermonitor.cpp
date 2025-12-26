#include "servermonitor.h"
#include "servermonitor.ui"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QTimer>

ServerMonitor::ServerMonitor(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ServerMonitor)
{
    ui->setupUi(this);
    setWindowTitle("Server Monitor — Chat Admin");

    // Включаем сортировку
    ui->messagesTable->setSortingEnabled(true);
    ui->usersTable->setSortingEnabled(true);

    // Пошло подключение к БД
    QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName("127.0.0.1");
    db.setDatabaseName("chat_app");
    db.setUserName("root");
    db.setPassword("");

    if (!db.open()) {
        QMessageBox::critical(this, "DB Error", "Cannot connect to database");
        return;
    }

    // Кнопки
    connect(ui->kickButton, &QPushButton::clicked, this, &ServerMonitor::onKickClicked);
    connect(ui->banButton, &QPushButton::clicked, this, &ServerMonitor::onBanClicked);
    connect(ui->unbanButton, &QPushButton::clicked, this, &ServerMonitor::onUnbanClicked);

    // Первичная загрузка
    onReload();

    // Таймер автообновления
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &ServerMonitor::onReload);
    timer->start(3000);
}

ServerMonitor::~ServerMonitor()
{
    delete ui; // ← Освобождаем память
}

void ServerMonitor::onReload()
{
    loadMessages();
    loadUsers();
}

void ServerMonitor::loadMessages()
{
    ui->messagesTable->setRowCount(0);
    QSqlQuery q("SELECT m.id, u1.nickname AS sender, "
                "COALESCE(u2.nickname, 'ALL') AS recipient, "
                "m.content, m.chat_type, m.sent_at "
                "FROM messages m "
                "JOIN users u1 ON m.sender_id = u1.id "
                "LEFT JOIN users u2 ON m.recipient_id = u2.id "
                "ORDER BY m.sent_at DESC");
    int row = 0;
    while (q.next()) {
        ui->messagesTable->insertRow(row);
        ui->messagesTable->setItem(row, 0, new QTableWidgetItem(q.value(0).toString()));
        ui->messagesTable->setItem(row, 1, new QTableWidgetItem(q.value(1).toString()));
        ui->messagesTable->setItem(row, 2, new QTableWidgetItem(q.value(2).toString()));
        ui->messagesTable->setItem(row, 3, new QTableWidgetItem(q.value(3).toString()));
        ui->messagesTable->setItem(row, 4, new QTableWidgetItem(q.value(4).toString()));
        ui->messagesTable->setItem(row, 5, new QTableWidgetItem(q.value(5).toString()));
        row++;
    }
}

void ServerMonitor::loadUsers()
{
    ui->usersTable->setRowCount(0);
    QSqlQuery q("SELECT id, login, nickname, is_online, is_banned FROM users ORDER BY id");
    int row = 0;
    while (q.next()) {
        ui->usersTable->insertRow(row);
        ui->usersTable->setItem(row, 0, new QTableWidgetItem(q.value(0).toString()));
        ui->usersTable->setItem(row, 1, new QTableWidgetItem(q.value(1).toString()));
        ui->usersTable->setItem(row, 2, new QTableWidgetItem(q.value(2).toString()));
        ui->usersTable->setItem(row, 3, new QTableWidgetItem(q.value(3).toBool() ? "Online" : "Offline"));
        ui->usersTable->setItem(row, 4, new QTableWidgetItem(q.value(4).toBool() ? "Banned" : "Active"));
        row++;
    }
}

void ServerMonitor::onKickClicked()
{
    auto items = ui->usersTable->selectedItems();
    if (items.empty()) {
        QMessageBox::warning(this, "Select User", "Please select a user to kick");
        return;
    }
    int row = items.first()->row();
    QString userId = ui->usersTable->item(row, 0)->text();

    QSqlQuery q;
    q.prepare("UPDATE users SET is_online = 0 WHERE id = ?");
    q.addBindValue(userId);
    if (q.exec()) {
        onReload();
    } else {
        QMessageBox::critical(this, "Error", "Failed to kick user");
    }
}

void ServerMonitor::onBanClicked()
{
    auto items = ui->usersTable->selectedItems();
    if (items.empty()) {
        QMessageBox::warning(this, "Select User", "Please select a user to ban");
        return;
    }
    int row = items.first()->row();
    QString userId = ui->usersTable->item(row, 0)->text();

    QSqlQuery q;
    q.prepare("UPDATE users SET is_banned = 1 WHERE id = ?");
    q.addBindValue(userId);
    if (q.exec()) {
        onReload();
    } else {
        QMessageBox::critical(this, "Error", "Failed to ban user");
    }
}

void ServerMonitor::onUnbanClicked()
{
    auto items = ui->usersTable->selectedItems();
    if (items.empty()) {
        QMessageBox::warning(this, "Select User", "Please select a user to unban");
        return;
    }
    int row = items.first()->row();
    QString userId = ui->usersTable->item(row, 0)->text();

    QSqlQuery q;
    q.prepare("UPDATE users SET is_banned = 0 WHERE id = ?");
    q.addBindValue(userId);
    if (q.exec()) {
        onReload();
    } else {
        QMessageBox::critical(this, "Error", "Failed to unban user");
    }
}
