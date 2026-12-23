#ifndef CRBDIAGTIMER_H
#define CRBDIAGTIMER_H

#pragma interface

#include "CRBDiagBlock.h"

class CRBDiagBlockFactory;

class CRBDiagTimer : public CRBDiagBlock {
public:
    enum { FunctionStart, FunctionStop, FunctionExpired, NoFunction = 0xffff };

    class Impl {
    public:
        Impl(CRBDiagBlockFactory *factory, CRBDiagTimer *timer);

    private:
        int m_0[18];
    };

    CRBDiagTimer(CRBDiagBlockFactory *factory, const char *name, const char *processor);

    int functionId(const char *name) const __asm__("FUN_093ad020");
    const char *functionName(int function) const __asm__("FUN_093ad074");

private:
    Impl *m_impl;
};

#endif
