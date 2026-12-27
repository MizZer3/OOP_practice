#ifndef SQLITEDBMANAGER_H
#define SQLITEDBMANAGER_H

#include <QSqlDatabase>
#include <QString>
#include "Product.h"
#include "Medicine.h"

#define DATABASE_NAME "db.sqlite"
#define TABLE_PRODUCTS "products"
#define TABLE_MEDICINES "medicines"

class SqliteDBManager
{
public:
    SqliteDBManager();
    ~SqliteDBManager();

    void connectToDataBase();
    void closeDataBase();
    QSqlDatabase getDB();
    QString lastError() const;

    bool createTables();
    bool inserIntoTable(const Product &product);
    bool inserIntoTable(const Medicine &medicine);

private:
    QSqlDatabase db;
    QString m_lastError;
};

#endif // SQLITEDBMANAGER_H
