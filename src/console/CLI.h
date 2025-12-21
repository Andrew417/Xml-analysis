#ifndef CLI_H
#define CLI_H

#include <string>
#include <map>
#include <functional>
#include <vector>

using namespace std;

using OperationHandler = function<int(int argc, char* argv[])>;

class CLIManager {
private:
    map<string, OperationHandler> operations;

public:
    CLIManager();
    int execute(int argc, char* argv[]);
};

#endif