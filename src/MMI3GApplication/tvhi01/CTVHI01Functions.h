#ifndef CTVHI01FUNCTIONS_H
#define CTVHI01FUNCTIONS_H

#include "../most/CMostArrayProperty.h"
#include "../most/CMostSequenceProperties.h"

#pragma interface

class CTVEpgListFunction : public CMostArrayProperty {
public:
    CTVEpgListFunction();
    virtual ~CTVEpgListFunction();
    virtual void resize(unsigned rows) __asm__("FUN_090261b8");
    void reset() __asm__("FUN_0902493c");

    CMostNumberVector m_column0;
    CMostNumberVector m_column1;
    CMostStringVector m_column2;
    CMostStringVector m_column3;
    CMostNumberVector m_column4;
    CMostNumberVector m_column5;
    CMostNumberVector m_column6;
    CMostNumberVector m_column7;
    CMostStringVector m_column8;
    CMostNumberVector m_column9;
    CMostNumberVector m_column10;
    CMostNumberVector m_column11;
    CMostNumberVector m_column12;
};

class CTVProgramListFunction : public CMostArrayProperty {
public:
    CTVProgramListFunction();
    virtual ~CTVProgramListFunction();
    virtual void resize(unsigned rows) __asm__("FUN_090265d4");
    void reset() __asm__("FUN_09024ba0");

    CMostNumberVector m_column0;
    CMostStringVector m_column1;
    CMostNumberVector m_column2;
    CMostNumberVector m_column3;
};

class CTVArray207 : public CMostArrayProperty {
public:
    CTVArray207();
    virtual ~CTVArray207();
    virtual void resize(unsigned rows) __asm__("FUN_090267b0");
    void reset() __asm__("FUN_09024c74");

    CMostNumberVector m_column0;
    CMostStringVector m_column1;
    CMostNumberVector m_column2;
    CMostNumberVector m_column3;
    CMostStringVector m_column4;
    CMostFlagVector m_column5;
    CMostNumberVector m_column6;
    CMostNumberVector m_column7;
    CMostNumberVector m_column8;
};

class CMostChangeRange : public CMostIndexRange {
public:
    int isSet(int index) const __asm__("FUN_0809b520");
    void mark(int index) __asm__("FUN_0809b566");
};

class CTVUnclassifiedProperty : public CMostPropertyBase {
public:
    CTVUnclassifiedProperty(CMostConnection *connection);
    virtual ~CTVUnclassifiedProperty();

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
    CMostParameterList m_requestFields;
    CMostParameterList m_statusFields;
    CMostParameterList m_164;
    CMostChangeRange m_requestRange;
    CMostChangeRange m_statusRange;
    CMostChangeRange m_getRange;
    CMostChangeRange m_setRange;
};

class CTVEpgDetailsFunction : public CTVUnclassifiedProperty {
public:
    CTVEpgDetailsFunction();
    virtual ~CTVEpgDetailsFunction();
    int markAll() __asm__("FUN_09023940");

private:
    CMostLongField m_field0;
    CMostByteField m_field1;
    CMostStringField m_field2;
    CMostByteField m_field3;
    CMostByteField m_field4;
    CMostByteField m_field5;
    CMostByteField m_field6;
    CMostByteField m_field7;
    CMostByteField m_field8;
    CMostByteField m_field9;
    CMostStringField m_field10;
    CMostStringField m_field11;
    CMostStringField m_field12;
    CMostStringField m_field13;
    CMostStringField m_field14;
    CMostByteField m_field15;
    CMostByteField m_field16;
    CMostByteField m_field17;
    CMostByteField m_field18;
    CMostByteField m_field19;
    CMostByteField m_field20;
    CMostByteField m_field21;
    CMostStringField m_field22;
    CMostStringField m_field23;
    CMostStringField m_field24;
    CMostStringField m_field25;
};

class CTVTunedProgramFunction : public CMostSequenceProperty {
public:
    CTVTunedProgramFunction();
    virtual ~CTVTunedProgramFunction();

private:
    CMostLongField m_field0;
    CMostStringField m_field1;
    CMostStringField m_field2;
    CMostByteField m_field3;
    CMostByteField m_field4;
    CMostByteField m_field5;
    CMostByteField m_field6;
    CMostByteField m_field7;
    CMostByteField m_field8;
    CMostFlagField m_field9;
    CMostFlagField m_field10;
    CMostFlagField m_field11;
    CMostFlagField m_field12;
    CMostFlagField m_field13;
    CMostByteField m_field14;
    CMostByteField m_field15;
    CMostByteField m_field16;
    CMostByteField m_field17;
    CMostByteField m_field18;
    CMostByteField m_field19;
    CMostByteField m_field20;
    CMostByteField m_field21;
    CMostStringField m_field22;
    CMostByteField m_field23;
};

#endif
