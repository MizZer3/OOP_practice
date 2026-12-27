#ifndef CREATEPRODUCTDIALOG_H
#define CREATEPRODUCTDIALOG_H

#include <QDialog>
#include "Product.h"

namespace Ui {
class CreateProductDialog;
}

class CreateProductDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CreateProductDialog(QWidget *parent = nullptr);
    ~CreateProductDialog() override;

signals:
    void productCreated(Product *product);

private slots:
    void onCreateClicked();

private:
    Ui::CreateProductDialog *ui;
};

#endif // CREATEPRODUCTDIALOG_H
