#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QTableWidget>
#include <QPushButton>

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);

private slots:
    void addContact();
    void importContacts();
    void exportContacts();

private:
    QTableWidget *table;
    QPushButton *btnAdd;
    QPushButton *btnImport;
    QPushButton *btnExport;
    QPushButton *btnExit;
};

#endif // DIALOG_H
