#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , product(nullptr)
{
    ui->setupUi(this);

    connect(ui->createButton, &QPushButton::clicked, this, &MainWindow::createObject);
    connect(ui->actionCreate, &QAction::triggered, this, &MainWindow::createObject);
    connect(ui->actionShow, &QAction::triggered, this, &MainWindow::showObject);
    connect(ui->actionExit, &QAction::triggered, this, &QMainWindow::close);
}

MainWindow::~MainWindow()
{
    delete product;
    delete ui;
}

void MainWindow::createObject()
{
    QString idText = ui->idLineEdit->text().trimmed();
    QString nameText = ui->nameLineEdit->text().trimmed();
    QString manufacturerText = ui->manufacturerLineEdit->text().trimmed();
    QString priceText = ui->priceLineEdit->text().trimmed();
    QString storageText = ui->storagePeriodLineEdit->text().trimmed();
    QString amountText = ui->amountLineEdit->text().trimmed();
    QString compositionText = ui->compositionLineEdit->text().trimmed();

    if (idText.isEmpty() || nameText.isEmpty() || manufacturerText.isEmpty() ||
        priceText.isEmpty() || storageText.isEmpty() || amountText.isEmpty() ||
        compositionText.isEmpty())
    {
        QMessageBox::warning(this, "Помилка", "Потрібно заповнити усі обов'язкові поля!");
        return;
    }

    bool idOk = false;
    bool priceOk = false;
    bool amountOk = false;

    int id = idText.toInt(&idOk);
    double price = priceText.replace(',', '.').toDouble(&priceOk);
    int amount = amountText.toInt(&amountOk);

    if (!idOk || !priceOk || !amountOk)
    {
        QMessageBox::warning(this, "Помилка", "Поля «ID», «Ціна» та «Кількість» мають містити коректні числа!");
        return;
    }

    delete product;
    product = new Product(
        id,
        nameText.toStdString(),
        manufacturerText.toStdString(),
        price,
        storageText.toStdString(),
        amount,
        compositionText.toStdString()
    );

    QMessageBox::information(
        this,
        "Об'єкт створено",
        "Новий об'єкт успішно створено!\n\n" + QString::fromStdString(product->toString())
    );
}

void MainWindow::showObject()
{
    if (product == nullptr)
    {
        QMessageBox::warning(this, "Увага", "Об'єкт ще не створено!");
        return;
    }

    QMessageBox::information(
        this,
        "Створений об'єкт",
        QString::fromStdString(product->toString())
    );
}
