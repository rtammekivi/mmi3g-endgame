#ifndef CDABTUNERRECORDFUNCTIONS_H
#define CDABTUNERRECORDFUNCTIONS_H

#pragma interface
#include "CHBLogFuncPropRecord.h"
#include "CHBParaNumber.h"

class CDABTunerRecordf0a : public CHBLogFuncPropRecord {
public:
    CDABTunerRecordf0a();
    virtual ~CDABTunerRecordf0a();

private:
    CHBParaUInt8 m_parameter0;
    CHBParaUInt8 m_parameter1;
    CHBParaUInt8 m_parameter2;
    CHBParaUInt8 m_parameter3;
    CHBParaUInt8 m_parameter4;
    CHBParaUInt16 m_parameter5;
    CHBParaUInt16 m_parameter6;
    CHBParaUInt16 m_parameter7;
};

class CDABTunerRecordf0d : public CHBLogFuncPropRecord {
public:
    CDABTunerRecordf0d();
    virtual ~CDABTunerRecordf0d();

private:
    CHBParaUInt8 m_parameter0;
    CHBParaUInt8 m_parameter1;
    CHBParaUInt8 m_parameter2;
    CHBParaUInt8 m_parameter3;
    CHBParaUInt8 m_parameter4;
    CHBParaUInt8 m_parameter5;
    CHBParaUInt8 m_parameter6;
};

class CDABTunerRecordc02 : public CHBLogFuncPropRecord {
public:
    CDABTunerRecordc02();
    virtual ~CDABTunerRecordc02();

private:
    CHBParaUInt32 m_parameter0;
    CHBParaUInt8 m_parameter1;
    CHBParaShortStream m_parameter2;
};

#endif
