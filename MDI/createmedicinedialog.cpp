#include "createmedicinedialog.h"
#include "ui_createmedicinedialog.h"

#include <QMessageBox>
#include <QDebug>
#include <stdexcept>

CreateMedicineDialog::CreateMedicineDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::CreateMedicineDialog)
{
    ui->setupUi(this);
    setModal(true);

    connect(ui->createButton, &QPushButton::clicked, this, &CreateMedicineDialog::onCreateClicked);
    connect(ui->cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

CreateMedicineDialog::~CreateMedicineDialog()
{
    delete ui;
}

void CreateMedicineDialog::onCreateClicked()
{
    try {
        QString idText = ui->idLineEdit->text().trimmed();
        QString nameText = ui->nameLineEdit->text().trimmed();
        QString manufacturerText = ui->manufacturerLineEdit->text().trimmed();
        QString priceText = ui->priceLineEdit->text().trimmed();
        QString storageText = ui->storagePeriodLineEdit->text().trimmed();
        QString ingredientsText = ui->ingredientsLineEdit->text().trimmed();
        bool prescriptionNeed = ui->prescriptionCheckBox->isChecked();

        if (idText.isEmpty() || nameText.isEmpty() || manufacturerText.isEmpty() ||
            priceText.isEmpty() || storageText.isEmpty() || ingredientsText.isEmpty())
        {
            throw std::invalid_argument("Потрібно заповнити усі обов'язкові поля!");
        }

        bool idOk = false;
        bool priceOk = false;

        int id = idText.toInt(&idOk);
        double price = priceText.replace(',', '.').toDouble(&priceOk);

        if (!idOk || !priceOk) {
            throw std::invalid_argument("Поля «ID» та «Ціна» мають містити коректні числа!");
        }

        if (price < 0) {
            throw std::invalid_argument("Ціна не може бути від'ємною!");
        }

        Medicine *medicine = new Medicine(
            id,
            nameText.toStdString(),
            manufacturerText.toStdString(),
            price,
            storageText.toStdString(),
            prescriptionNeed,
            ingredientsText.toStdString()
        );

        emit medicineCreated(medicine);
        accept();
    } catch (const std::invalid_argument &e) {
        qWarning() << "CreateMedicineDialog validation error:" << e.what();
        QMessageBox::warning(this, "Помилка вводу", QString::fromUtf8(e.what()));
    } catch (const std::exception &e) {
        qCritical() << "CreateMedicineDialog error:" << e.what();
        QMessageBox::critical(this, "Помилка", QString::fromUtf8(e.what()));
    }
}
