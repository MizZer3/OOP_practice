#include "medicinelistdialog.h"
#include "ui_medicinelistdialog.h"

#include <QListWidgetItem>

MedicineListDialog::MedicineListDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::MedicineListDialog)
{
    ui->setupUi(this);
    setModal(false);

    connect(ui->hideButton, &QPushButton::clicked, this, &QDialog::hide);
}

MedicineListDialog::~MedicineListDialog()
{
    delete ui;
}

void MedicineListDialog::updateList(const QVector<Medicine*> &medicines)
{
    ui->listWidget->clear();
    for (const Medicine *medicine : medicines)
    {
        QListWidgetItem *item = new QListWidgetItem(QString::fromStdString(medicine->toString()));
        ui->listWidget->addItem(item);
    }
}
