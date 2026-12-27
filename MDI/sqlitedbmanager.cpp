#include "sqlitedbmanager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <stdexcept>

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
    try {
        if (!db.open()) {
            throw std::runtime_error(("Не вдалося відкрити базу даних: " + db.lastError().text()).toStdString());
        }
        qInfo() << "Connected to database:" << DATABASE_NAME;
        if (!createTables()) {
            throw std::runtime_error(("Не вдалося створити таблиці: " + m_lastError).toStdString());
        }
    } catch (const std::exception &e) {
        m_lastError = QString::fromUtf8(e.what());
        qCritical() << "Database connection error:" << m_lastError;
    } catch (...) {
        m_lastError = "Невідома помилка підключення до БД";
        qFatal("Unknown fatal error in connectToDataBase()");
    }
}

void SqliteDBManager::closeDataBase()
{
    if (db.isOpen())
    {
        db.close();
        qInfo() << "Database closed";
    }
}

QSqlDatabase SqliteDBManager::getDB()
{
    return db;
}

QString SqliteDBManager::lastError() const
{
    return m_lastError;
}

bool SqliteDBManager::createTables()
{
    try {
        if (!db.isOpen()) {
            throw std::runtime_error("База даних не відкрита");
        }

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

        if (!query.exec(productsSql)) {
            throw std::runtime_error(query.lastError().text().toStdString());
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

        if (!query.exec(medicinesSql)) {
            throw std::runtime_error(query.lastError().text().toStdString());
        }

        m_lastError.clear();
        qDebug() << "Database tables checked/created successfully";
        return true;
    } catch (const std::exception &e) {
        m_lastError = QString::fromUtf8(e.what());
        qCritical() << "createTables error:" << m_lastError;
        return false;
    }
}

bool SqliteDBManager::inserIntoTable(const Product &product)
{
    try {
        if (!db.isOpen()) {
            throw std::runtime_error("База даних не відкрита");
        }

        QSqlQuery query(db);
        if (!query.prepare(
                "INSERT INTO " TABLE_PRODUCTS
                " (id, name, manufacturer, price, storage_period, amount, composition) "
                "VALUES (:id, :name, :manufacturer, :price, :storage_period, :amount, :composition)"))
        {
            throw std::runtime_error(query.lastError().text().toStdString());
        }

        query.bindValue(":id", product.getId());
        query.bindValue(":name", QString::fromStdString(product.getName()));
        query.bindValue(":manufacturer", QString::fromStdString(product.getManufacturer()));
        query.bindValue(":price", product.getPrice());
        query.bindValue(":storage_period", QString::fromStdString(product.getStoragePeriod()));
        query.bindValue(":amount", product.getAmount());
        query.bindValue(":composition", QString::fromStdString(product.getComposition()));

        if (!query.exec()) {
            throw std::runtime_error(query.lastError().text().toStdString());
        }

        m_lastError.clear();
        qDebug() << "Product inserted into DB, ID =" << product.getId();
        return true;
    } catch (const std::exception &e) {
        m_lastError = QString::fromUtf8(e.what());
        qWarning() << "Insert Product failed:" << m_lastError;
        return false;
    }
}

bool SqliteDBManager::inserIntoTable(const Medicine &medicine)
{
    try {
        if (!db.isOpen()) {
            throw std::runtime_error("База даних не відкрита");
        }

        QSqlQuery query(db);
        if (!query.prepare(
                "INSERT INTO " TABLE_MEDICINES
                " (id, name, manufacturer, price, storage_period, prescription_need, active_ingredients) "
                "VALUES (:id, :name, :manufacturer, :price, :storage_period, :prescription_need, :active_ingredients)"))
        {
            throw std::runtime_error(query.lastError().text().toStdString());
        }

        query.bindValue(":id", medicine.getId());
        query.bindValue(":name", QString::fromStdString(medicine.getName()));
        query.bindValue(":manufacturer", QString::fromStdString(medicine.getManufacturer()));
        query.bindValue(":price", medicine.getPrice());
        query.bindValue(":storage_period", QString::fromStdString(medicine.getStoragePeriod()));
        query.bindValue(":prescription_need", medicine.getPrescriptionNeed() ? 1 : 0);
        query.bindValue(":active_ingredients", QString::fromStdString(medicine.getActiveIngredients()));

        if (!query.exec()) {
            throw std::runtime_error(query.lastError().text().toStdString());
        }

        m_lastError.clear();
        qDebug() << "Medicine inserted into DB, ID =" << medicine.getId();
        return true;
    } catch (const std::exception &e) {
        m_lastError = QString::fromUtf8(e.what());
        qWarning() << "Insert Medicine failed:" << m_lastError;
        return false;
    }
}
