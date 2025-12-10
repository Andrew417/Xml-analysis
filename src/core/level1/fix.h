#ifndef FIX_H
#define FIX_H

#include "verify.h"

class XMLFixer {
public:
    // Attempt to fix errors and produce fixedContent (reconstructed XML).
    // Uses a conservative fix strategy:
    //  - Remove unexpected closing tags
    //  - Replace mismatched closing tags with expected ones
    //  - Append missing closing tags at the end (in reverse)
    static void fix(XMLChecker& checker);
};

#endif // FIX_H