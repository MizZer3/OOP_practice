#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "createproductdialog.h"
#include "createmedicinedialog.h"

#include <QMessageBox>
#include <QDebug>
#include <stdexcept>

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
    try {
        if (!product) {
            throw std::invalid_argument("Отримано порожній вказівник Product");
        }
        if (!dbManager->inserIntoTable(*product)) {
            throw std::runtime_error(("Помилка збереження Product у БД: " + dbManager->lastError()).toStdString());
        }
        productListDialog->refreshTable();
        qDebug() << "Product saved and table refreshed";
    } catch (const std::exception &e) {
        qWarning() << e.what();
        QMessageBox::warning(this, "Помилка бази даних", QString::fromUtf8(e.what()));
    }
    delete product;
}

void MainWindow::onMedicineCreated(Medicine *medicine)
{
    try {
        if (!medicine) {
            throw std::invalid_argument("Отримано порожній вказівник Medicine");
        }
        if (!dbManager->inserIntoTable(*medicine)) {
            throw std::runtime_error(("Помилка збереження Medicine у БД: " + dbManager->lastError()).toStdString());
        }
        medicineListDialog->refreshTable();
        qDebug() << "Medicine saved and table refreshed";
    } catch (const std::exception &e) {
        qWarning() << e.what();
        QMessageBox::warning(this, "Помилка бази даних", QString::fromUtf8(e.what()));
    }
    delete medicine;
}

void MainWindow::toggleProductListDialog()
{
    try {
        if (!dbManager || !dbManager->getDB().isOpen()) {
            throw std::runtime_error("База даних не підключена для відображення таблиці Product");
        }
        if (productListDialog->isVisible()) {
            productListDialog->hide();
        } else {
            productListDialog->refreshTable();
            productListDialog->show();
            productListDialog->raise();
            productListDialog->activateWindow();
        }
    } catch (const std::exception &e) {
        qCritical() << e.what();
        QMessageBox::critical(this, "Помилка", QString::fromUtf8(e.what()));
    }
}

void MainWindow::toggleMedicineListDialog()
{
    try {
        if (!dbManager || !dbManager->getDB().isOpen()) {
            throw std::runtime_error("База даних не підключена для відображення таблиці Medicine");
        }
        if (medicineListDialog->isVisible()) {
            medicineListDialog->hide();
        } else {
            medicineListDialog->refreshTable();
            medicineListDialog->show();
            medicineListDialog->raise();
            medicineListDialog->activateWindow();
        }
    } catch (const std::exception &e) {
        qCritical() << e.what();
        QMessageBox::critical(this, "Помилка", QString::fromUtf8(e.what()));
    }
}
