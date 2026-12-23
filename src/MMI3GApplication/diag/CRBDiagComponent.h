#ifndef CRBDIAGCOMPONENT_H
#define CRBDIAGCOMPONENT_H

#pragma interface

#include "CRBDiagBlock.h"
#include "CRBDiagAsyncSection.h"

class CRBDiagBlockFactory;

class CRBDiagComponent : public CRBDiagBlock {
public:
    CRBDiagComponent(CRBDiagBlockFactory *factory, int component, int function, const char *name, const char *processor);

private:
    int m_40[12];
};

#endif
