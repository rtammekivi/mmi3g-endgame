#ifndef CMOSTTUNERPROPERTIES_H
#define CMOSTTUNERPROPERTIES_H

#include "CMostSequenceProperties.h"

class CMostScalarProperty : public CMostPropertyBase {
public:
    CMostScalarProperty(CMostConnection *connection);
    virtual ~CMostScalarProperty();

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

class CMostUnclassifiedProperty : public CMostPropertyBase {
public:
    CMostUnclassifiedProperty(CMostConnection *connection);
    virtual ~CMostUnclassifiedProperty();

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

class CMostTunerProperty450 : public CMostScalarProperty {
public:
    CMostTunerProperty450();
    virtual ~CMostTunerProperty450();

private:
    CMostFlagField m_field0;
};

class CMostTunerProperty451 : public CMostScalarProperty {
public:
    CMostTunerProperty451();
    virtual ~CMostTunerProperty451();

private:
    CMostFlagField m_field0;
};

class CMostTunerProperty456 : public CMostScalarProperty {
public:
    CMostTunerProperty456();
    virtual ~CMostTunerProperty456();

private:
    CMostFlagField m_field0;
};

class CMostTunerPropertyc09 : public CMostScalarProperty {
public:
    CMostTunerPropertyc09();
    virtual ~CMostTunerPropertyc09();

private:
    CMostByteField m_field0;
};

class CMostTunerPropertyc35 : public CMostScalarProperty {
public:
    CMostTunerPropertyc35();
    virtual ~CMostTunerPropertyc35();

private:
    CMostFlagField m_field0;
};

class CMostTunerPropertycb4 : public CMostScalarProperty {
public:
    CMostTunerPropertycb4();
    virtual ~CMostTunerPropertycb4();

private:
    CMostFlagField m_field0;
};

class CMostTunerPropertyf01 : public CMostScalarProperty {
public:
    CMostTunerPropertyf01();
    virtual ~CMostTunerPropertyf01();

private:
    CMostFlagField m_field0;
};

class CMostTunerPropertyf0e : public CMostUnclassifiedProperty {
public:
    CMostTunerPropertyf0e();
    virtual ~CMostTunerPropertyf0e();

private:
    CMostByteField m_field0;
    CMostByteField m_field1;
    CMostLongField m_field2;
    CMostByteField m_field3;
    CMostByteField m_field4;
    CMostLongField m_field5;
    CMostByteField m_field6;
    CMostByteField m_field7;
    CMostLongField m_field8;
    CMostByteField m_field9;
    CMostByteField m_field10;
    CMostLongField m_field11;
    CMostByteField m_field12;
    CMostByteField m_field13;
    CMostLongField m_field14;
};

class CMostTunerPropertyf11 : public CMostScalarProperty {
public:
    CMostTunerPropertyf11();
    virtual ~CMostTunerPropertyf11();

private:
    CMostFlagField m_field0;
};

class CMostTunerPropertyfa1 : public CMostScalarProperty {
public:
    CMostTunerPropertyfa1();
    virtual ~CMostTunerPropertyfa1();

private:
    CMostFlagField m_field0;
};

class CMostTunerPropertyf1c : public CMostScalarProperty {
public:
    CMostTunerPropertyf1c();
    virtual ~CMostTunerPropertyf1c();

private:
    CMostFlagField m_field0;
};

#endif
