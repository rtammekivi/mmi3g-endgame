#ifndef CTIMTUNERRECORDFUNCTIONS_H
#define CTIMTUNERRECORDFUNCTIONS_H

#pragma interface
#include "CHBLogFuncPropRecord.h"
#include "CHBParaNumber.h"

class CTIMTunerRecord200 : public CHBLogFuncPropRecord {
public:
    CTIMTunerRecord200();
    virtual ~CTIMTunerRecord200();

private:
    CHBParaUInt8 m_parameter0;
    CHBParaUInt16 m_parameter1;
};

class CTIMTunerRecord203 : public CHBLogFuncPropRecord {
public:
    CTIMTunerRecord203();
    virtual ~CTIMTunerRecord203();

private:
    CHBParaUInt8 m_parameter0;
    CHBParaUInt8 m_parameter1;
    CHBParaUInt8 m_parameter2;
    CHBParaUInt8 m_parameter3;
    CHBParaUInt8 m_parameter4;
    CHBParaUInt16 m_parameter5;
};

class CTIMTunerRecord401 : public CHBLogFuncPropRecord {
public:
    CTIMTunerRecord401();
    virtual ~CTIMTunerRecord401();

private:
    CHBParaUInt8 m_parameter0;
    CHBParaUInt8 m_parameter1;
};

class CTIMTunerRecord404 : public CHBLogFuncPropRecord {
public:
    CTIMTunerRecord404();
    virtual ~CTIMTunerRecord404();

private:
    CHBParaUInt8 m_parameter0;
    CHBParaFlag m_parameter1;
};

#endif
