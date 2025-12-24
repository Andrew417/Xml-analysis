#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QFileDialog>
#include <QFile>
#include <QIcon>
#include <QTextStream>
#include <QPushButton>
#include <QDialog>
#include <QLabel>
#include <QPixmap>
#include <QVBoxLayout>
#include <fstream>
#include <filesystem>
#include <sstream>
#include <stdexcept>
#include <vector>
#include "linenumbertextedit.h"
#include "xml_extractor.hpp"

using std::string;
using std::vector;

static string guiTrim(const string &str)
{
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == string::npos)
        return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, last - first + 1);
}

// Helper: decompress a .comp file into a string using the persisted dictionary in the file
static string decompressCompFileToString(const string &compPath)
{
    namespace fs = std::filesystem;

    if (!fs::exists(compPath))
    {
        throw std::runtime_error("Compressed file does not exist");
    }

    // Use a temp file for the XML output written by Compression::load
    fs::path tempPath = fs::temp_directory_path() / "xml_gui_decompressed.xml";
    Compression::load(compPath, tempPath.string());

    std::ifstream tempFile(tempPath, std::ios::binary);
    if (!tempFile.is_open())
    {
        throw std::runtime_error("Unable to read decompressed output");
    }

    std::stringstream buffer;
    buffer << tempFile.rdbuf();
    tempFile.close();

    return buffer.str();
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), lastCompPath("")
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
    connect(ui->VerifyBtn, &QPushButton::clicked, this, &MainWindow::onVerify);
    connect(ui->searchBtn, &QPushButton::clicked, this, &MainWindow::onSearch);
    connect(ui->exportBtn, &QPushButton::clicked, this, &MainWindow::onExport);
    connect(ui->GraphBtn, &QPushButton::clicked, this, &MainWindow::onGraph);
    connect(ui->SuggestFollowersBtn, &QPushButton::clicked, this, &MainWindow::onSuggestFollowers);
    connect(ui->VisualizeBtn, &QPushButton::clicked, this, &MainWindow::onVisualizeGraph);
    connect(ui->comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onAnalysisSelectionChanged);
    connect(ui->MutualBtn, &QPushButton::clicked, this, &MainWindow::onMutual);
    connect(ui->ClearBtn, &QPushButton::clicked, this, &MainWindow::onClearOutput);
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
    QString fileName = QFileDialog::getOpenFileName(this, "Open XML/Compressed File", "", "XML/Compressed Files (*.xml *.comp);;All Files (*)");
    if (fileName.isEmpty())
        return;

    QFileInfo info(fileName);
    // Remember .comp path but do not auto-decompress; show raw content
    if (info.suffix().toLower() == "comp")
    {
        lastCompPath = fileName.toStdString();
    }
    else
    {
        lastCompPath.clear();
    }

    QFile file(fileName);
    if (file.open(QFile::ReadOnly))
    {
        QByteArray data = file.readAll();
        ui->inputTextfield->setPlainText(QString::fromLatin1(data));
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
    namespace fs = std::filesystem;

    auto trimInput = [](const string &s) -> string
    {
        size_t first = s.find_first_not_of(" \t\n\r");
        if (first == string::npos)
            return "";
        size_t last = s.find_last_not_of(" \t\n\r");
        return s.substr(first, last - first + 1);
    };

    // Quick type check on the current input: if it looks compressed (.comp / marker), decompress; otherwise compress XML.
    auto looksCompressed = [](const string &s)
    {
        size_t first = s.find_first_not_of(" \t\n\r");
        string trimmed = (first == string::npos) ? string("") : s.substr(first, s.find_last_not_of(" \t\n\r") - first + 1);
        if (trimmed.empty())
            return false;
        if (trimmed.rfind("#", 0) == 0 || trimmed.find("#TAG#") != string::npos)
            return true;
        // If the user pasted a filename ending with .comp, treat it as compressed content
        if (trimmed.size() >= 5 && trimmed.substr(trimmed.size() - 5) == ".comp")
            return true;
        return false;
    };

    // If a .comp file was opened, prefer using the persisted dictionary from disk
    if (!lastCompPath.empty() && fs::exists(lastCompPath))
    {
        try
        {
            string decompressed = decompressCompFileToString(lastCompPath);
            ui->outputTextfield->setPlainText(QString::fromUtf8(decompressed.c_str()));
            return;
        }
        catch (const std::exception &)
        {
            ui->outputTextfield->setPlainText("Error: Unable to decompress the loaded .comp file.");
            return;
        }
    }

    if (looksCompressed(input))
    {
        // Likely compressed, try to decompress
        try
        {
            string trimmed = trimInput(input);
            // If it's a path to a .comp file, use the persisted dictionary from file
            if (trimmed.size() >= 5 && trimmed.substr(trimmed.size() - 5) == ".comp" && fs::exists(trimmed))
            {
                string decompressed = decompressCompFileToString(trimmed);
                ui->outputTextfield->setPlainText(QString::fromUtf8(decompressed.c_str()));
                return;
            }

            // Otherwise, assume in-memory compressed text with existing dictionary
            string decompressed = Compression::decompress(input);
            ui->outputTextfield->setPlainText(QString::fromUtf8(decompressed.c_str()));
        }
        catch (const std::exception &e)
        {
            ui->outputTextfield->setPlainText("Error: Unable to decompress input.");
        }
    }
    else
    {
        // Not compressed, compress it
        string minified = minifyXML(input);
        string compressed = Compression::compress(minified);
        ui->outputTextfield->setPlainText(QString::fromUtf8(compressed.c_str()));
    }
}

void MainWindow::onDecompress()
{
    string input = ui->inputTextfield->toPlainText().toStdString();
    namespace fs = std::filesystem;

    auto trimInput = [](const string &s) -> string
    {
        size_t first = s.find_first_not_of(" \t\n\r");
        if (first == string::npos)
            return "";
        size_t last = s.find_last_not_of(" \t\n\r");
        return s.substr(first, last - first + 1);
    };

    try
    {
        // If a .comp file was opened, prefer using the persisted dictionary from disk
        if (!lastCompPath.empty() && fs::exists(lastCompPath))
        {
            string decompressed = decompressCompFileToString(lastCompPath);
            ui->outputTextfield->setPlainText(QString::fromUtf8(decompressed.c_str()));

            // Show success popup
            QMessageBox::information(this, "Success", "XML decompressed successfully!");
            return;
        }

        string trimmed = trimInput(input);
        if (trimmed.size() >= 5 && trimmed.substr(trimmed.size() - 5) == ".comp" && fs::exists(trimmed))
        {
            string decompressed = decompressCompFileToString(trimmed);
            ui->outputTextfield->setPlainText(QString::fromUtf8(decompressed.c_str()));

            // Show success popup
            QMessageBox::information(this, "Success", "XML decompressed successfully!");
            return;
        }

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

    if (input.empty())
    {
        ui->outputTextfield->setPlainText("No input to fix.");
        return;
    }

    // Tokenize and verify
    Tokenizer tokenizer(input);
    vector<Token> tokens = tokenizer.getOutputVector();
    XMLChecker checker(tokens, input);

    bool isValid = checker.verify();

    if (isValid)
    {
        ui->outputTextfield->setPlainText("XML is already valid. No fixes needed.");
        QMessageBox::information(this, "Success", "XML is already valid!");
    }
    else
    {
        // Apply fixes
        XMLFixer::fix(checker);
        string fixed = checker.getFixedContent();

        ui->outputTextfield->setPlainText(QString::fromUtf8(fixed.c_str()));
        QMessageBox::information(this, "Success", "XML has been fixed!");
    }
}

void MainWindow::onVerify()
{
    string input = ui->inputTextfield->toPlainText().toStdString();

    if (input.empty())
    {
        ui->outputTextfield->setPlainText("No input to verify.");
        return;
    }

    // Tokenize and verify
    Tokenizer tokenizer(input);
    vector<Token> tokens = tokenizer.getOutputVector();
    XMLChecker checker(tokens, input);

    bool isValid = checker.verify();

    if (isValid)
    {
        ui->outputTextfield->setPlainText("✓ XML is valid.\n\nNo errors found.");
        QMessageBox::information(this, "Validation Success", "XML is valid!");
    }
    else
    {
        // Get errors and display them
        vector<XMLError> errors = checker.getErrors();
        string output = "✗ XML has errors:\n\n";

        for (const auto &error : errors)
        {
            output += "Line " + std::to_string(error.line) + ": " + error.message + "\n";
        }

        output += "\nTotal errors: " + std::to_string(errors.size());

        ui->outputTextfield->setPlainText(QString::fromUtf8(output.c_str()));
        QMessageBox::warning(this, "Validation Failed",
                             "XML has " + QString::number(errors.size()) + " error(s). See output for details.");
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

    // Extract user nodes from XML using shared extractor
    vector<UserNode *> users = getUsersFromXML(root);

    if (users.empty())
    {
        ui->outputTextfield->setPlainText("No users found in XML. Cannot perform search.");
        parser.deleteTree(root);
        return;
    }

    // Build graph and perform search
    Graph graph(users);
    graph.buildFromUserFollowing();

    vector<Post> results;

    // Check which radio button is selected and perform appropriate search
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
    string output = "=== Search Results ===\n\n";
    output += "Query: \"" + searchQuery + "\"\n";
    output += "Type: " + string(ui->wordRadiobtn->isChecked() ? "Keyword Search" : "Topic Search") + "\n";
    output += "Found: " + std::to_string(results.size()) + " post(s)\n";
    output += string(50, '-') + "\n\n";

    if (results.empty())
    {
        output += "No matching posts found.\n";
    }
    else
    {
        for (size_t i = 0; i < results.size(); i++)
        {
            output += "Post #" + std::to_string(i + 1) + "\n";
            output += "Topics: ";
            if (results[i].topics.empty())
            {
                output += "(none)";
            }
            else
            {
                for (size_t j = 0; j < results[i].topics.size(); j++)
                {
                    if (j > 0)
                        output += ", ";
                    output += results[i].topics[j];
                }
            }
            output += "\n";
            output += "Content: ";
            if (results[i].body.length() > 200)
            {
                output += results[i].body.substr(0, 200) + "...";
            }
            else
            {
                output += results[i].body;
            }
            output += "\n" + string(50, '-') + "\n";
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

void MainWindow::onGraph()
{
    string input = ui->inputTextfield->toPlainText().toStdString();

    // Parse XML
    Tokenizer tokenizer(input);
    vector<Token> tokens = tokenizer.getOutputVector();
    Parser parser(tokens);
    NodeClass *root = parser.parse();

    if (!root)
    {
        ui->outputTextfield->setPlainText("Unable to parse XML for graph overview.");
        return;
    }

    // Extract user nodes from XML (shared extractor)
    vector<UserNode *> users = getUsersFromXML(root);

    if (users.empty())
    {
        ui->outputTextfield->setPlainText("No users found in XML. Cannot build graph.");
        parser.deleteTree(root);
        return;
    }

    // Build graph and summarize (no image generation here)
    Graph graph(users);
    graph.buildFromUserFollowing();
    NetworkAnalysis analyzer(&graph);

    string output = "=== Social Network Graph (Summary) ===\n\n";
    output += "Total Users: " + std::to_string(graph.getNumVertices()) + "\n\n";

    // List users with followers/following counts
    for (UserNode *user : users)
    {
        output += "User: " + user->getName() + " (ID: " + std::to_string(user->getId()) + ")\n";
        output += "  Follows: " + std::to_string(graph.getFollowing(user).size()) + "\n";
        output += "  Followers: " + std::to_string(graph.getFollowers(user).size()) + "\n\n";
    }

    // Add network statistics
    output += "=== Network Statistics ===\n";
    if (UserNode *influential = analyzer.findMostInfluentialUser())
    {
        output += "Most Influential: " + influential->getName() +
                  " (" + std::to_string(analyzer.getInDegree(influential)) + " followers)\n";
    }
    if (UserNode *active = analyzer.findMostActiveUser())
    {
        output += "Most Active: " + active->getName() +
                  " (" + std::to_string(analyzer.getTotalDegree(active)) + " connections)\n";
    }

    ui->outputTextfield->setPlainText(QString::fromUtf8(output.c_str()));

    // Clean up
    parser.deleteTree(root);
    for (UserNode *user : users)
    {
        delete user;
    }
}

void MainWindow::onSuggestFollowers()
{
    string input = ui->inputTextfield->toPlainText().toStdString();

    // Parse XML
    Tokenizer tokenizer(input);
    vector<Token> tokens = tokenizer.getOutputVector();
    Parser parser(tokens);
    NodeClass *root = parser.parse();

    if (!root)
    {
        ui->outputTextfield->setPlainText("Unable to parse XML for network analysis.");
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

            auto trimInput = [](const string &s) -> string
            {
                size_t first = s.find_first_not_of(" \t\n\r");
                if (first == string::npos)
                    return "";
                size_t last = s.find_last_not_of(" \t\n\r");
                return s.substr(first, last - first + 1);
            };
            string userName = "";
            vector<int> followers;
            vector<Post> posts;

            for (NodeClass *child : userNode->getChildren())
            {
                string tag = child->getTag();
                if (tag == "id")
                {
                    userId = std::stoi(guiTrim(child->getText()));
                }
                else if (tag == "name")
                {
                    userName = guiTrim(child->getText());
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
                                    followers.push_back(std::stoi(guiTrim(followerChild->getText())));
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
                                    post.body = guiTrim(postChild->getText());
                                }
                                else if (postChild->getTag() == "topics")
                                {
                                    for (NodeClass *topicNode : postChild->getChildren())
                                    {
                                        if (topicNode->getTag() == "topic")
                                        {
                                            post.topics.push_back(guiTrim(topicNode->getText()));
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
        ui->outputTextfield->setPlainText("No users found in XML. Cannot perform suggestions.");
        parser.deleteTree(root);
        return;
    }

    // Build graph and perform suggestion using CLI-like behavior
    Graph graph(users);
    graph.buildFromUserFollowing();
    NetworkAnalysis analyzer(&graph);

    // Require numeric ID input, mirroring CLI usage
    ui->searchTextField->setPlaceholderText("Enter user ID (e.g., 1)");
    std::string selectedText = ui->searchTextField->text().toStdString();
    if (selectedText.empty())
    {
        ui->outputTextfield->setPlainText("Enter a user ID in the search field to get suggestions.");
    }
    else
    {
        bool allDigits = std::all_of(selectedText.begin(), selectedText.end(), ::isdigit);
        if (!allDigits)
        {
            ui->outputTextfield->setPlainText("Invalid input. Please enter a numeric user ID.");
        }
        else
        {
            int id = std::stoi(selectedText);
            std::vector<UserNode *> suggestions = analyzer.suggestUsersToFollowById(id);
            string output = "Suggestions for User ID " + std::to_string(id) + ":\n";
            if (suggestions.empty())
                output += "  No suggestions available.\n";
            else
            {
                for (const auto &u : suggestions)
                {
                    output += "  - " + u->getName() + " (ID: " + std::to_string(u->getId()) + ")\n";
                }
            }
            ui->outputTextfield->setPlainText(QString::fromUtf8(output.c_str()));
        }
    }

    // Clean up
    parser.deleteTree(root);
    for (UserNode *user : users)
    {
        delete user;
    }
}

void MainWindow::onAnalysisSelectionChanged(int index)
{
    string input = ui->inputTextfield->toPlainText().toStdString();

    // Parse XML
    Tokenizer tokenizer(input);
    vector<Token> tokens = tokenizer.getOutputVector();
    Parser parser(tokens);
    NodeClass *root = parser.parse();

    if (!root)
    {
        ui->outputTextfield->setPlainText("Unable to parse XML for network analysis.");
        return;
    }

    // Extract user nodes from XML
    vector<UserNode *> users;
    if (root->getTag() == "users")
    {
        // Prefer the extractor shared with CLI when available
        // Fallback to manual parsing if needed (UI already has similar logic)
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
                    userId = std::stoi(guiTrim(child->getText()));
                }
                else if (tag == "name")
                {
                    userName = guiTrim(child->getText());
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
                                    followers.push_back(std::stoi(guiTrim(followerChild->getText())));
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
                                    post.body = guiTrim(postChild->getText());
                                }
                                else if (postChild->getTag() == "topics")
                                {
                                    for (NodeClass *topicNode : postChild->getChildren())
                                    {
                                        if (topicNode->getTag() == "topic")
                                        {
                                            post.topics.push_back(guiTrim(topicNode->getText()));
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
        ui->outputTextfield->setPlainText("No users found in XML. Cannot perform analysis.");
        parser.deleteTree(root);
        return;
    }

    // Build graph and perform network analysis (CLI-equivalent operations)
    Graph graph(users);
    graph.buildFromUserFollowing();
    NetworkAnalysis analyzer(&graph);

    string output;

    if (index == 0) // Most Influential (Most Followers)
    {
        UserNode *user = analyzer.findMostInfluentialUser();
        if (user)
        {
            output += "Most Influential User:\n";
            output += "  Name: " + user->getName() + "\n";
            output += "  ID: " + std::to_string(user->getId()) + "\n";
            output += "  Followers: " + std::to_string(analyzer.getInDegree(user)) + "\n";
        }
        else
        {
            output = "No users found.";
        }
    }
    else if (index == 1) // Most Active
    {
        UserNode *user = analyzer.findMostActiveUser();
        if (user)
        {
            output += "Most Active User:\n";
            output += "  Name: " + user->getName() + "\n";
            output += "  ID: " + std::to_string(user->getId()) + "\n";
            output += "  Connections: " + std::to_string(analyzer.getTotalDegree(user)) + "\n";
        }
        else
        {
            output = "No users found.";
        }
    }
    // Note: Mutual analysis is handled by the dedicated MutualBtn and onMutual()
    else
    {
        output = "Select an analysis from the combo box.";
    }

    ui->outputTextfield->setPlainText(QString::fromUtf8(output.c_str()));

    // Clean up
    parser.deleteTree(root);
    for (UserNode *user : users)
    {
        delete user;
    }
}

void MainWindow::onVisualizeGraph()
{
    string input = ui->inputTextfield->toPlainText().toStdString();

    // Parse XML
    Tokenizer tokenizer(input);
    vector<Token> tokens = tokenizer.getOutputVector();
    Parser parser(tokens);
    NodeClass *root = parser.parse();

    if (!root)
    {
        ui->outputTextfield->setPlainText("Unable to parse XML for graph visualization.");
        return;
    }

    // Extract user nodes from XML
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
                    userId = std::stoi(guiTrim(child->getText()));
                }
                else if (tag == "name")
                {
                    userName = guiTrim(child->getText());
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
                                    followers.push_back(std::stoi(guiTrim(followerChild->getText())));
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
                                    post.body = guiTrim(postChild->getText());
                                }
                                else if (postChild->getTag() == "topics")
                                {
                                    for (NodeClass *topicNode : postChild->getChildren())
                                    {
                                        if (topicNode->getTag() == "topic")
                                        {
                                            post.topics.push_back(guiTrim(topicNode->getText()));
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
        ui->outputTextfield->setPlainText("No users found in XML. Cannot visualize graph.");
        parser.deleteTree(root);
        return;
    }

    // Build graph
    Graph graph(users);
    graph.buildFromUserFollowing();
    NetworkAnalysis analyzer(&graph);

    // Generate graph image
    string outputImage = "resources/data/image_GUI.jpg";
    bool imageCreated = graph.draw(outputImage);

    if (!imageCreated)
    {
        ui->outputTextfield->setPlainText("Error: Failed to generate graph image. Ensure Graphviz 'dot' is installed and on PATH.");
        parser.deleteTree(root);
        for (UserNode *user : users)
        {
            delete user;
        }
        QMessageBox::warning(this, "Error", "Failed to generate graph image.\nEnsure Graphviz 'dot' is installed and on PATH.");
        return;
    }

    // Create a text-based visualization for the output field
    string output = "=== Social Network Graph Visualization ===\n\n";
    output += "Total Users: " + std::to_string(graph.getNumVertices()) + "\n\n";

    // Show each user and their connections
    for (UserNode *user : users)
    {
        output += "User: " + user->getName() + " (ID: " + std::to_string(user->getId()) + ")\n";

        vector<UserNode *> following = graph.getFollowing(user);
        vector<UserNode *> followers = graph.getFollowers(user);

        output += "  Follows " + std::to_string(following.size()) + " users: ";
        if (following.empty())
        {
            output += "(none)";
        }
        else
        {
            for (size_t i = 0; i < following.size(); i++)
            {
                if (i > 0)
                    output += ", ";
                output += following[i]->getName();
            }
        }
        output += "\n";

        output += "  Followed by " + std::to_string(followers.size()) + " users: ";
        if (followers.empty())
        {
            output += "(none)";
        }
        else
        {
            for (size_t i = 0; i < followers.size(); i++)
            {
                if (i > 0)
                    output += ", ";
                output += followers[i]->getName();
            }
        }
        output += "\n\n";
    }

    // Add network statistics
    output += "=== Network Statistics ===\n";
    UserNode *influential = analyzer.findMostInfluentialUser();
    UserNode *active = analyzer.findMostActiveUser();

    if (influential)
    {
        output += "Most Influential: " + influential->getName() +
                  " (" + std::to_string(analyzer.getInDegree(influential)) + " followers)\n";
    }

    if (active)
    {
        output += "Most Active: " + active->getName() +
                  " (" + std::to_string(analyzer.getTotalDegree(active)) + " connections)\n";
    }

    output += "\nGraph image saved to: " + outputImage + "\n";
    ui->outputTextfield->setPlainText(QString::fromUtf8(output.c_str()));

    // Display image in popup dialog
    QDialog *imageDialog = new QDialog(this);
    imageDialog->setWindowTitle("Graph Visualization");
    imageDialog->setModal(false);

    QLabel *imageLabel = new QLabel(imageDialog);
    QPixmap pixmap(QString::fromStdString(outputImage));

    if (pixmap.isNull())
    {
        imageLabel->setText("Error: Could not load image.");
        imageDialog->resize(300, 100);
    }
    else
    {
        imageLabel->setPixmap(pixmap);
        imageLabel->setScaledContents(false);
        imageDialog->resize(pixmap.width() + 20, pixmap.height() + 20);
    }

    QVBoxLayout *layout = new QVBoxLayout(imageDialog);
    layout->addWidget(imageLabel);
    imageDialog->setLayout(layout);

    imageDialog->show();

    // Clean up
    parser.deleteTree(root);
    for (UserNode *user : users)
    {
        delete user;
    }
}

void MainWindow::onMutual()
{
    // Focus and hint for IDs
    ui->searchTextField->setPlaceholderText("Enter IDs comma-separated (e.g., 1,3)");
    ui->searchTextField->setFocus();

    string input = ui->inputTextfield->toPlainText().toStdString();

    Tokenizer tokenizer(input);
    vector<Token> tokens = tokenizer.getOutputVector();
    Parser parser(tokens);
    NodeClass *root = parser.parse();
    if (!root)
    {
        ui->outputTextfield->setPlainText("Unable to parse XML for mutual analysis.");
        return;
    }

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
                    userId = std::stoi(guiTrim(child->getText()));
                else if (tag == "name")
                    userName = guiTrim(child->getText());
                else if (tag == "followers")
                {
                    for (NodeClass *fNode : child->getChildren())
                    {
                        if (fNode->getTag() == "follower")
                        {
                            for (NodeClass *fc : fNode->getChildren())
                                if (fc->getTag() == "id")
                                    followers.push_back(std::stoi(guiTrim(fc->getText())));
                        }
                    }
                }
                else if (tag == "posts")
                {
                    for (NodeClass *pNode : child->getChildren())
                        if (pNode->getTag() == "post")
                        {
                            Post post;
                            post.id = posts.size();
                            for (NodeClass *pc : pNode->getChildren())
                            {
                                if (pc->getTag() == "body")
                                    post.body = guiTrim(pc->getText());
                                else if (pc->getTag() == "topics")
                                {
                                    for (NodeClass *tNode : pc->getChildren())
                                        if (tNode->getTag() == "topic")
                                            post.topics.push_back(guiTrim(tNode->getText()));
                                }
                            }
                            posts.push_back(post);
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
        ui->outputTextfield->setPlainText("No users found in XML. Cannot perform mutual analysis.");
        parser.deleteTree(root);
        return;
    }

    Graph graph(users);
    graph.buildFromUserFollowing();
    NetworkAnalysis analyzer(&graph);

    std::string idsStr = ui->searchTextField->text().toStdString();
    std::vector<int> ids;
    std::stringstream ss(idsStr);
    std::string item;
    while (std::getline(ss, item, ','))
    {
        try
        {
            ids.push_back(std::stoi(item));
        }
        catch (...)
        {
        }
    }

    string output;
    if (ids.size() < 2)
    {
        output = "Error: Need at least two IDs to find mutual followers.";
    }
    else
    {
        std::vector<UserNode *> mutuals = analyzer.findMutualFollowersForNUserIds(ids);
        output = "Mutual Followers for IDs (" + idsStr + "):\n";
        if (mutuals.empty())
            output += "  No mutual followers found.\n";
        else
            for (const auto &u : mutuals)
                output += "  - " + u->getName() + " (ID: " + std::to_string(u->getId()) + ")\n";
    }

    ui->outputTextfield->setPlainText(QString::fromUtf8(output.c_str()));

    parser.deleteTree(root);
    for (UserNode *u : users)
        delete u;
}

void MainWindow::onClearOutput()
{
    ui->outputTextfield->clear();
}
