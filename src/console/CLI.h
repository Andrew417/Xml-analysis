#ifndef CLI_H
#define CLI_H

#include <string>
#include <map>
#include <functional>

using namespace std;

using OperationHandler = function<bool(string&, string&, bool)>;

class CLIManager {
private:
    map<string, OperationHandler> operations;

public:
    CLIManager();
    int execute(int argc, char* argv[]);
};

#endif