#ifndef CREATEMEDICINEDIALOG_H
#define CREATEMEDICINEDIALOG_H

#include <QDialog>
#include "Medicine.h"

namespace Ui {
class CreateMedicineDialog;
}

class CreateMedicineDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CreateMedicineDialog(QWidget *parent = nullptr);
    ~CreateMedicineDialog() override;

signals:
    void medicineCreated(Medicine *medicine);

private slots:
    void onCreateClicked();

private:
    Ui::CreateMedicineDialog *ui;
};

#endif // CREATEMEDICINEDIALOG_H
