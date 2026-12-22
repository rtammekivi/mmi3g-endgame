#ifndef CCARCDEFRECORDFUNCTIONS_H
#define CCARCDEFRECORDFUNCTIONS_H

#pragma interface
#include "CHBLogFuncPropUnclassified.h"
#include "CHBParaNumber.h"

class CCarCDEFRecord407 : public CHBLogFuncPropUnclassified {
public:
    CCarCDEFRecord407();
    virtual ~CCarCDEFRecord407();

private:
    CHBParaUInt8 m_parameter0;
    CHBParaUInt8 m_parameter1;
    CHBParaUInt8 m_parameter2;
    CHBParaUInt8 m_parameter3;
    CHBParaFlag m_parameter4;
    CHBParaFlag m_parameter5;
    CHBParaFlag m_parameter6;
    CHBParaFlag m_parameter7;
    CHBParaUInt8 m_parameter8;
    CHBParaUInt8 m_parameter9;
    CHBParaUInt8 m_parameter10;
    CHBParaFlag m_parameter11;
    CHBParaFlag m_parameter12;
};

class CCarCDEFRecord40a : public CHBLogFuncPropUnclassified {
public:
    CCarCDEFRecord40a();
    virtual ~CCarCDEFRecord40a();

private:
    CHBParaUInt8 m_parameter0;
    CHBParaUInt8 m_parameter1;
    CHBParaUInt8 m_parameter2;
    CHBParaUInt8 m_parameter3;
    CHBParaUInt8 m_parameter4;
    CHBParaUInt8 m_parameter5;
    CHBParaUInt8 m_parameter6;
    CHBParaUInt8 m_parameter7;
    CHBParaFlag m_parameter8;
    CHBParaFlag m_parameter9;
    CHBParaFlag m_parameter10;
    CHBParaFlag m_parameter11;
    CHBParaUInt8 m_parameter12;
};

class CCarCDEFRecord451 : public CHBLogFuncPropUnclassified {
public:
    CCarCDEFRecord451();
    virtual ~CCarCDEFRecord451();

private:
    CHBParaFlag m_parameter0;
    CHBParaFlag m_parameter1;
    CHBParaFlag m_parameter2;
    CHBParaFlag m_parameter3;
    CHBParaFlag m_parameter4;
    CHBParaFlag m_parameter5;
    CHBParaFlag m_parameter6;
    CHBParaFlag m_parameter7;
    CHBParaFlag m_parameter8;
    CHBParaFlag m_parameter9;
    CHBParaFlag m_parameter10;
    CHBParaFlag m_parameter11;
    CHBParaUInt8 m_parameter12;
    CHBParaUInt8 m_parameter13;
    CHBParaUInt8 m_parameter14;
    CHBParaUInt8 m_parameter15;
    CHBParaUInt8 m_parameter16;
};

class CCarCDEFRecord510 : public CHBLogFuncPropUnclassified {
public:
    CCarCDEFRecord510();
    virtual ~CCarCDEFRecord510();

private:
    CHBParaFlag m_parameter0;
    CHBParaFlag m_parameter1;
    CHBParaFlag m_parameter2;
    CHBParaFlag m_parameter3;
    CHBParaFlag m_parameter4;
    CHBParaFlag m_parameter5;
    CHBParaFlag m_parameter6;
    CHBParaFlag m_parameter7;
    CHBParaFlag m_parameter8;
    CHBParaFlag m_parameter9;
    CHBParaUInt8 m_parameter10;
    CHBParaFlag m_parameter11;
};

#endif
