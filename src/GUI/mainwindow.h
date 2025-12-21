#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "../core/level1/minify.h"

// Formatting and JSON conversion utilities
#include "../core/level1/format.h"
#include "../core/level1/xml_to_json.h"
#include "../core/parser.h"
#include "../core/tokenizer.h"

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
    void onFormat();
    void onXmlToJson();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
