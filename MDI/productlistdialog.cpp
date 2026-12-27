#include "productlistdialog.h"
#include "ui_productlistdialog.h"

#include <QListWidgetItem>

ProductListDialog::ProductListDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ProductListDialog)
{
    ui->setupUi(this);
    setModal(false);

    connect(ui->hideButton, &QPushButton::clicked, this, &QDialog::hide);
}

ProductListDialog::~ProductListDialog()
{
    delete ui;
}

void ProductListDialog::updateList(const QVector<Product*> &products)
{
    ui->listWidget->clear();
    for (const Product *product : products)
    {
        QListWidgetItem *item = new QListWidgetItem(QString::fromStdString(product->toString()));
        ui->listWidget->addItem(item);
    }
}
