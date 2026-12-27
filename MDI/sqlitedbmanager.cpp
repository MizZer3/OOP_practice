#include "sqlitedbmanager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

SqliteDBManager::SqliteDBManager()
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(DATABASE_NAME);
}

SqliteDBManager::~SqliteDBManager()
{
    closeDataBase();
}

void SqliteDBManager::connectToDataBase()
{
    if (db.open())
    {
        createTables();
    }
    else
    {
        qDebug() << "Database connection failed:" << db.lastError().text();
    }
}

void SqliteDBManager::closeDataBase()
{
    if (db.isOpen())
    {
        db.close();
    }
}

QSqlDatabase SqliteDBManager::getDB()
{
    return db;
}

bool SqliteDBManager::createTables()
{
    QSqlQuery query(db);

    const QString productsSql =
        "CREATE TABLE IF NOT EXISTS " TABLE_PRODUCTS " ("
        "id INTEGER PRIMARY KEY, "
        "name TEXT NOT NULL, "
        "manufacturer TEXT NOT NULL, "
        "price REAL NOT NULL, "
        "storage_period TEXT NOT NULL, "
        "amount INTEGER NOT NULL, "
        "composition TEXT NOT NULL"
        ")";

    if (!query.exec(productsSql))
    {
        qDebug() << "Error creating table" << TABLE_PRODUCTS << ":" << query.lastError().text();
        return false;
    }

    const QString medicinesSql =
        "CREATE TABLE IF NOT EXISTS " TABLE_MEDICINES " ("
        "id INTEGER PRIMARY KEY, "
        "name TEXT NOT NULL, "
        "manufacturer TEXT NOT NULL, "
        "price REAL NOT NULL, "
        "storage_period TEXT NOT NULL, "
        "prescription_need INTEGER NOT NULL, "
        "active_ingredients TEXT NOT NULL"
        ")";

    if (!query.exec(medicinesSql))
    {
        qDebug() << "Error creating table" << TABLE_MEDICINES << ":" << query.lastError().text();
        return false;
    }

    return true;
}

bool SqliteDBManager::inserIntoTable(const Product &product)
{
    if (!db.isOpen())
        return false;

    QSqlQuery query(db);
    query.prepare(
        "INSERT INTO " TABLE_PRODUCTS
        " (id, name, manufacturer, price, storage_period, amount, composition) "
        "VALUES (:id, :name, :manufacturer, :price, :storage_period, :amount, :composition)"
    );
    query.bindValue(":id", product.getId());
    query.bindValue(":name", QString::fromStdString(product.getName()));
    query.bindValue(":manufacturer", QString::fromStdString(product.getManufacturer()));
    query.bindValue(":price", product.getPrice());
    query.bindValue(":storage_period", QString::fromStdString(product.getStoragePeriod()));
    query.bindValue(":amount", product.getAmount());
    query.bindValue(":composition", QString::fromStdString(product.getComposition()));

    if (!query.exec())
    {
        qDebug() << "Error inserting into" << TABLE_PRODUCTS << ":" << query.lastError().text();
        return false;
    }
    return true;
}

bool SqliteDBManager::inserIntoTable(const Medicine &medicine)
{
    if (!db.isOpen())
        return false;

    QSqlQuery query(db);
    query.prepare(
        "INSERT INTO " TABLE_MEDICINES
        " (id, name, manufacturer, price, storage_period, prescription_need, active_ingredients) "
        "VALUES (:id, :name, :manufacturer, :price, :storage_period, :prescription_need, :active_ingredients)"
    );
    query.bindValue(":id", medicine.getId());
    query.bindValue(":name", QString::fromStdString(medicine.getName()));
    query.bindValue(":manufacturer", QString::fromStdString(medicine.getManufacturer()));
    query.bindValue(":price", medicine.getPrice());
    query.bindValue(":storage_period", QString::fromStdString(medicine.getStoragePeriod()));
    query.bindValue(":prescription_need", medicine.getPrescriptionNeed() ? 1 : 0);
    query.bindValue(":active_ingredients", QString::fromStdString(medicine.getActiveIngredients()));

    if (!query.exec())
    {
        qDebug() << "Error inserting into" << TABLE_MEDICINES << ":" << query.lastError().text();
        return false;
    }
    return true;
}
