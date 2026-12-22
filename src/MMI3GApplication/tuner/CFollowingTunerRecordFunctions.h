#ifndef CFOLLOWINGTUNERRECORDFUNCTIONS_H
#define CFOLLOWINGTUNERRECORDFUNCTIONS_H

#pragma interface
#include "CHBLogFuncPropRecord.h"
#include "CHBParaNumber.h"

class CFollowingTunerRecord200 : public CHBLogFuncPropRecord {
public:
    CFollowingTunerRecord200();
    virtual ~CFollowingTunerRecord200();

private:
    CHBParaFlag m_parameter0;
    CHBParaUInt8 m_parameter1;
    CHBParaUInt16 m_parameter2;
    CHBParaShortStream m_parameter3;
};

class CFollowingTunerRecord201 : public CHBLogFuncPropRecord {
public:
    CFollowingTunerRecord201();
    virtual ~CFollowingTunerRecord201();

private:
    CHBParaFlag m_parameter0;
    CHBParaUInt16 m_parameter1;
    CHBParaUInt16 m_parameter2;
};

class CFollowingTunerRecord202 : public CHBLogFuncPropRecord {
public:
    CFollowingTunerRecord202();
    virtual ~CFollowingTunerRecord202();

private:
    CHBParaUInt16 m_parameter0;
    CHBParaShortStream m_parameter1;
};

class CFollowingTunerRecordf00 : public CHBLogFuncPropRecord {
public:
    CFollowingTunerRecordf00();
    virtual ~CFollowingTunerRecordf00();

private:
    CHBParaUInt16 m_parameter0;
    CHBParaUInt8 m_parameter1;
    CHBParaUInt8 m_parameter2;
    CHBParaUInt8 m_parameter3;
    CHBParaUInt8 m_parameter4;
};

#endif
