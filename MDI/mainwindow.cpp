#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "createproductdialog.h"
#include "createmedicinedialog.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , productListDialog(new ProductListDialog(this))
    , medicineListDialog(new MedicineListDialog(this))
{
    ui->setupUi(this);

    connect(ui->createProductButton, &QPushButton::clicked, this, &MainWindow::openCreateProductDialog);
    connect(ui->createMedicineButton, &QPushButton::clicked, this, &MainWindow::openCreateMedicineDialog);
    connect(ui->toggleProductListButton, &QPushButton::clicked, this, &MainWindow::toggleProductListDialog);
    connect(ui->toggleMedicineListButton, &QPushButton::clicked, this, &MainWindow::toggleMedicineListDialog);
    connect(ui->exitButton, &QPushButton::clicked, this, &MainWindow::close);
}

MainWindow::~MainWindow()
{
    qDeleteAll(products);
    products.clear();

    qDeleteAll(medicines);
    medicines.clear();

    delete ui;
}

void MainWindow::openCreateProductDialog()
{
    CreateProductDialog dialog(this);
    connect(&dialog, &CreateProductDialog::productCreated, this, &MainWindow::onProductCreated);
    dialog.exec();
}

void MainWindow::openCreateMedicineDialog()
{
    CreateMedicineDialog dialog(this);
    connect(&dialog, &CreateMedicineDialog::medicineCreated, this, &MainWindow::onMedicineCreated);
    dialog.exec();
}

void MainWindow::onProductCreated(Product *product)
{
    products.push_back(product);
    productListDialog->updateList(products);
}

void MainWindow::onMedicineCreated(Medicine *medicine)
{
    medicines.push_back(medicine);
    medicineListDialog->updateList(medicines);
}

void MainWindow::toggleProductListDialog()
{
    if (productListDialog->isVisible())
    {
        productListDialog->hide();
    }
    else
    {
        productListDialog->updateList(products);
        productListDialog->show();
        productListDialog->raise();
        productListDialog->activateWindow();
    }
}

void MainWindow::toggleMedicineListDialog()
{
    if (medicineListDialog->isVisible())
    {
        medicineListDialog->hide();
    }
    else
    {
        medicineListDialog->updateList(medicines);
        medicineListDialog->show();
        medicineListDialog->raise();
        medicineListDialog->activateWindow();
    }
}
