#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>

#include "Product.h"
#include "Medicine.h"
#include "productlistdialog.h"
#include "medicinelistdialog.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void openCreateProductDialog();
    void openCreateMedicineDialog();
    void onProductCreated(Product *product);
    void onMedicineCreated(Medicine *medicine);
    void toggleProductListDialog();
    void toggleMedicineListDialog();

private:
    Ui::MainWindow *ui;
    QVector<Product*> products;
    QVector<Medicine*> medicines;
    ProductListDialog *productListDialog;
    MedicineListDialog *medicineListDialog;
};

#endif // MAINWINDOW_H
