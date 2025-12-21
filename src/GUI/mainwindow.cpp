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

// Helper function to trim whitespace from strings
static string trim(const string &str)
{
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == string::npos)
        return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, last - first + 1);
}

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

    // Parse XML structure: <users><user>...</user>...</users>
    if (root->getTag() == "users")
    {
        for (NodeClass *userNode : root->getChildren())
        {
            if (userNode->getTag() != "user")
                continue;

            int userId = 0;
            string userName = "";
            vector<int> followers;
            vector<Post> posts;

            // Extract user data
            for (NodeClass *child : userNode->getChildren())
            {
                string tag = child->getTag();
                if (tag == "id")
                {
                    userId = std::stoi(trim(child->getText()));
                }
                else if (tag == "name")
                {
                    userName = trim(child->getText());
                }
                else if (tag == "followers")
                {
                    for (NodeClass *followerNode : child->getChildren())
                    {
                        if (followerNode->getTag() == "follower")
                        {
                            for (NodeClass *followerChild : followerNode->getChildren())
                            {
                                if (followerChild->getTag() == "id")
                                {
                                    followers.push_back(std::stoi(trim(followerChild->getText())));
                                }
                            }
                        }
                    }
                }
                else if (tag == "posts")
                {
                    for (NodeClass *postNode : child->getChildren())
                    {
                        if (postNode->getTag() == "post")
                        {
                            Post post;
                            post.id = posts.size(); // Simple ID assignment

                            for (NodeClass *postChild : postNode->getChildren())
                            {
                                if (postChild->getTag() == "body")
                                {
                                    post.body = trim(postChild->getText());
                                }
                                else if (postChild->getTag() == "topics")
                                {
                                    // Concatenate all topics
                                    for (NodeClass *topicNode : postChild->getChildren())
                                    {
                                        if (topicNode->getTag() == "topic")
                                        {
                                            if (!post.topic.empty())
                                                post.topic += ", ";
                                            post.topic += trim(topicNode->getText());
                                        }
                                    }
                                }
                            }
                            posts.push_back(post);
                        }
                    }
                }
            }

            // Create UserNode
            UserNode *user = new UserNode(userId, userName);
            user->setFollowers(followers);
            user->setPosts(posts);
            users.push_back(user);
        }
    }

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
    output += "Total Connections: " + std::to_string(graph.getNumVertices()) + "\n";
    output += "\nGraph built successfully from XML.";
    output += "\n\nNote: Use search functionality to find posts by topic or keyword.";

    ui->outputTextfield->setPlainText(QString::fromUtf8(output.c_str()));

    // Clean up
    parser.deleteTree(root);
    for (UserNode *user : users)
    {
        delete user;
    }
}

void MainWindow::onSearch()
{
    // Get search query from text field
    string searchQuery = ui->searchTextField->text().toStdString();

    if (searchQuery.empty())
    {
        ui->outputTextfield->setPlainText("Please enter a search term in the search field.");
        return;
    }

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

    // Extract user nodes from XML (same as onGraph)
    vector<UserNode *> users;

    if (root->getTag() == "users")
    {
        for (NodeClass *userNode : root->getChildren())
        {
            if (userNode->getTag() != "user")
                continue;

            int userId = 0;
            string userName = "";
            vector<int> followers;
            vector<Post> posts;

            for (NodeClass *child : userNode->getChildren())
            {
                string tag = child->getTag();
                if (tag == "id")
                {
                    userId = std::stoi(trim(child->getText()));
                }
                else if (tag == "name")
                {
                    userName = trim(child->getText());
                }
                else if (tag == "followers")
                {
                    for (NodeClass *followerNode : child->getChildren())
                    {
                        if (followerNode->getTag() == "follower")
                        {
                            for (NodeClass *followerChild : followerNode->getChildren())
                            {
                                if (followerChild->getTag() == "id")
                                {
                                    followers.push_back(std::stoi(trim(followerChild->getText())));
                                }
                            }
                        }
                    }
                }
                else if (tag == "posts")
                {
                    for (NodeClass *postNode : child->getChildren())
                    {
                        if (postNode->getTag() == "post")
                        {
                            Post post;
                            post.id = posts.size();

                            for (NodeClass *postChild : postNode->getChildren())
                            {
                                if (postChild->getTag() == "body")
                                {
                                    post.body = trim(postChild->getText());
                                }
                                else if (postChild->getTag() == "topics")
                                {
                                    for (NodeClass *topicNode : postChild->getChildren())
                                    {
                                        if (topicNode->getTag() == "topic")
                                        {
                                            if (!post.topic.empty())
                                                post.topic += ", ";
                                            post.topic += trim(topicNode->getText());
                                        }
                                    }
                                }
                            }
                            posts.push_back(post);
                        }
                    }
                }
            }

            UserNode *user = new UserNode(userId, userName);
            user->setFollowers(followers);
            user->setPosts(posts);
            users.push_back(user);
        }
    }

    if (users.empty())
    {
        ui->outputTextfield->setPlainText("No users found in XML. Cannot perform search.");
        parser.deleteTree(root);
        return;
    }

    // Build graph and perform search
    Graph graph(users);
    vector<Post> results;

    // Check which radio button is selected
    if (ui->wordRadiobtn->isChecked())
    {
        // Search by keyword in post body
        results = graph.searchPostsByKeyword(searchQuery);
    }
    else if (ui->topicRadioBtn->isChecked())
    {
        // Search by topic
        results = graph.searchPostsByTopic(searchQuery);
    }
    else
    {
        // Default to keyword search if nothing selected
        results = graph.searchPostsByKeyword(searchQuery);
    }

    // Format and display results
    string output = "Search Results for \"" + searchQuery + "\":\n";
    output += "Search Type: " + string(ui->wordRadiobtn->isChecked() ? "Keyword" : "Topic") + "\n";
    output += "Found " + std::to_string(results.size()) + " post(s)\n\n";

    if (results.empty())
    {
        output += "No matching posts found.";
    }
    else
    {
        for (size_t i = 0; i < results.size(); i++)
        {
            output += "--- Post " + std::to_string(i + 1) + " ---\n";
            output += "Topic(s): " + results[i].topic + "\n";
            output += "Body: " + results[i].body.substr(0, 150);
            if (results[i].body.length() > 150)
                output += "...";
            output += "\n\n";
        }
    }

    ui->outputTextfield->setPlainText(QString::fromUtf8(output.c_str()));

    // Clean up
    parser.deleteTree(root);
    for (UserNode *user : users)
    {
        delete user;
    }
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