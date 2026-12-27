#include "createmedicinedialog.h"
#include "ui_createmedicinedialog.h"

#include <QMessageBox>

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
        QMessageBox::warning(this, "Помилка", "Потрібно заповнити усі обов'язкові поля!");
        return;
    }

    bool idOk = false;
    bool priceOk = false;

    int id = idText.toInt(&idOk);
    double price = priceText.replace(',', '.').toDouble(&priceOk);

    if (!idOk || !priceOk)
    {
        QMessageBox::warning(this, "Помилка", "Поля «ID» та «Ціна» мають містити коректні числа!");
        return;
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
}
