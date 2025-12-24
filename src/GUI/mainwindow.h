#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include "../core/level1/minify.h"

#include <string>

// Formatting and JSON conversion utilities
#include "../core/level1/format.h"
#include "../core/level1/xml_to_json.h"
#include "../core/level1/compression.h"
#include "../core/level1/fix.h"
#include "../core/level1/verify.h"
#include "../core/level2/graph.h"
#include "../core/level2/network_analysis.h"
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
    void onCompress();
    void onDecompress();
    void onFix();
    void onVerify();
    void onGraph();
    void onSearch();
    void onSuggestFollowers();
    void onVisualizeGraph();
    void onAnalysisSelectionChanged(int index);
    void onMutual();
    void onClearOutput();

private:
    Ui::MainWindow *ui;
    std::string lastCompPath;
};
#endif // MAINWINDOW_H
