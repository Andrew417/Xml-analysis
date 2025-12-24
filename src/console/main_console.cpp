#include "CLI.h"

int main(int argc, char* argv[]) {
    CLIManager cli;
    return cli.execute(argc, argv);
}