#ifndef PRODUCTLISTDIALOG_H
#define PRODUCTLISTDIALOG_H

#include <QDialog>
#include <QVector>
#include "Product.h"

namespace Ui {
class ProductListDialog;
}

class ProductListDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ProductListDialog(QWidget *parent = nullptr);
    ~ProductListDialog() override;

    void updateList(const QVector<Product*> &products);

private:
    Ui::ProductListDialog *ui;
};

#endif // PRODUCTLISTDIALOG_H
