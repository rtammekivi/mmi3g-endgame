#ifndef CMOSTMETHODBASE501_H
#define CMOSTMETHODBASE501_H

#pragma interface

#include "CMostSequenceProperties.h"

class CMostSettings {
public:
    virtual int value0();
    virtual int value1();
    virtual int value2();
    virtual int value3();
    virtual int value4();
    virtual int value5();
    virtual int value6();
    virtual int value7();
    virtual int value8();
    virtual int value9();
    virtual int value10();
    virtual int value11();
    virtual int value12();
    virtual int value13();
    virtual int value14();
    virtual int value15();
    virtual int value16();
    virtual int value17();
    virtual int value18();
    virtual int value19();
    virtual int value20();
    virtual int value21();
    virtual int value22();
    virtual int value23();
    virtual int value24();
};

CMostSettings *getMostSettings() __asm__("FUN_0855666c");
CMostConnection *openMostConnection(CMostDevice *device, int a, int b, int c, int d, int e, int f, int g, int h, int i,
                                    int j, int k, int l, int m, int n, int o, int p, int q, int r, int s, int t)
    __asm__("FUN_08c59334");

inline void assign(int &field, const int &value)
{
    field = value;
}

class CMostRow;

class CMostMethodBase501 {
public:
    CMostMethodBase501(CMostConnection *connection);
    virtual ~CMostMethodBase501();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void selectRow(unsigned short key);
    CMostField *rowField(unsigned short key, int index, int opType, CMostRow **row) __asm__("FUN_08c65998");

    int m_4[3];
    int m_10;
    int m_14;
    unsigned short m_functionId;
    int m_opTypes;
    int m_20[50];
    CMostParameterList m_resultFields;
    CMostParameterList m_resultAckFields;
    CMostParameterList m_startFields;
    CMostParameterList m_124;
    CMostParameterList m_errorFields;
    CMostIndexRange m_resultRange;
    CMostIndexRange m_startRange;
    CMostIndexRange m_errorRange;
    int m_170;
    int m_174;
    int m_178[6];
    int m_190;
    int m_194[7];
};

#endif
