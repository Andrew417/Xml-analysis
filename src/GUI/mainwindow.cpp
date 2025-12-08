#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QIcon>
#include "linenumbertextedit.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowIcon(QIcon("resources/icons/logo.png"));            // app icon
    fixingLineNumberToWidget();                                  // Ensure inputTextfield is our LineNumberTextEdit even if Designer changed the widget.
    ui->inputTextfield->setLineWrapMode(QPlainTextEdit::NoWrap); // Enable horizontal scrolling (no wrapping)

    connect(ui->openFileBtn, &QPushButton::clicked, this, &MainWindow::onOpenFile);
    connect(ui->saveFileBtn, &QPushButton::clicked, this, &MainWindow::onSaveFile);
    connect(ui->minifyBtn, &QPushButton::clicked, this, &MainWindow::onMinify);
    connect(ui->exportBtn, &QPushButton::clicked, this, &MainWindow::onExport);
}

void MainWindow::fixingLineNumberToWidget()
{
    QWidget *oldWidget = ui->inputTextfield;
    if (QString(oldWidget->metaObject()->className()) != "LineNumberTextEdit")
    {
        LineNumberTextEdit *editor = new LineNumberTextEdit(oldWidget->parentWidget());
        editor->setGeometry(oldWidget->geometry());
        editor->setObjectName(oldWidget->objectName());
        editor->setFont(oldWidget->font());
        if (QPlainTextEdit *pte = qobject_cast<QPlainTextEdit *>(oldWidget))
        {
            editor->setPlainText(pte->toPlainText());
            editor->setReadOnly(pte->isReadOnly());
        }
        else if (QTextEdit *te = qobject_cast<QTextEdit *>(oldWidget))
        {
            editor->setPlainText(te->toPlainText());
            editor->setReadOnly(te->isReadOnly());
        }
        ui->inputTextfield = editor;
        oldWidget->hide();
        oldWidget->deleteLater();
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onOpenFile()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Open XML File", "", "XML Files (*.xml);;All Files (*)");
    if (fileName.isEmpty())
        return;

    QFile file(fileName);
    if (file.open(QFile::ReadOnly | QFile::Text))
    {
        QTextStream in(&file);
        ui->inputTextfield->setPlainText(in.readAll());
        file.close();
    }
}

void MainWindow::onSaveFile()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Save XML File", "", "XML Files (*.xml);;All Files (*)");
    if (fileName.isEmpty())
        return;

    QFile file(fileName);
    if (!file.open(QFile::WriteOnly | QFile::Text))
        return;

    QTextStream out(&file);
    out << ui->inputTextfield->toPlainText();
    file.close();
}

void MainWindow::onMinify()
{
    // Convert QString to std::string
    std::string input = ui->inputTextfield->toPlainText().toUtf8().constData();
    std::string output = minifyXML(input);

    // Convert back std::string to QString
    QString qOutput = QString::fromUtf8(output.c_str());
    ui->outputTextfield->setPlainText(qOutput);
}

void MainWindow::onExport()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Save XML File", "", "XML Files (*.xml);;All Files (*)");
    if (fileName.isEmpty())
        return;

    QFile file(fileName);
    if (!file.open(QFile::WriteOnly | QFile::Text))
        return;

    QTextStream out(&file);
    out << ui->outputTextfield->toPlainText();
    file.close();
}