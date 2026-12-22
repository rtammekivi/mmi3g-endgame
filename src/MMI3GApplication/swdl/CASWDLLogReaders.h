#ifndef CASWDLLOGREADERS_H
#define CASWDLLOGREADERS_H

#pragma interface

#include "CSWString.h"

class CASWDLLogGeneralInfoReader {
public:
    CASWDLLogGeneralInfoReader();
    virtual ~CASWDLLogGeneralInfoReader();
};

class CASWDLLogGeneralInfoReaderV0 : public CASWDLLogGeneralInfoReader {
public:
    CASWDLLogGeneralInfoReaderV0();
    virtual ~CASWDLLogGeneralInfoReaderV0();

private:
    char m_4[92];
};

class CASWDLLogPreConditionReader {
public:
    CASWDLLogPreConditionReader();
    virtual ~CASWDLLogPreConditionReader();
};

class CASWDLLogPreConditionReaderV0 : public CASWDLLogPreConditionReader {
public:
    CASWDLLogPreConditionReaderV0();
    virtual ~CASWDLLogPreConditionReaderV0();

private:
    char m_4[56];
};

class CASWDLLogPreConditionReaderV1 : public CASWDLLogPreConditionReader {
public:
    CASWDLLogPreConditionReaderV1();
    virtual ~CASWDLLogPreConditionReaderV1();

private:
    char m_4[56];
};

class CASWDLLogPostConditionReader {
public:
    CASWDLLogPostConditionReader();
    virtual ~CASWDLLogPostConditionReader();
};

class CASWDLLogPostConditionReaderV0 : public CASWDLLogPostConditionReader {
public:
    CASWDLLogPostConditionReaderV0();
    virtual ~CASWDLLogPostConditionReaderV0();

private:
    char m_4[92];
};

class CASWDLLogPostConditionReaderV1 : public CASWDLLogPostConditionReader {
public:
    CASWDLLogPostConditionReaderV1();
    virtual ~CASWDLLogPostConditionReaderV1();

private:
    char m_4[92];
};

#endif
