#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<QSqlDatabase>
#include<QSqlQuery>
#include<QMessageBox>
#include<QTableWidgetItem>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->bookingsTable->setColumnCount(4);
    QStringList headers = {"Room", "Duration", "Price", "Payment"};
    ui->bookingsTable->setHorizontalHeaderLabels(headers);

                          QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("WorkspaceSystem.db");
    db.open();
    QSqlQuery query;
    query.exec("CREATE TABLE IF NOT EXISTS bookings (id INTEGER PRIMARY KEY AUTOINCREMENT, room TEXT, duration INTEGER, price REAL, payment TEXT)");
    QSqlQuery loadQuery;
    loadQuery.exec("SELECT room, duration, price, payment FROM bookings");
    while (loadQuery.next()) {
        int row = ui->bookingsTable->rowCount();
        ui->bookingsTable->insertRow(row);
        ui->bookingsTable->setItem(row, 0, new QTableWidgetItem(loadQuery.value(0).toString()));
        ui->bookingsTable->setItem(row, 1, new QTableWidgetItem(loadQuery.value(1).toString()));
        ui->bookingsTable->setItem(row, 2, new QTableWidgetItem(loadQuery.value(2).toString()));
        ui->bookingsTable->setItem(row, 3, new QTableWidgetItem(loadQuery.value(3).toString()));
    }

}
MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_bookButton_clicked()
{
    QString room = ui->roomComboBox->currentText();
    int duration = ui->durationSpinBox->value();
    int price = duration * 100;

    ui->totalLabel->setText("Total Price: " + QString::number(price) + " EGP");

    // Add to table
    QSqlQuery query;
    query.prepare("INSERT INTO bookings (room, duration, price, payment) VALUES (?, ?, ?, ?)");
    query.addBindValue(room);
    query.addBindValue(duration);
    query.addBindValue(price);
    query.addBindValue("Unpaid");
    query.exec();
    int row = ui->bookingsTable->rowCount();
    ui->bookingsTable->insertRow(row);
    ui->bookingsTable->setItem(row, 0, new QTableWidgetItem(room));
    ui->bookingsTable->setItem(row, 1, new QTableWidgetItem(QString::number(duration)));
    ui->bookingsTable->setItem(row, 2, new QTableWidgetItem(QString::number(price)));
    ui->bookingsTable->setItem(row, 3, new QTableWidgetItem("Unpaid"));

    QMessageBox::information(this, "Booked", "Booked " + room + " for " + QString::number(duration) + " hours\nTotal: " + QString::number(price) + " EGP");

}
void MainWindow::on_markPaidButton_clicked() {
    int currentRow = ui->bookingsTable->currentRow();
    if (currentRow < 0) return;
    QString room = ui->bookingsTable->item(currentRow, 0)->text();
    int duration = ui->bookingsTable->item(currentRow, 1)->text().toInt();
    QSqlQuery query;
    query.prepare("UPDATE bookings SET payment='Paid' WHERE room=? AND duration=? AND payment='Unpaid'");
    query.addBindValue(room);
    query.addBindValue(duration);
    query.exec();
    ui->bookingsTable->setItem(currentRow, 3, new QTableWidgetItem("Paid"));
}










