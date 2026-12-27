#include "createproductdialog.h"
#include "ui_createproductdialog.h"

#include <QMessageBox>
#include <QDebug>
#include <stdexcept>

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
    try {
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
            throw std::invalid_argument("Потрібно заповнити усі обов'язкові поля!");
        }

        bool idOk = false;
        bool priceOk = false;
        bool amountOk = false;

        int id = idText.toInt(&idOk);
        double price = priceText.replace(',', '.').toDouble(&priceOk);
        int amount = amountText.toInt(&amountOk);

        if (!idOk || !priceOk || !amountOk) {
            throw std::invalid_argument("Поля «ID», «Ціна» та «Кількість» мають містити коректні числа!");
        }

        if (price < 0 || amount < 0) {
            throw std::invalid_argument("Ціна та кількість не можуть бути від'ємними!");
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
    } catch (const std::invalid_argument &e) {
        qWarning() << "CreateProductDialog validation error:" << e.what();
        QMessageBox::warning(this, "Помилка вводу", QString::fromUtf8(e.what()));
    } catch (const std::exception &e) {
        qCritical() << "CreateProductDialog error:" << e.what();
        QMessageBox::critical(this, "Помилка", QString::fromUtf8(e.what()));
    }
}
