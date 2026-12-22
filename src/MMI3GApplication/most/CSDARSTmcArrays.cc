/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CMostWordFieldC1EjRK14SMostWordRange=0x0809cc98 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN14CMostTextFieldC1Ei=0x0809b8c0 */
#pragma interface

#include "CMostSequenceProperties.h"

extern const SMostWordRange sWordRange __asm__("d_09a6b9f8");
extern const SMostByteRange sByteRange2 __asm__("d_09a76df0");
extern const SMostByteRange sByteRange3 __asm__("d_09a76de0");

struct SMostRecord {
    int m_0;
    unsigned short m_tag;
    int m_8;
    CMostParameterList m_fields;
    CMostParameterList m_setFields;
    CMostParameterList m_getFields;
    CMostParameterList m_statusFields;
    CMostParameterList m_92;
    CMostParameterList m_changeFields;
    CMostIndexRange m_fieldRange;
    CMostIndexRange m_statusRange;
    CMostIndexRange m_changeRange;
};

class CSDARSTmcArray {
public:
    CSDARSTmcArray();
    virtual ~CSDARSTmcArray();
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
    virtual void prepareRecord(unsigned short tag);
};

class CSDARSTmcArrayA : public CSDARSTmcArray {
public:
    CSDARSTmcArrayA();
    virtual ~CSDARSTmcArrayA();
    void createRecord(SMostRecord *record) __asm__("FUN_081f90a4");
    void resetRecord(SMostRecord *record) __asm__("FUN_081f91ec");
};

class CSDARSTmcArrayB : public CSDARSTmcArray {
public:
    CSDARSTmcArrayB();
    virtual ~CSDARSTmcArrayB();
    void createRecord(SMostRecord *record) __asm__("FUN_081f9634");
    void resetRecord(SMostRecord *record) __asm__("FUN_081f9760");
};

class CSDARSTmcArrayC : public CSDARSTmcArray {
public:
    CSDARSTmcArrayC();
    virtual ~CSDARSTmcArrayC();
    void createRecord(SMostRecord *record) __asm__("FUN_081f9d40");
    void resetRecord(SMostRecord *record) __asm__("FUN_081f9e68");
};

void CSDARSTmcArrayA::createRecord(SMostRecord *record)
{
    if (record) {
        CMostWordField *field0 = new CMostWordField(0, sWordRange);
        record->m_fields.add(field0);
        CMostWordField *field1 = new CMostWordField(0, sWordRange);
        record->m_fields.add(field1);
        CMostWordField *field2 = new CMostWordField(0, sWordRange);
        record->m_fields.add(field2);
        CMostByteField *field3 = new CMostByteField(0, sByteRange2);
        record->m_fields.add(field3);
        record->m_statusFields.setAccess(2);
        record->m_statusFields.add(field3);
        record->m_setFields.setAccess(0);
        record->m_getFields.setAccess(4);
        record->m_getFields.add(field0);
        record->m_getFields.add(field1);
        record->m_getFields.add(field2);
        record->m_changeFields.setAccess(1);
        record->m_statusRange.set(2, 0);
        record->m_fieldRange.set(0, 0);
        record->m_fieldRange.set(4, 0);
        record->m_changeRange.set(1, 0);
    }
}

void CSDARSTmcArrayA::resetRecord(SMostRecord *record)
{
    if (record) {
        prepareRecord(record->m_tag);
        record->m_fields.at(0)->initialize();
        record->m_fields.at(1)->initialize();
        record->m_fields.at(2)->initialize();
        record->m_fields.at(3)->initialize();
    }
}

void CSDARSTmcArrayB::createRecord(SMostRecord *record)
{
    if (record) {
        CMostWordField *field0 = new CMostWordField(0, sWordRange);
        record->m_fields.add(field0);
        CMostTextField *field1 = new CMostTextField(32);
        record->m_fields.add(field1);
        CMostByteField *field2 = new CMostByteField(0, sByteRange3);
        record->m_fields.add(field2);
        record->m_statusFields.setAccess(2);
        record->m_statusFields.add(field2);
        record->m_setFields.setAccess(3);
        record->m_setFields.add(field0);
        record->m_setFields.add(field1);
        record->m_getFields.setAccess(0);
        record->m_changeFields.setAccess(1);
        record->m_statusRange.set(2, 0);
        record->m_fieldRange.set(3, 0);
        record->m_fieldRange.set(0, 0);
        record->m_changeRange.set(1, 0);
    }
}

void CSDARSTmcArrayB::resetRecord(SMostRecord *record)
{
    if (record) {
        prepareRecord(record->m_tag);
        record->m_fields.at(0)->initialize();
        record->m_fields.at(1)->initialize();
        record->m_fields.at(2)->initialize();
    }
}

void CSDARSTmcArrayC::createRecord(SMostRecord *record)
{
    if (record) {
        CMostWordField *field0 = new CMostWordField(0, sWordRange);
        record->m_fields.add(field0);
        CMostWordField *field1 = new CMostWordField(0, sWordRange);
        record->m_fields.add(field1);
        CMostTextField *field2 = new CMostTextField(32);
        record->m_fields.add(field2);
        record->m_statusFields.setAccess(3);
        record->m_statusFields.add(field1);
        record->m_statusFields.add(field2);
        record->m_setFields.setAccess(3);
        record->m_setFields.add(field0);
        record->m_setFields.add(field1);
        record->m_getFields.setAccess(0);
        record->m_changeFields.setAccess(1);
        record->m_statusRange.set(3, 0);
        record->m_fieldRange.set(3, 0);
        record->m_fieldRange.set(0, 0);
        record->m_changeRange.set(1, 0);
    }
}

void CSDARSTmcArrayC::resetRecord(SMostRecord *record)
{
    if (record) {
        prepareRecord(record->m_tag);
        record->m_fields.at(0)->initialize();
        record->m_fields.at(1)->initialize();
        record->m_fields.at(2)->initialize();
    }
}
