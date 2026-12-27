#include "createproductdialog.h"
#include "ui_createproductdialog.h"

#include <QMessageBox>

CreateProductDialog::CreateProductDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::CreateProductDialog)
{
    ui->setupUi(this);
    setModal(true);

    connect(ui->createButton, &QPushButton::clicked, this, &CreateProductDialog::onCreateClicked);
    connect(ui->cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

CreateProductDialog::~CreateProductDialog()
{
    delete ui;
}

void CreateProductDialog::onCreateClicked()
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

    Product *product = new Product(
        id,
        nameText.toStdString(),
        manufacturerText.toStdString(),
        price,
        storageText.toStdString(),
        amount,
        compositionText.toStdString()
    );

    emit productCreated(product);
    accept();
}
