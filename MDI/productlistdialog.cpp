#include "productlistdialog.h"
#include "ui_productlistdialog.h"
#include "sqlitedbmanager.h"

#include <QHeaderView>

ProductListDialog::ProductListDialog(QSqlDatabase db, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ProductListDialog)
    , model(new QSqlTableModel(this, db))
{
    ui->setupUi(this);
    setModal(false);

    model->setTable(TABLE_PRODUCTS);
    model->select();

    ui->tableView->setModel(model);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    connect(ui->hideButton, &QPushButton::clicked, this, &QDialog::hide);
}

ProductListDialog::~ProductListDialog()
{
    delete ui;
}

void ProductListDialog::refreshTable()
{
    model->select();
}
