#ifndef CRBDIAGPASS_H
#define CRBDIAGPASS_H

#pragma interface

#include "CRBDiagBlock.h"
#include "CHBList.h"

class CRBDiagBlockFactory;

template <> CHBList<short>::CHBList(int capacity);

class CRBDiagPass : public CRBDiagBlock {
public:
    CRBDiagPass(CRBDiagBlockFactory *factory, const char *name, const char *processor);

private:
    unsigned char m_separator;
    CRBDiagBlockFactory *m_factory;
    unsigned short m_position;
    CDiagParameters *m_values;
    int m_56;
    int m_60;
    unsigned short m_64;
    unsigned short m_66;
    int m_68;
    CHBList<short> m_ranges;
};

#endif
