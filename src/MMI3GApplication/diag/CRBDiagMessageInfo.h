#ifndef CRBDIAGMESSAGEINFO_H
#define CRBDIAGMESSAGEINFO_H

#pragma interface

#include "CRBDiagBlock.h"
#include "CPDiagnosis.h"

class CRBDiagBlockFactory;

class CRBDiagMessageInfo : public CRBDiagBlock {
public:
    CRBDiagMessageInfo(CRBDiagBlockFactory *factory, const char *name, const char *processor);

private:
    CRBDiagBlockFactory *m_factory;
    int m_44[54];
};

#endif
