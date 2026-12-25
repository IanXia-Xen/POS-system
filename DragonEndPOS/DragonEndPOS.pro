QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

INCLUDEPATH += $$PWD

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    applicationcontrol/applicationcontrol.cpp \
    applicationcontrol/cancelordercontrol.cpp \
    applicationcontrol/cashiersessioncontrol.cpp \
    applicationcontrol/changedetailscontrol.cpp \
    applicationcontrol/completeordercontrol.cpp \
    applicationcontrol/managersessioncontrol.cpp \
    applicationcontrol/markorderpickedupcontrol.cpp \
    applicationcontrol/setmenuitempricecontrol.cpp \
    interface/administratorpage.cpp \
    interface/cashierpage.cpp \
    interface/completedorderelement.cpp \
    interface/kitchenstaffpage.cpp \
    interface/managerpage.cpp \
    interface/menuitempriceholder.cpp \
    interface/orderqueueelement.cpp \
    interface/userheader.cpp \
    storage/customeraccount.cpp \
    applicationcontrol/customersessioncontrol.cpp \
    storage/kitchenstaffaccount.cpp \
    applicationcontrol/kitchenstaffsessioncontrol.cpp \
    applicationcontrol/logincontrol.cpp \
    interface/loginpage.cpp \
    applicationcontrol/logoutcontrol.cpp \
    main.cpp \
    interface/mainwindow.cpp \
    storage/menuitem.cpp \
    storage/order.cpp \
    applicationcontrol/placeonlineordercontrol.cpp \
    applicationcontrol/storagecontrol.cpp \
    storage/useraccount.cpp \
    storage/administratoraccount.cpp \
    storage/manageraccount.cpp \
    storage/cashieraccount.cpp \
    applicationcontrol/usersessioncontrol.cpp \
    storage/orderqueue.cpp \
    storage/storagemanager.cpp

HEADERS += \
    applicationcontrol/applicationcontrol.h \
    applicationcontrol/cancelordercontrol.h \
    applicationcontrol/cashiersessioncontrol.h \
    applicationcontrol/changedetailscontrol.h \
    applicationcontrol/completeordercontrol.h \
    applicationcontrol/managersessioncontrol.h \
    applicationcontrol/markorderpickedupcontrol.h \
    applicationcontrol/setmenuitempricecontrol.h \
    interface/administratorpage.h \
    interface/cashierpage.h \
    interface/completedorderelement.h \
    interface/kitchenstaffpage.h \
    interface/managerpage.h \
    interface/menuitempriceholder.h \
    interface/orderqueueelement.h \
    interface/userheader.h \
    storage/customeraccount.h \
    applicationcontrol/customersessioncontrol.h \
    storage/kitchenstaffaccount.h \
    applicationcontrol/kitchenstaffsessioncontrol.h \
    applicationcontrol/logincontrol.h \
    interface/loginpage.h \
    applicationcontrol/logoutcontrol.h \
    interface/mainwindow.h \
    storage/menuitem.h \
    storage/order.h \
    applicationcontrol/placeonlineordercontrol.h \
    applicationcontrol/storagecontrol.h \
    typedefs.h \
    storage/useraccount.h \
    storage/administratoraccount.h \
    storage/manageraccount.h \
    storage/cashieraccount.h \
    applicationcontrol/usersessioncontrol.h \
    storage/orderqueue.h \
    storage/storagemanager.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

SOURCES += \
    interface/customerpage.cpp \
    interface/menuitemholder.cpp\
    interface/cartpage.cpp \
    interface/checkoutpage.cpp \
    interface/accountpage.cpp \
    interface/customerdash.cpp \

HEADERS += \
    interface/customerpage.h \
    interface/menuitemholder.h \
    interface/cartpage.h \
    interface/checkoutpage.h \
    interface/accountpage.h \
    interface/customerdash.h \

RESOURCES += resources/resources.qrc

copydb.commands =  test -f $$OUT_PWD/dragonEndPOS.sqlite3 || cp $$PWD/dragonEndPOS.sqlite3 $$OUT_PWD
QMAKE_EXTRA_TARGETS += copydb
PRE_TARGETDEPS += copydb
