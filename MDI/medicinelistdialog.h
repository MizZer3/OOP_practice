#ifndef MEDICINELISTDIALOG_H
#define MEDICINELISTDIALOG_H

#include <QDialog>
#include <QVector>
#include "Medicine.h"

namespace Ui {
class MedicineListDialog;
}

class MedicineListDialog : public QDialog
{
    Q_OBJECT

public:
    explicit MedicineListDialog(QWidget *parent = nullptr);
    ~MedicineListDialog() override;

    void updateList(const QVector<Medicine*> &medicines);

private:
    Ui::MedicineListDialog *ui;
};

#endif // MEDICINELISTDIALOG_H
