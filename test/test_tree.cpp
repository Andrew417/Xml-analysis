#include <iostream>
#include "parser.h"

void dfsPrint(NodeClass *node, int depth = 0)
{
    if (!node)
        return;

    // Indentation
    for (int i = 0; i < depth; i++)
        cout << "  ";

    // Print tag
    cout << node->getTag();

    // Print attributes (if any)
    auto attrs = node->getAttributes();
    if (!attrs.empty())
    {
        cout << " [";
        for (int i = 0; i < attrs.size(); i++)
        {
            cout << attrs[i].first << "=" << attrs[i].second;
            if (i != attrs.size() - 1)
                cout << ", ";
        }
        cout << "]";
    }

    // Print text (if any)
    if (!node->getText().empty())
    {
        cout << " -> \"" << node->getText() << "\"";
    }

    cout << endl;

    // DFS children
    for (auto child : node->getChildren())
    {
        dfsPrint(child, depth + 1);
    }
}
