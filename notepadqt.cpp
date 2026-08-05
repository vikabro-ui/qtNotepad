#include "notepadqt.h"
#include "ui_notepadqt.h"
#include "QFile"
#include "QFileDialog"
#include "QMessageBox"
#include "QFontDialog"
#include "QCloseEvent"
#include <QAction>
#include <QMenu>
#include <QClipboard>
#include <QPushButton>
#include <QApplication>
#include <QTabWidget>
#include <QVector>
#include <QTextEdit>
#include <QFileInfo>

Notepadqt::Notepadqt(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Notepadqt)
{
    ui->setupUi(this);

    tabWidget=new QTabWidget(this);
    tabWidget->setTabsClosable(true);
    connect(tabWidget,&QTabWidget::tabCloseRequested,this, &Notepadqt::closeTabByIndex);
    setCentralWidget(tabWidget);
    QPushButton *newTabBut=new QPushButton("+");
    newTabBut->setFixedSize(25,30);
    tabWidget->setCornerWidget(newTabBut, Qt::TopRightCorner);

    connect(newTabBut,&QPushButton::clicked, this, &Notepadqt::NewFile);


    connect(ui->actionSave_as, &QAction::triggered, this, &Notepadqt::save_as);
    connect(ui->actionSet_Font,&QAction::triggered, this, &Notepadqt::set_font);
    connect(ui->actionNew_window,&QAction::triggered, this, &Notepadqt::new_win);
    connect(ui->actionOpen,&QAction::triggered, this, &Notepadqt::open_file);
    connect(ui->actionSave,&QAction::triggered, this, &Notepadqt::save);
    connect(ui->actionNew_Tab,&QAction::triggered, this, &Notepadqt::newtab);

    ui->actionNew_Tab->setShortcut(QKeySequence::AddTab);
    ui->actionNew_window->setShortcut(Qt::CTRL | Qt::SHIFT | Qt::Key_N);
    ui->actionOpen->setShortcut(QKeySequence::Open);
    ui->actionSave->setShortcut(QKeySequence::Save);
    ui->actionSave_as->setShortcut(QKeySequence::SaveAs);
    ui->textEdit->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->textEdit, &QTextEdit::customContextMenuRequested, this, &Notepadqt::showContextMenu );

    addNewTab("Новый файл");
}
QTextEdit* Notepadqt::getCurrentTextedit()
{
    QWidget *current=tabWidget->currentWidget();
    if(current)
    {
        return qobject_cast<QTextEdit*>(current);
    }
    return nullptr;
}

QString Notepadqt::getCurrentFilePath()
{
    int index=tabWidget->currentIndex();
    if(index>=0 && index<openFiles.size())
    {
        return openFiles[index].FilePath;
    }
    return "";
}

void Notepadqt::setCurrentFilePath(const QString &path)
{
    int index = tabWidget->currentIndex();
    if (index >= 0 && index < openFiles.size()) {
        openFiles[index].FilePath = path;
        updateTabTitle(index);
    }
}
void Notepadqt::closeTabByIndex(int index)
{
    if(closeTabWithCheck(index))
    {
        tabWidget->removeTab(index);
        openFiles.remove(index);

    if(tabWidget->count()==0)
    {
        addNewTab("Новый файл");
    }
    }
}
void Notepadqt::updateTabTitle(int index)
{
    QString title=QFileInfo(openFiles[index].FilePath).fileName();
    if(title.isEmpty())
    {
        title="Новый файл";
    }
    if (openFiles[index].isModified) {
        title += " *";
    }

    tabWidget->setTabText(index, title);
}

bool Notepadqt::closeTabWithCheck(int index)
{
    if (openFiles[index].isModified) {
        QMessageBox::StandardButton reply = QMessageBox::question(
            this,
            "Сохранение",
            "Файл был изменен. Сохранить изменения?",
            QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel
            );

        if (reply == QMessageBox::Yes) {
            tabWidget->setCurrentIndex(index);
            save();
            if (openFiles[index].FilePath.isEmpty()) {
                return false;
            }
            return true;
        } else if (reply == QMessageBox::No) {
            return true;
        } else {
            return false;
        }
    }
    return true;
}
void Notepadqt::addNewTab(const QString &title)
{
    QTextEdit *textEdit = new QTextEdit(this);
    int index=tabWidget->addTab(textEdit, title);
    Fileinfo info;
        info.textEdit=textEdit;
    info.FilePath="";
    info.isModified=false;
    openFiles.insert(index, info);

   connect(textEdit, &QTextEdit::textChanged,[this, textEdit](){
        int ind=tabWidget->indexOf(textEdit);
        if(ind>=0 && ind<=openFiles.size())
            {
            if(!openFiles[ind].isModified){
                openFiles[ind].isModified=true;
            }
        }
    });

    connect(textEdit, &QTextEdit::customContextMenuRequested,this, &Notepadqt::showContextMenu);
    tabWidget->setCurrentIndex(index);
}

void Notepadqt::CloseFile()
{
    int index=tabWidget->currentIndex();
    if(index<0) return;
    if(closeTabWithCheck(index))
    {
        tabWidget->removeTab(index);
        openFiles.remove(index);
    }

}
Notepadqt::~Notepadqt()
{
    delete ui;
}
void Notepadqt::save()
{
    int index=tabWidget->currentIndex();
    if (index < 0 || index >= openFiles.size()) return;

    QString filePath=openFiles[index].FilePath;

    if (filePath.isEmpty()) {
        save_as();
        return;
    }

    QTextEdit *textEdit=getCurrentTextedit();
    if(!textEdit) return;
    QFile file (filePath);
   if (!file.open(QFile::WriteOnly | QFile::Text))
    {
        QMessageBox::warning(this,"Ошибка", "Не удается сохранить файл!"); return;
    }

    QTextStream out(&file);
    out<<textEdit->toPlainText();
    file.close();
}


void Notepadqt::save_as()
{
    QString file_name=QFileDialog::getSaveFileName(this, "Save as","", "Text File (*.txt);; All File");
    if(file_name.isEmpty())return;
    int index=tabWidget->currentIndex();
    if (index < 0 || index >= openFiles.size()) return;
    QTextEdit *textEdit = getCurrentTextedit();
    if (!textEdit) return;

    QFile file(file_name);
    if(!file.open (QFile::WriteOnly | QFile::Text ))
    {
        QMessageBox::warning(this,"Warning", "file refused to open" + file.errorString());
    }
    QTextStream out(&file);
    out<<textEdit->toPlainText();
    file.close();

    openFiles[index].FilePath=file_name;
    openFiles[index].isModified=false;
    updateTabTitle(index);
}

void Notepadqt::NewFile()
{
    addNewTab("Новый файл");
}


void Notepadqt::set_font()
{
    bool ok;
    QFont font_selected = QFontDialog::getFont(&ok, this);
    if (ok) {
        QTextEdit *textEdit = getCurrentTextedit();
        if (textEdit) {
            textEdit->setFont(font_selected);
        }
    }
}
void Notepadqt::new_win()
{
    new_wind=new Notepadqt;
    new_wind->show();

}

void Notepadqt::open_file()
{
    QString file_name = QFileDialog::getOpenFileName(
        this,
        "Открыть файл",
        "",
        "Text files (*.txt);;All files (*)"
        );

    if (file_name.isEmpty()) return;

    for (int i = 0; i < openFiles.size(); i++) {
        if (openFiles[i].FilePath == file_name) {
            tabWidget->setCurrentIndex(i);
            return;
        }
    }

    QFileInfo fileInfo(file_name);
    addNewTab(fileInfo.fileName());

    QTextEdit *textEdit = getCurrentTextedit();
    if (!textEdit) return;

    // Читаем файл
    QFile file(file_name);
    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл!");
        return;
    }

    QTextStream read_from_file(&file);
    QString content = read_from_file.readAll();
    file.close();

    textEdit->setPlainText(content);
    int index = tabWidget->currentIndex();
    openFiles[index].FilePath = file_name;
    openFiles[index].isModified = false;
    updateTabTitle(index);
}

void Notepadqt::closeEvent(QCloseEvent *event)
{

    for (int i = openFiles.size() - 1; i >= 0; i--) {

        if (openFiles[i].isModified) {

            tabWidget->setCurrentIndex(i);

            QMessageBox::StandardButton reply = QMessageBox::question(
                this,
                "Сохранение",
                QString("Файл '%1' был изменен. Сохранить?")
                    .arg(tabWidget->tabText(i).replace(" *", "")),
                QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel
                );

            if (reply == QMessageBox::Yes) {
                save();
                if (openFiles[i].FilePath.isEmpty()) {
                    event->ignore();
                    return;
                }
            } else if (reply == QMessageBox::Cancel) {
                event->ignore();
                return;
            }

        }
    }

    event->accept();
}

void Notepadqt::copy()
{
    ui->textEdit->copy();
}

void Notepadqt::cut()
{
    ui->textEdit->cut();
}

void Notepadqt::paste()
{
    ui->textEdit->paste();
}
void Notepadqt::showContextMenu(const QPoint &pos)
{
    QMenu *menu=new QMenu(this);

    QAction *cutAction=new QAction("Вырезать",this);
    QAction *copyAction=new QAction("Копировать",this);
    QAction *pasteAction=new QAction("Вставить",this);
    QAction *sellectAllAction=new QAction ("Выбрать всё",this);

    cutAction->setShortcut(QKeySequence::Cut);
    copyAction->setShortcut(QKeySequence::Copy);
    pasteAction->setShortcut(QKeySequence::Paste);
    sellectAllAction->setShortcut(QKeySequence::SelectAll);

    connect(cutAction, &QAction::triggered, this, &Notepadqt::cut);
    connect(copyAction, &QAction::triggered, this, &Notepadqt::copy);
    connect(pasteAction, &QAction::triggered, this, &Notepadqt::paste);
    connect(sellectAllAction, &QAction::triggered, this, &Notepadqt::selectAll);

    menu->addAction(cutAction);
    menu->addAction(copyAction);
    menu->addAction(pasteAction);
    menu->addAction(sellectAllAction);

    bool hasSelection=ui->textEdit->textCursor().hasSelection();
    cutAction->setEnabled(hasSelection);
    copyAction->setEnabled(hasSelection);
    sellectAllAction->setEnabled(true);

    QClipboard *clipboard=QApplication::clipboard();
    pasteAction->setEnabled(!clipboard->text().isEmpty());

    menu->exec(ui->textEdit->mapToGlobal(pos));
    delete menu;
}

void Notepadqt::newtab()
{
    addNewTab("Новый файл");
}
void Notepadqt::selectAll()
{
    QTextEdit *textEdit=getCurrentTextedit();
    if(textEdit)
    {
        textEdit->selectAll();
    }

}