#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "createproductdialog.h"
#include "createmedicinedialog.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , dbManager(new SqliteDBManager())
    , productListDialog(nullptr)
    , medicineListDialog(nullptr)
{
    ui->setupUi(this);

    dbManager->connectToDataBase();

    productListDialog = new ProductListDialog(dbManager->getDB(), this);
    medicineListDialog = new MedicineListDialog(dbManager->getDB(), this);

    connect(ui->createProductButton, &QPushButton::clicked, this, &MainWindow::openCreateProductDialog);
    connect(ui->createMedicineButton, &QPushButton::clicked, this, &MainWindow::openCreateMedicineDialog);
    connect(ui->toggleProductListButton, &QPushButton::clicked, this, &MainWindow::toggleProductListDialog);
    connect(ui->toggleMedicineListButton, &QPushButton::clicked, this, &MainWindow::toggleMedicineListDialog);
    connect(ui->exitButton, &QPushButton::clicked, this, &MainWindow::close);
}

MainWindow::~MainWindow()
{
    delete dbManager;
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
    if (product)
    {
        dbManager->inserIntoTable(*product);
        productListDialog->refreshTable();
        delete product;
    }
}

void MainWindow::onMedicineCreated(Medicine *medicine)
{
    if (medicine)
    {
        dbManager->inserIntoTable(*medicine);
        medicineListDialog->refreshTable();
        delete medicine;
    }
}

void MainWindow::toggleProductListDialog()
{
    if (productListDialog->isVisible())
    {
        productListDialog->hide();
    }
    else
    {
        productListDialog->refreshTable();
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
        medicineListDialog->refreshTable();
        medicineListDialog->show();
        medicineListDialog->raise();
        medicineListDialog->activateWindow();
    }
}
