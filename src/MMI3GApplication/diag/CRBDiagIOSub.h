#ifndef CRBDIAGIOSUB_H
#define CRBDIAGIOSUB_H

#pragma interface

#include "CRBDiagBlock.h"

class CRBDiagBlockFactory;

class CRBDiagIOSub : public CRBDiagBlock {
public:
    class Impl {
    public:
        Impl(int subsystem, int function, int kind, int first, int second, CRBDiagBlockFactory *factory, CRBDiagIOSub *block);

    private:
        int m_0[37];
    };

    CRBDiagIOSub(int subsystem, int function, int kind, int first, int second, CRBDiagBlockFactory *factory, const char *name,
                 const char *processor);

private:
    Impl *m_impl;
};

#endif
