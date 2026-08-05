/********************************************************************************
** Form generated from reading UI file 'notepadqt.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_NOTEPADQT_H
#define UI_NOTEPADQT_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Notepadqt
{
public:
    QAction *actionSave_as;
    QAction *actionSet_Font;
    QAction *actionNew_window;
    QAction *actionOpen;
    QAction *actionSave;
    QAction *actionNew_Tab;
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QTextEdit *textEdit;
    QMenuBar *menubar;
    QMenu *menuFile;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *Notepadqt)
    {
        if (Notepadqt->objectName().isEmpty())
            Notepadqt->setObjectName("Notepadqt");
        Notepadqt->resize(516, 422);
        actionSave_as = new QAction(Notepadqt);
        actionSave_as->setObjectName("actionSave_as");
        QIcon icon(QIcon::fromTheme(QIcon::ThemeIcon::DocumentSave));
        actionSave_as->setIcon(icon);
        actionSet_Font = new QAction(Notepadqt);
        actionSet_Font->setObjectName("actionSet_Font");
        QIcon icon1(QIcon::fromTheme(QIcon::ThemeIcon::FormatTextBold));
        actionSet_Font->setIcon(icon1);
        actionNew_window = new QAction(Notepadqt);
        actionNew_window->setObjectName("actionNew_window");
        QIcon icon2(QIcon::fromTheme(QIcon::ThemeIcon::DocumentNew));
        actionNew_window->setIcon(icon2);
        actionOpen = new QAction(Notepadqt);
        actionOpen->setObjectName("actionOpen");
        QIcon icon3(QIcon::fromTheme(QIcon::ThemeIcon::DocumentOpen));
        actionOpen->setIcon(icon3);
        actionSave = new QAction(Notepadqt);
        actionSave->setObjectName("actionSave");
        actionNew_Tab = new QAction(Notepadqt);
        actionNew_Tab->setObjectName("actionNew_Tab");
        QIcon icon4(QIcon::fromTheme(QIcon::ThemeIcon::AppointmentNew));
        actionNew_Tab->setIcon(icon4);
        centralwidget = new QWidget(Notepadqt);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        textEdit = new QTextEdit(centralwidget);
        textEdit->setObjectName("textEdit");

        verticalLayout->addWidget(textEdit);

        Notepadqt->setCentralWidget(centralwidget);
        menubar = new QMenuBar(Notepadqt);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 516, 25));
        menuFile = new QMenu(menubar);
        menuFile->setObjectName("menuFile");
        Notepadqt->setMenuBar(menubar);
        statusbar = new QStatusBar(Notepadqt);
        statusbar->setObjectName("statusbar");
        Notepadqt->setStatusBar(statusbar);

        menubar->addAction(menuFile->menuAction());
        menuFile->addAction(actionSave);
        menuFile->addAction(actionSave_as);
        menuFile->addAction(actionNew_window);
        menuFile->addAction(actionOpen);
        menuFile->addAction(actionNew_Tab);
        menuFile->addAction(actionSet_Font);

        retranslateUi(Notepadqt);

        QMetaObject::connectSlotsByName(Notepadqt);
    } // setupUi

    void retranslateUi(QMainWindow *Notepadqt)
    {
        Notepadqt->setWindowTitle(QCoreApplication::translate("Notepadqt", "Notepadqt", nullptr));
        actionSave_as->setText(QCoreApplication::translate("Notepadqt", "Save as", nullptr));
        actionSet_Font->setText(QCoreApplication::translate("Notepadqt", "Set Font", nullptr));
        actionNew_window->setText(QCoreApplication::translate("Notepadqt", "New window", nullptr));
        actionOpen->setText(QCoreApplication::translate("Notepadqt", "Open ", nullptr));
        actionSave->setText(QCoreApplication::translate("Notepadqt", "Save", nullptr));
        actionNew_Tab->setText(QCoreApplication::translate("Notepadqt", "New Tab", nullptr));
        menuFile->setTitle(QCoreApplication::translate("Notepadqt", "File", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Notepadqt: public Ui_Notepadqt {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_NOTEPADQT_H
