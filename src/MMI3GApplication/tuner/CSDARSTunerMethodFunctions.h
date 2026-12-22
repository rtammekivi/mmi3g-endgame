#ifndef CSDARSTUNERMETHODFUNCTIONS_H
#define CSDARSTUNERMETHODFUNCTIONS_H

#pragma interface
#include "CHBLogFuncMethodUnclassified.h"
#include "CHBParaString.h"
#include "CHBParaNumber.h"

class CSDARSTunerMethodfa3 : public CHBLogFuncMethodUnclassified {
public:
    CSDARSTunerMethodfa3();
    virtual ~CSDARSTunerMethodfa3();
    virtual void createParams(CHBMethodSession *session);
    virtual void initParams(CHBMethodSession *session);

private:
    CHBParaUInt8 m_parameter0;
    CHBParaUInt8 m_parameter1;
    CHBParaUInt8 m_parameter2;
    CHBParaUInt8 m_parameter3;
    CHBParaUInt8 m_parameter4;
    CHBParaString m_parameter5;
    CHBParaUInt8 m_parameter6;
    CHBParaUInt8 m_parameter7;
};

#endif
