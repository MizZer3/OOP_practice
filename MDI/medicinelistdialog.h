#ifndef MEDICINELISTDIALOG_H
#define MEDICINELISTDIALOG_H

#include <QDialog>
#include <QSqlDatabase>
#include <QSqlTableModel>

namespace Ui {
class MedicineListDialog;
}

class MedicineListDialog : public QDialog
{
    Q_OBJECT

public:
    explicit MedicineListDialog(QSqlDatabase db, QWidget *parent = nullptr);
    ~MedicineListDialog() override;

    void refreshTable();

private:
    Ui::MedicineListDialog *ui;
    QSqlTableModel *model;
};

#endif // MEDICINELISTDIALOG_H
