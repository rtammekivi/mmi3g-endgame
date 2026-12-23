#ifndef CTELEPHONEARRAYFUNCTIONS_H
#define CTELEPHONEARRAYFUNCTIONS_H

#pragma interface

#include "CHBValueParameter.h"
#include "CMostValueProperty.h"

class CMostItemMask {
public:
    void resize(int count, int value) __asm__("FUN_0809b69c");
    int isSet(int index) const __asm__("FUN_0809b520");
    void set(int index) __asm__("FUN_0809b566");

private:
    int m_0[3];
};

class CMostItemColumn {
public:
    CMostItemColumn();
    ~CMostItemColumn();
    void append(void *const &item) __asm__("FUN_0805f580");
    CHBValueParameter *&slot(int index) __asm__("FUN_0805f3e4");

private:
    int m_0[4];
};

class CMostNumberColumn : public CMostItemColumn {
public:
    CMostNumberColumn();
};

class CMostFlagColumn : public CMostItemColumn {
public:
    CMostFlagColumn();
};

class CMostArrayFunction : public CMostPropertyBase {
public:
    CMostArrayFunction();
    ~CMostArrayFunction();
    virtual void p0();

protected:
    CMostItemList m_status;
    int m_a0[5];
    CMostItemMask m_statusMask;
    int m_c0;
    int m_c4;
    int m_c8;
    int m_cc;
    int m_d0[4];
    int m_e0;
    int m_e4;
    int m_fieldCount;
    int m_ec[28];
};

class CTelephoneArray605 : public CMostArrayFunction {
public:
    CTelephoneArray605();
    virtual void p0();

private:
    CMostULongItem m_item1;
    CMostULongItem m_item2;
    CMostULongItem m_item3;
    CMostULongItem m_item4;
    CMostULongItem m_item5;
    CMostULongItem m_item6;
    CMostULongItem m_item7;
    CMostULongItem m_item8;
    CMostULongItem m_item9;
    CMostULongItem m_item10;
    CMostNumberColumn m_column;
};

class CTelephoneArray254 : public CMostArrayFunction {
public:
    CTelephoneArray254();
    virtual void p0();

    int setDuration(int index, int seconds);

private:
    CHBParaTag m_item1;
    CHBParaTag m_item2;
    CHBParaTag m_item3;
    CHBParaTag m_item4;
    CHBParaTag m_item5;
    CHBParaTag m_item6;
    CHBParaTag m_item7;
    CHBParaTag m_item8;
    CMostNumberColumn m_column;
};

class CTelephoneArray117 : public CMostArrayFunction {
public:
    CTelephoneArray117();
    virtual void p0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CMostSource m_item3;
    CMostSource m_item4;
    CMostSource m_item5;
    CMostSource m_item6;
    CMostSource m_item7;
    CMostSource m_item8;
    CMostSource m_item9;
    CMostSource m_item10;
    CMostSource m_item11;
    CMostSource m_item12;
    CMostSource m_item13;
    CMostSource m_item14;
    CMostSource m_item15;
    CMostSource m_item16;
    CMostNumberColumn m_column;
};

class CTelephoneArray107 : public CMostArrayFunction {
public:
    CTelephoneArray107();
    virtual void p0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CMostSource m_item3;
    CMostSource m_item4;
    CMostSource m_item5;
    CMostSource m_item6;
    CMostSource m_item7;
    CMostSource m_item8;
    CMostSource m_item9;
    CMostSource m_item10;
    CMostSource m_item11;
    CMostSource m_item12;
    CMostSource m_item13;
    CMostSource m_item14;
    CMostSource m_item15;
    CMostSource m_item16;
    CMostNumberColumn m_column;
};

class CTelephoneArray558 : public CMostArrayFunction {
public:
    CTelephoneArray558();
    virtual void p0();

    int setMember(int index, int isMember);

private:
    CHBParaBool m_item1;
    CHBParaBool m_item2;
    CHBParaBool m_item3;
    CHBParaBool m_item4;
    CHBParaBool m_item5;
    CHBParaBool m_item6;
    CHBParaBool m_item7;
    CHBParaBool m_item8;
    CMostFlagColumn m_column;
};

class CTelephoneArray462 : public CMostArrayFunction {
public:
    CTelephoneArray462();
    virtual void p0();

    int setInserted(int index, int isInserted);

private:
    CHBParaBool m_item1;
    CHBParaBool m_item2;
    CHBParaBool m_item3;
    CHBParaBool m_item4;
    CMostFlagColumn m_column;
};

#endif
