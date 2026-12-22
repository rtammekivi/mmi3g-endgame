#ifndef CMOSTSEQUENCEPROPERTIES_H
#define CMOSTSEQUENCEPROPERTIES_H

#pragma interface

#include "CMostField.h"
#include "CMostPropertyBase.h"

class CMostParameterList {
public:
    void setAccess(int access) __asm__("FUN_0809e120");
    void add(CMostField *field) __asm__("FUN_0809e178");
    int count() const __asm__("FUN_0809e080");
    CMostField *at(int index) const __asm__("FUN_0809e138");

private:
    int m_0[5];
};

class CMostValidity {
public:
    void operator=(int valid) { m_0 = valid; }

private:
    int m_0;
};

class CMostSequenceProperty : public CMostPropertyBase {
public:
    CMostSequenceProperty(CMostConnection *connection);
    virtual ~CMostSequenceProperty();

    int m_4[3];
    int m_10;
    int m_14;
    unsigned short m_functionId;
    int m_opTypes;
    int m_20[26];
    CHBLogFuncConfig *m_config;
    int m_8c[23];
    CMostValidity m_e8;
    CMostParameterList m_setFields;
    CMostParameterList m_getParameters;
    CMostParameterList m_setParameters;
    CMostParameterList m_changeFields;
    CMostParameterList m_13c;
    CMostParameterList m_statusFields;
    CMostParameterList m_164;
    CMostIndexRange m_fieldRange;
    CMostIndexRange m_changeRange;
    CMostIndexRange m_getRange;
    CMostIndexRange m_setRange;
    unsigned char m_fieldCount;
};

class CMostSequence424 : public CMostSequenceProperty {
public:
    CMostSequence424();
    virtual ~CMostSequence424();

private:
    CMostStringField m_field0;
    CMostByteField m_field1;
};

class CMostSequence466 : public CMostSequenceProperty {
public:
    CMostSequence466();
    virtual ~CMostSequence466();

private:
    CMostByteField m_field0;
    CMostByteField m_field1;
};

class CMostSequence490 : public CMostSequenceProperty {
public:
    CMostSequence490();
    virtual ~CMostSequence490();

private:
    CMostByteField m_field0;
    CMostByteField m_field1;
    CMostWordField m_field2;
};

class CMostSequence491 : public CMostSequenceProperty {
public:
    CMostSequence491();
    virtual ~CMostSequence491();

private:
    CMostByteField m_field0;
    CMostByteField m_field1;
    CMostByteField m_field2;
    CMostByteField m_field3;
};

class CMostSequence510 : public CMostSequenceProperty {
public:
    CMostSequence510();
    virtual ~CMostSequence510();

private:
    CMostWordField m_field0;
    CMostWordField m_field1;
    CMostWordField m_field2;
};

class CMostSequence511 : public CMostSequenceProperty {
public:
    CMostSequence511();
    virtual ~CMostSequence511();

private:
    CMostWordField m_field0;
    CMostWordField m_field1;
    CMostByteField m_field2;
    CMostByteField m_field3;
    CMostStringField m_field4;
};

class CMostSequence514 : public CMostSequenceProperty {
public:
    CMostSequence514();
    virtual ~CMostSequence514();

private:
    CMostByteField m_field0;
    CMostByteField m_field1;
};

class CMostSequencec4f : public CMostSequenceProperty {
public:
    CMostSequencec4f();
    virtual ~CMostSequencec4f();

private:
    CMostByteField m_field0;
    CMostStringField m_field1;
    CMostByteField m_field2;
    CMostFlagField m_field3;
    CMostByteField m_field4;
    CMostByteField m_field5;
};

class CMostSequencec50 : public CMostSequenceProperty {
public:
    CMostSequencec50();
    virtual ~CMostSequencec50();

private:
    CMostByteField m_field0;
    CMostByteField m_field1;
    CMostByteField m_field2;
};

class CMostSequencec52 : public CMostSequenceProperty {
public:
    CMostSequencec52();
    virtual ~CMostSequencec52();

private:
    CMostByteField m_field0;
    CMostByteField m_field1;
    CMostFlagField m_field2;
    CMostByteField m_field3;
};

class CMostSequencec54 : public CMostSequenceProperty {
public:
    CMostSequencec54();
    virtual ~CMostSequencec54();

private:
    CMostByteField m_field0;
    CMostByteField m_field1;
};

class CMostSequenced19 : public CMostSequenceProperty {
public:
    CMostSequenced19();
    virtual ~CMostSequenced19();

private:
    CMostSignedWordField m_field0;
    CMostSignedWordField m_field1;
    CMostSignedWordField m_field2;
    CMostSignedByteField m_field3;
    CMostSignedByteField m_field4;
    CMostSignedByteField m_field5;
    CMostSignedByteField m_field6;
    CMostSignedByteField m_field7;
    CMostSignedByteField m_field8;
    CMostSignedByteField m_field9;
    CMostSignedByteField m_field10;
    CMostSignedByteField m_field11;
    CMostSignedByteField m_field12;
    CMostSignedByteField m_field13;
    CMostSignedByteField m_field14;
    CMostSignedByteField m_field15;
    CMostSignedByteField m_field16;
    CMostSignedByteField m_field17;
    CMostSignedByteField m_field18;
    CMostSignedByteField m_field19;
    CMostSignedByteField m_field20;
    CMostSignedByteField m_field21;
    CMostSignedByteField m_field22;
    CMostSignedByteField m_field23;
    CMostSignedByteField m_field24;
    CMostSignedByteField m_field25;
    CMostSignedByteField m_field26;
};

#endif
