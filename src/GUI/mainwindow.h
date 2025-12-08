#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "../core/level1/minify.h"

QT_BEGIN_NAMESPACE
namespace Ui
{
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    void fixingLineNumberToWidget();
    ~MainWindow();

private slots:
    void onOpenFile();
    void onSaveFile();
    void onMinify();
    void onExport();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
