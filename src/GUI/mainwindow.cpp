#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QFileDialog>
#include <QFile>
#include <QIcon>
#include <QTextStream>
#include <vector>
#include "linenumbertextedit.h"

using std::string;
using std::vector;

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
    connect(ui->formatterBtn, &QPushButton::clicked, this, &MainWindow::onFormat);
    connect(ui->toJsonBtn, &QPushButton::clicked, this, &MainWindow::onXmlToJson);
    connect(ui->compressionBtn, &QPushButton::clicked, this, &MainWindow::onCompress);
    connect(ui->fixerBtn, &QPushButton::clicked, this, &MainWindow::onFix);
    connect(ui->graphBtn, &QPushButton::clicked, this, &MainWindow::onGraph);
    connect(ui->searchBtn, &QPushButton::clicked, this, &MainWindow::onSearch);
    connect(ui->formatterBtn, &QPushButton::clicked, this, &MainWindow::onFormat);
    connect(ui->toJsonBtn, &QPushButton::clicked, this, &MainWindow::onXmlToJson);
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
    std::string input = ui->inputTextfield->toPlainText().toStdString();
    std::string output = minifyXML(input);

    // Convert back std::string to QString
    QString qOutput = QString::fromUtf8(output.c_str());
    ui->outputTextfield->setPlainText(qOutput);
}

void MainWindow::onFormat()
{
    string input = ui->inputTextfield->toPlainText().toStdString();
    string formatted = XmlFormatter::formatXmlString(input);
    ui->outputTextfield->setPlainText(QString::fromUtf8(formatted.c_str()));
}

void MainWindow::onXmlToJson()
{
    string input = ui->inputTextfield->toPlainText().toStdString();

    Tokenizer tokenizer(input);
    vector<Token> tokens = tokenizer.getOutputVector();
    Parser parser(tokens);
    NodeClass *root = parser.parse();

    if (!root)
    {
        ui->outputTextfield->setPlainText("Unable to parse XML input.");
        return;
    }

    string json = convertXmlToJson(root, 2);
    parser.deleteTree(root);

    ui->outputTextfield->setPlainText(QString::fromUtf8(json.c_str()));
}

void MainWindow::onCompress()
{
    string input = ui->inputTextfield->toPlainText().toStdString();

    // First minify, then compress
    string minified = minifyXML(input);
    string compressed = Compression::compress(minified);

    ui->outputTextfield->setPlainText(QString::fromUtf8(compressed.c_str()));
}

void MainWindow::onDecompress()
{
    string input = ui->inputTextfield->toPlainText().toStdString();

    try
    {
        string decompressed = Compression::decompress(input);
        ui->outputTextfield->setPlainText(QString::fromUtf8(decompressed.c_str()));

        // Show success popup
        QMessageBox::information(this, "Success", "XML decompressed successfully!");
    }
    catch (const std::exception &e)
    {
        ui->outputTextfield->setPlainText("Error: Unable to decompress input.");
        QMessageBox::warning(this, "Error", "Decompression failed. Please check your input.");
    }
}

void MainWindow::onFix()
{
    string input = ui->inputTextfield->toPlainText().toStdString();

    Tokenizer tokenizer(input);
    vector<Token> tokens = tokenizer.getOutputVector();
    XMLChecker checker(tokens, input);

    // Check for errors
    if (checker.verify())
    {
        ui->outputTextfield->setPlainText("No errors found. XML is valid.");
    }
    else
    {
        // Fix the errors
        XMLFixer::fix(checker);
        string fixed = checker.getFixedContent();
        ui->outputTextfield->setPlainText(QString::fromUtf8(fixed.c_str()));
    }
}

void MainWindow::onGraph()
{
    string input = ui->inputTextfield->toPlainText().toStdString();

    // Parse XML to build graph
    Tokenizer tokenizer(input);
    vector<Token> tokens = tokenizer.getOutputVector();
    Parser parser(tokens);
    NodeClass *root = parser.parse();

    if (!root)
    {
        ui->outputTextfield->setPlainText("Unable to parse XML to create graph.");
        return;
    }

    // Extract user nodes from XML tree
    vector<UserNode *> users;
    // TODO: Implement extraction of UserNode objects from parsed XML
    // This would depend on the XML structure (e.g., social network XML)

    if (users.empty())
    {
        ui->outputTextfield->setPlainText("Graph visualization requires social network XML format.\nNo users found in the XML.");
        parser.deleteTree(root);
        return;
    }

    Graph graph(users);
    graph.buildFromUserFollowing();

    // Output graph statistics
    string output = "Graph Statistics:\n";
    output += "Total Users: " + std::to_string(graph.getNumVertices()) + "\n";
    output += "\nFor detailed visualization, export to DOT format and use Graphviz.";

    ui->outputTextfield->setPlainText(QString::fromUtf8(output.c_str()));
    parser.deleteTree(root);
}

void MainWindow::onSearch()
{
    string input = ui->inputTextfield->toPlainText().toStdString();

    // Parse XML
    Tokenizer tokenizer(input);
    vector<Token> tokens = tokenizer.getOutputVector();
    Parser parser(tokens);
    NodeClass *root = parser.parse();

    if (!root)
    {
        ui->outputTextfield->setPlainText("Unable to parse XML for searching.");
        return;
    }

    // For now, just show that search functionality is available
    // A proper implementation would need a search dialog to get the keyword/topic
    string output = "Search functionality ready.\n";
    output += "\nThis feature requires a search dialog to input:\n";
    output += "- Keywords to search in posts\n";
    output += "- Topics to filter by\n";
    output += "\nThe backend search functions are implemented in the Graph class.";

    ui->outputTextfield->setPlainText(QString::fromUtf8(output.c_str()));
    parser.deleteTree(root);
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