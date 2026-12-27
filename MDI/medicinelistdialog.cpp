#include "medicinelistdialog.h"
#include "ui_medicinelistdialog.h"
#include "sqlitedbmanager.h"

#include <QHeaderView>

MedicineListDialog::MedicineListDialog(QSqlDatabase db, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::MedicineListDialog)
    , model(new QSqlTableModel(this, db))
{
    ui->setupUi(this);
    setModal(false);

    model->setTable(TABLE_MEDICINES);
    model->select();

    ui->tableView->setModel(model);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    connect(ui->hideButton, &QPushButton::clicked, this, &QDialog::hide);
}

MedicineListDialog::~MedicineListDialog()
{
    delete ui;
}

void MedicineListDialog::refreshTable()
{
    model->select();
}
