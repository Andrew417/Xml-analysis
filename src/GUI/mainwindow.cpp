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
    connect(ui->exportBtn, &QPushButton::clicked, this, &MainWindow::onExport);
    connect(ui->GraphBtn, &QPushButton::clicked, this, &MainWindow::onGraph);
    connect(ui->SuggestFollowersBtn, &QPushButton::clicked, this, &MainWindow::onSuggestFollowers);
    connect(ui->pushButton_10, &QPushButton::clicked, this, &MainWindow::onVisualizeGraph);
    // Also react when the combo selection changes
    connect(ui->comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onSuggestFollowers);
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

    // Try to detect if input is compressed (starts with compression marker)
    // If it looks compressed, decompress it; otherwise compress it
    if (!input.empty() && (input[0] == '#' || input.find("#TAG#") != string::npos))
    {
        // Likely compressed, try to decompress
        try
        {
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
                                    // Extract all topics
                                    for (NodeClass *topicNode : postChild->getChildren())
                                    {
                                        if (topicNode->getTag() == "topic")
                                        {
                                            post.topics.push_back(trim(topicNode->getText()));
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
                                            post.topics.push_back(trim(topicNode->getText()));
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
            output += "Topic(s): ";
            for (size_t j = 0; j < results[i].topics.size(); j++)
            {
                if (j > 0)
                    output += ", ";
                output += results[i].topics[j];
            }
            output += "\n";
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
                                            post.topics.push_back(trim(topicNode->getText()));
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

    // Build graph and perform network analysis
    Graph graph(users);
    graph.buildFromUserFollowing();
    NetworkAnalysis analyzer(&graph);

    string output;
    int selectedIndex = ui->comboBox->currentIndex();

    // Determine base user from search text if provided (ID or name)
    auto findUserById = [&](int id) -> UserNode *
    {
        for (UserNode *u : users)
        {
            if (u->getId() == id)
                return u;
        }
        return nullptr;
    };
    auto findUserByName = [&](const std::string &name) -> UserNode *
    {
        for (UserNode *u : users)
        {
            if (u->getName() == name)
                return u;
        }
        return nullptr;
    };

    // Helper: parse search field as ID if numeric else as name
    std::string selectedText = ui->searchTextField->text().toStdString();
    UserNode *selectedUser = nullptr;
    if (!selectedText.empty())
    {
        bool allDigits = !selectedText.empty() && std::all_of(selectedText.begin(), selectedText.end(), ::isdigit);
        if (allDigits)
            selectedUser = findUserById(std::stoi(selectedText));
        if (!selectedUser)
            selectedUser = findUserByName(selectedText);
    }

    if (selectedIndex == 0) // Most Followers
    {
        UserNode *target = selectedUser ? selectedUser : analyzer.findMostInfluentialUser();
        if (target)
        {
            output = "Most Influential User (Most Followers):\n\n";
            output += "ID: " + std::to_string(target->getId()) + "\n";
            output += "Name: " + target->getName() + "\n";
            output += "Followers: " + std::to_string(analyzer.getInDegree(target)) + "\n";
            output += "Following: " + std::to_string(analyzer.getOutDegree(target)) + "\n\n";

            // Also suggest users to follow for this target
            std::vector<UserNode *> suggestions = analyzer.suggestUsersToFollow(target);
            output += "Suggested users to follow for " + target->getName() + ":\n";
            if (suggestions.empty())
                output += "(none)\n";
            else
                for (UserNode *s : suggestions)
                    output += "  - " + s->getName() + " (ID: " + std::to_string(s->getId()) + ")\n";
        }
        else
        {
            output = "Unable to determine most influential user.";
        }
    }
    else if (selectedIndex == 1) // Most Active
    {
        UserNode *target = selectedUser ? selectedUser : analyzer.findMostActiveUser();
        if (target)
        {
            output = "Most Active User (Most Connections):\n\n";
            output += "ID: " + std::to_string(target->getId()) + "\n";
            output += "Name: " + target->getName() + "\n";
            output += "Followers: " + std::to_string(analyzer.getInDegree(target)) + "\n";
            output += "Following: " + std::to_string(analyzer.getOutDegree(target)) + "\n";
            output += "Total Connections: " + std::to_string(analyzer.getTotalDegree(target)) + "\n\n";

            // Also suggest users to follow for this target
            std::vector<UserNode *> suggestions = analyzer.suggestUsersToFollow(target);
            output += "Suggested users to follow for " + target->getName() + ":\n";
            if (suggestions.empty())
                output += "(none)\n";
            else
                for (UserNode *s : suggestions)
                    output += "  - " + s->getName() + " (ID: " + std::to_string(s->getId()) + ")\n";
        }
        else
        {
            output = "Unable to determine most active user.";
        }
    }
    else if (selectedIndex == 2) // Mutual
    {
        // Show bidirectional (mutual) connections across all users
        output = "Mutual connections (solid lines):\n\n";
        if (!users.empty())
        {
            for (size_t i = 0; i < users.size(); ++i)
            {
                for (size_t j = 0; j < users.size(); ++j)
                {
                    if (i == j)
                        continue;
                    if (graph.hasEdge(users[i], users[j]) && graph.hasEdge(users[j], users[i]))
                    {
                        output += users[i]->getName() + " \u2194 " + users[j]->getName() + "\n"; // ↔
                    }
                }
            }
            if (output.find('\n', output.find(':') + 1) == std::string::npos)
            {
                output += "No mutual connections found.";
            }
        }
        else
        {
            output += "No users found.";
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
                                            post.topics.push_back(trim(topicNode->getText()));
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

    // Create a text-based visualization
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

    ui->outputTextfield->setPlainText(QString::fromUtf8(output.c_str()));

    // Clean up
    parser.deleteTree(root);
    for (UserNode *user : users)
    {
        delete user;
    }
}