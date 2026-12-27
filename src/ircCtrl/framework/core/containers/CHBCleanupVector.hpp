#ifndef CHBCLEANUPVECTOR_HPP
#define CHBCLEANUPVECTOR_HPP

#include "framework/core/containers/THBVector.hpp"

typedef void (*cleanupFuncPtr)();

class CHBCleanupVector
{
private:
    THBVector<cleanupFuncPtr> mFunctions;

public:
    CHBCleanupVector();
    ~CHBCleanupVector();
    void cleanup();
    void addFunction(cleanupFuncPtr f);
};

#endif
