#ifndef PRODUCTLISTDIALOG_H
#define PRODUCTLISTDIALOG_H

#include <QDialog>
#include <QSqlDatabase>
#include <QSqlTableModel>

namespace Ui {
class ProductListDialog;
}

class ProductListDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ProductListDialog(QSqlDatabase db, QWidget *parent = nullptr);
    ~ProductListDialog() override;

    void refreshTable();

private:
    Ui::ProductListDialog *ui;
    QSqlTableModel *model;
};

#endif // PRODUCTLISTDIALOG_H
