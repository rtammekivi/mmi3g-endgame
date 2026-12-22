#ifndef CMOSTROWMETHODS_H
#define CMOSTROWMETHODS_H

#pragma interface

#include "CMostMethodBase501.h"

class CMostRow {
public:
    int m_0;
    unsigned short m_key;
    int m_8;
    CMostParameterList m_fields;
    CMostParameterList m_resultFields;
    CMostParameterList m_resultAckFields;
    CMostParameterList m_startFields;
    CMostParameterList m_5c;
    CMostParameterList m_errorFields;
    CMostIndexRange m_resultRange;
    CMostIndexRange m_startRange;
    CMostIndexRange m_errorRange;
};

class CMostMethod251 : public CMostMethodBase501 {
public:
    CMostMethod251();
    virtual ~CMostMethod251();
    virtual void createFields(CMostRow *row) __asm__("FUN_0818c50c");
    virtual void resetFields(CMostRow *row) __asm__("FUN_0818c600");
};

class CMostMethod253 : public CMostMethodBase501 {
public:
    CMostMethod253();
    virtual ~CMostMethod253();
    virtual void createFields(CMostRow *row) __asm__("FUN_0818cf80");
    virtual void resetFields(CMostRow *row) __asm__("FUN_0818d0a8");
};

class CMostMethod254 : public CMostMethodBase501 {
public:
    CMostMethod254();
    virtual ~CMostMethod254();
    virtual void createFields(CMostRow *row) __asm__("FUN_0818d5c0");
    virtual void resetFields(CMostRow *row) __asm__("FUN_0818d718");

private:
    CMostSignedWordField m_field0;
    CMostStreamField m_field1;
    CMostByteField m_field2;
    CMostByteField m_field3;
    CMostStreamField m_field4;
};

class CMostMethod255 : public CMostMethodBase501 {
public:
    CMostMethod255();
    virtual ~CMostMethod255();
    virtual void createFields(CMostRow *row) __asm__("FUN_0818dcec");
    virtual void resetFields(CMostRow *row) __asm__("FUN_0818de58");

private:
    CMostSignedWordField m_field0;
    CMostStreamField m_field1;
    CMostStringField m_field2;
    CMostStringField m_field3;
    CMostFlagField m_field4;
};

class CMostMethod260 : public CMostMethodBase501 {
public:
    CMostMethod260();
    virtual ~CMostMethod260();
    virtual void createFields(CMostRow *row) __asm__("FUN_0818f010");
    virtual void resetFields(CMostRow *row) __asm__("FUN_0818f10c");
};

class CMostMethod274 : public CMostMethodBase501 {
public:
    CMostMethod274();
    virtual ~CMostMethod274();
    virtual void createFields(CMostRow *row) __asm__("FUN_08193854");
};

class CMostMethod450 : public CMostMethodBase501 {
public:
    CMostMethod450();
    virtual ~CMostMethod450();
    virtual void createFields(CMostRow *row) __asm__("FUN_0818bfa8");
    virtual void resetFields(CMostRow *row) __asm__("FUN_0818c0b8");
};

class CMostMethod452 : public CMostMethodBase501 {
public:
    CMostMethod452();
    virtual ~CMostMethod452();
    virtual void createFields(CMostRow *row) __asm__("FUN_0818ca20");
};

class CMostMethod456 : public CMostMethodBase501 {
public:
    CMostMethod456();
    virtual ~CMostMethod456();
    virtual void createFields(CMostRow *row) __asm__("FUN_0818e350");
    virtual void resetFields(CMostRow *row) __asm__("FUN_0818e444");
};

class CMostMethodc00 : public CMostMethodBase501 {
public:
    CMostMethodc00();
    virtual ~CMostMethodc00();
    virtual void createFields(CMostRow *row) __asm__("FUN_081a49a4");
};

class CMostMethodc01 : public CMostMethodBase501 {
public:
    CMostMethodc01();
    virtual ~CMostMethodc01();
    virtual void createFields(CMostRow *row) __asm__("FUN_081a4ccc");
};

class CMostMethoddf2 : public CMostMethodBase501 {
public:
    CMostMethoddf2();
    virtual ~CMostMethoddf2();
    virtual void createFields(CMostRow *row) __asm__("FUN_08197380");
    virtual void resetFields(CMostRow *row) __asm__("FUN_081974b0");

private:
    CMostSignedWordField m_field0;
    CMostByteField m_field1;
    CMostStreamField m_field2;
    CMostStreamField m_field3;
    CMostByteField m_field4;
};

class CMostMethoddf3 : public CMostMethodBase501 {
public:
    CMostMethoddf3();
    virtual ~CMostMethoddf3();
    virtual void createFields(CMostRow *row) __asm__("FUN_08197bdc");
    virtual void resetFields(CMostRow *row) __asm__("FUN_08197e24");
    int setByte4(unsigned short key, int value) __asm__("FUN_081980bc");

private:
    CMostWordField m_field0;
    CMostLongField m_field1;
    CMostLongField m_field2;
    CMostLongField m_field3;
    CMostByteField m_field4;
    CMostByteField m_field5;
    CMostLongField m_field6;
    CMostStreamField m_field7;
    CMostLongField m_field8;
    CMostLongField m_field9;
    CMostByteField m_field10;
    CMostStreamField m_field11;
};

class CMostMethodf60 : public CMostMethodBase501 {
public:
    CMostMethodf60();
    virtual ~CMostMethodf60();
    virtual void createFields(CMostRow *row) __asm__("FUN_0818f4dc");
    virtual void resetFields(CMostRow *row) __asm__("FUN_0818f65c");
};

class CMostMethodf70 : public CMostMethodBase501 {
public:
    CMostMethodf70();
    virtual ~CMostMethodf70();
    virtual void createFields(CMostRow *row) __asm__("FUN_081a15a4");
    virtual void resetFields(CMostRow *row) __asm__("FUN_081a1738");
};

class CMostMethodf7a : public CMostMethodBase501 {
public:
    CMostMethodf7a();
    virtual ~CMostMethodf7a();
    virtual void createFields(CMostRow *row) __asm__("FUN_081a304c");
    virtual void resetFields(CMostRow *row) __asm__("FUN_081a31fc");
};

class CMostMethodfcd : public CMostMethodBase501 {
public:
    CMostMethodfcd();
    virtual ~CMostMethodfcd();
    virtual void createFields(CMostRow *row) __asm__("FUN_081a0e04");
};

#endif
