#ifndef CSDARSTUNERRECORDFUNCTIONS_H
#define CSDARSTUNERRECORDFUNCTIONS_H

#pragma interface
#include "CHBLogFuncPropRecord.h"
#include "CHBParaString.h"
#include "CHBParaNumber.h"

class CSDARSTunerRecordf02 : public CHBLogFuncPropRecord {
public:
    CSDARSTunerRecordf02();
    virtual ~CSDARSTunerRecordf02();

private:
    CHBParaUInt8 m_parameter0;
    CHBParaUInt8 m_parameter1;
    CHBParaUInt8 m_parameter2;
};

class CSDARSTunerRecordf12 : public CHBLogFuncPropRecord {
public:
    CSDARSTunerRecordf12();
    virtual ~CSDARSTunerRecordf12();

private:
    CHBParaUInt8 m_parameter0;
    CHBParaUInt8 m_parameter1;
    CHBParaString m_parameter2;
    CHBParaString m_parameter3;
    CHBParaUInt8 m_parameter4;
    CHBParaUInt8 m_parameter5;
};

class CSDARSTunerRecordf15 : public CHBLogFuncPropRecord {
public:
    CSDARSTunerRecordf15();
    virtual ~CSDARSTunerRecordf15();

private:
    CHBParaUInt8 m_parameter0;
    CHBParaString m_parameter1;
    CHBParaString m_parameter2;
    CHBParaString m_parameter3;
    CHBParaString m_parameter4;
    CHBParaString m_parameter5;
    CHBParaString m_parameter6;
    CHBParaString m_parameter7;
};

class CSDARSTunerRecordf51 : public CHBLogFuncPropRecord {
public:
    CSDARSTunerRecordf51();
    virtual ~CSDARSTunerRecordf51();

private:
    CHBParaUInt8 m_parameter0;
    CHBParaUInt8 m_parameter1;
    CHBParaUInt8 m_parameter2;
    CHBParaUInt8 m_parameter3;
    CHBParaUInt8 m_parameter4;
    CHBParaUInt8 m_parameter5;
    CHBParaUInt8 m_parameter6;
    CHBParaUInt8 m_parameter7;
};

#endif
