QT += widgets sql

CONFIG += c++17

SOURCES += \
    Base.cpp \
    Medicine.cpp \
    Product.cpp \
    sqlitedbmanager.cpp \
    createproductdialog.cpp \
    createmedicinedialog.cpp \
    productlistdialog.cpp \
    medicinelistdialog.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    Base.h \
    Medicine.h \
    Product.h \
    sqlitedbmanager.h \
    createproductdialog.h \
    createmedicinedialog.h \
    productlistdialog.h \
    medicinelistdialog.h \
    mainwindow.h

FORMS += \
    createproductdialog.ui \
    createmedicinedialog.ui \
    productlistdialog.ui \
    medicinelistdialog.ui \
    mainwindow.ui
