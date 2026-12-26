#ifndef CMOSTARRAYPROPERTY_H
#define CMOSTARRAYPROPERTY_H

#pragma interface

#include "CMostField.h"
#include "CMostPropertyBase.h"

class CMostArrayBase : public CMostPropertyBase {
public:
    virtual ~CMostArrayBase();

    int m_4[3];
    int m_10;
    int m_14;
    unsigned short m_functionId;
    int m_opTypes;
    int m_20[26];
    CMostConnection *m_connection;
    int m_8c[23];
    int m_e8;
};

class CMostArrayProperty : public CMostArrayBase {
public:
    CMostArrayProperty(CMostConnection *connection);
    virtual ~CMostArrayProperty();
    virtual void v2();
    virtual void resize(unsigned rows);
    void reset() __asm__("FUN_08c6d80c");
    void setPartial(int partial) __asm__("FUN_08c6d924");

    CMostFieldList m_setFields;
    int m_114[5];
    CMostFieldList m_changeFields;
    CMostFieldList m_fields;
    CMostIndexRange m_fieldRange;
    CMostIndexRange m_indexRange;
    CMostIndexRange m_190;
    CMostIndexRange m_19c;
    unsigned char m_maxRows;
    unsigned char m_columns;
    unsigned char m_rows;
    int m_1ac;
    int m_1b0[2];
};

#endif
