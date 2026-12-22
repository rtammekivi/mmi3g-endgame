#ifndef CMOSTSTRUCTPROPERTIES_H
#define CMOSTSTRUCTPROPERTIES_H

#pragma interface

#include "CMostSequenceProperties.h"

class CMostStructProperty : public CMostPropertyBase {
public:
    CMostStructProperty(CMostConnection *connection);
    virtual ~CMostStructProperty();

    int m_4[3];
    int m_10;
    int m_14;
    unsigned short m_functionId;
    int m_opTypes;
    int m_20[50];
    int m_e8;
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
};

class CMostSequence43f : public CMostStructProperty {
public:
    CMostSequence43f();
    virtual ~CMostSequence43f();

private:
    CMostWordField m_field0;
    CMostWordField m_field1;
    CMostByteField m_field2;
    CMostByteField m_field3;
    CMostByteField m_field4;
    CMostByteField m_field5;
    CMostByteField m_field6;
    CMostSignedByteField m_field7;
    CMostSignedByteField m_field8;
    CMostSignedByteField m_field9;
    CMostSignedByteField m_field10;
    CMostSignedByteField m_field11;
    CMostSignedByteField m_field12;
    CMostByteField m_field13;
};

class CMostSequence440 : public CMostStructProperty {
public:
    CMostSequence440();
    virtual ~CMostSequence440();

private:
    CMostSignedLongField m_field0;
    CMostSignedLongField m_field1;
    CMostByteField m_field2;
    CMostByteField m_field3;
    CMostByteField m_field4;
    CMostSignedWordField m_field5;
    CMostByteField m_field6;
    CMostSignedByteField m_field7;
    CMostWordField m_field8;
    CMostByteField m_field9;
    CMostByteField m_field10;
    CMostByteField m_field11;
    CMostByteField m_field12;
    CMostByteField m_field13;
};

class CMostSequencedf4 : public CMostSequenceProperty {
public:
    CMostSequencedf4();
    virtual ~CMostSequencedf4();

private:
    CMostByteField m_field0;
    CMostSignedLongField m_field1;
    CMostByteField m_field2;
    CMostSignedLongField m_field3;
};

class CMostSequencef46 : public CMostStructProperty {
public:
    CMostSequencef46();
    virtual ~CMostSequencef46();

private:
    CMostNumberField m_field0;
    CMostNumberField m_field1;
    CMostNumberField m_field2;
    CMostNumberField m_field3;
    CMostFlagField m_field4;
    CMostNumberField m_field5;
    CMostNumberField m_field6;
    CMostNumberField m_field7;
    CMostNumberField m_field8;
    CMostStreamField m_field9;
};

#endif
