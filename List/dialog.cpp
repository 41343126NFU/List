#include "dialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>
#include <QHeaderView>


Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
{
    resize(500, 300);

    table = new QTableWidget(0, 2, this);
    table->setHorizontalHeaderLabels({"姓名", "電話"});
    table->horizontalHeader()->setStretchLastSection(true);

    btnAdd = new QPushButton("新增");
    btnImport = new QPushButton("匯入");
    btnExport = new QPushButton("匯出");
    btnExit = new QPushButton("結束");

    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addWidget(btnAdd);
    btnLayout->addWidget(btnImport);
    btnLayout->addWidget(btnExport);
    btnLayout->addWidget(btnExit);

    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addWidget(table);
    mainLayout->addLayout(btnLayout);

    setLayout(mainLayout);

    connect(btnAdd, &QPushButton::clicked, this, &Dialog::addContact);
    connect(btnImport, &QPushButton::clicked, this, &Dialog::importContacts);
    connect(btnExport, &QPushButton::clicked, this, &Dialog::exportContacts);
    connect(btnExit, &QPushButton::clicked, this, &QDialog::close);
}

void Dialog::addContact()
{
    int row = table->rowCount();
    table->insertRow(row);
    table->setItem(row, 0, new QTableWidgetItem("新姓名"));
    table->setItem(row, 1, new QTableWidgetItem("電話"));
}

void Dialog::importContacts()
{
    QString fileName = QFileDialog::getOpenFileName(
        this, "匯入通訊錄", "", "Text Files (*.txt)");

    if (fileName.isEmpty())
        return;

    QFile file(fileName);
    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        QMessageBox::warning(this, "錯誤", "無法開啟檔案");
        return;
    }

    QTextStream in(&file);
    table->setRowCount(0);

    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList fields = line.split(",");

        if (fields.size() == 2) {
            int row = table->rowCount();
            table->insertRow(row);
            table->setItem(row, 0, new QTableWidgetItem(fields[0]));
            table->setItem(row, 1, new QTableWidgetItem(fields[1]));
        }
    }

    file.close();
}

void Dialog::exportContacts()
{
    QString fileName = QFileDialog::getSaveFileName(
        this, "匯出通訊錄", "", "Text Files (*.txt)");

    if (fileName.isEmpty())
        return;

    QFile file(fileName);
    if (!file.open(QFile::WriteOnly | QFile::Text)) {
        QMessageBox::warning(this, "錯誤", "無法寫入檔案");
        return;
    }

    QTextStream out(&file);

    for (int row = 0; row < table->rowCount(); row++) {
        QString name = table->item(row, 0)->text();
        QString phone = table->item(row, 1)->text();
        out << name << "," << phone << "\n";
    }

    file.close();
}
