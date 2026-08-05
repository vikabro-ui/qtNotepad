#ifndef NOTEPADQT_H
#define NOTEPADQT_H

#include <QMainWindow>
#include <QTextEdit>
#include <QCloseEvent>
QT_BEGIN_NAMESPACE
namespace Ui {
class Notepadqt;
}
QT_END_NAMESPACE

class Notepadqt : public QMainWindow
{
    Q_OBJECT

public:
    explicit Notepadqt(QWidget *parent = nullptr);
    ~Notepadqt() override;
    void save_as();
    void set_font();
    void new_win();
    void open_file();
    void save();
    void closeEvent(QCloseEvent *event) override;

    void showContextMenu(const QPoint &pos);
    void cut();
    void copy();
    void paste();

    void NewFile();
    void CloseFile();
    void closeTabByIndex(int index);
    void selectAll();
    void newtab();

private:

    struct Fileinfo
    {
        QTextEdit *textEdit;
        QString FilePath;
        bool isModified;

    };

    Ui::Notepadqt *ui;
    Notepadqt *new_wind;
    QString current;

    QTextEdit *getCurrentTextedit();
    QString getCurrentFilePath();
    void setCurrentFilePath(const QString &path);
    void addNewTab(const QString &title="Новый файл");
    void updateTabTitle(int index);
    bool closeTabWithCheck(int index);
    QTabWidget *tabWidget;
    QVector<Fileinfo> openFiles;


};
#endif // NOTEPADQT_H
