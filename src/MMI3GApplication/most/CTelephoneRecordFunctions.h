#ifndef CTELEPHONERECORDFUNCTIONS_H
#define CTELEPHONERECORDFUNCTIONS_H

#pragma interface

#include "CMostValueProperty.h"

extern const CMostRange telephoneRecord424Item2Range __asm__("d_09d7d3f8");
extern const CMostRange telephoneRecord490Item1Range __asm__("d_09d7d398");
extern const CMostRange telephoneRecord490Item2Range __asm__("d_09d7d388");
extern const CMostRange telephoneRecord490Item3Range __asm__("d_09d7d378");
extern const CMostRange telephoneRecord514Item1Range __asm__("d_09d7d298");
extern const CMostRange telephoneRecord514Item2Range __asm__("d_09d7d288");
extern const CMostRange telephoneRecordc4fItem1Range __asm__("d_09d7d1a8");
extern const CMostRange telephoneRecordc4fItem3Range __asm__("d_09d7d198");
extern const CMostRange telephoneRecordc4fItem5Range __asm__("d_09d7d188");
extern const CMostRange telephoneRecordc4fItem6Range __asm__("d_09d7d178");
extern const CMostRange telephoneRecordc50Item1Range __asm__("d_09d7d158");
extern const CMostRange telephoneRecordc50Item2Range __asm__("d_09d7d148");
extern const CMostRange telephoneRecordc50Item3Range __asm__("d_09d7d138");
extern const CMostRange telephoneRecordc52Item1Range __asm__("d_09d7d108");
extern const CMostRange telephoneRecordc52Item2Range __asm__("d_09d7d0f8");
extern const CMostRange telephoneRecordc52Item4Range __asm__("d_09d7d0e8");
extern const CMostRange telephoneRecordc54Item1Range __asm__("d_09d7d0d8");
extern const CMostRange telephoneRecordc54Item2Range __asm__("d_09d7d0c8");

class CMostRecordFunction : public CMostPropertyBase {
public:
    CMostRecordFunction();
    ~CMostRecordFunction();
    virtual void p0();

protected:
    CMostItemList m_status;
    int m_a0[5];
    CMostErrorData m_error;
    int m_c0;
    int m_c4;
    int m_c8;
    int m_cc;
    int m_d0[4];
    int m_e0;
    int m_e4;
    unsigned char m_fieldCount;
    CMostItemList m_set;
    CMostItemList m_setGet;
    CMostItemList m_get;
    int m_128[11];
};

class CTelephoneRecord424 : public CMostRecordFunction {
public:
    CTelephoneRecord424();
    virtual void p0();

private:
    CHBParaString m_item1;
    CMostSource m_item2;
};

class CTelephoneRecord466 : public CMostRecordFunction {
public:
    CTelephoneRecord466();
    virtual void p0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
};

class CTelephoneRecord490 : public CMostRecordFunction {
public:
    CTelephoneRecord490();
    virtual void p0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CHBParaTag m_item3;
};

class CTelephoneRecord510 : public CMostRecordFunction {
public:
    CTelephoneRecord510();
    virtual void p0();

private:
    CHBParaTag m_item1;
    CHBParaTag m_item2;
    CHBParaTag m_item3;
};

class CTelephoneRecord511 : public CMostRecordFunction {
public:
    CTelephoneRecord511();
    virtual void p0();

private:
    CHBParaTag m_item1;
    CHBParaTag m_item2;
    CMostSource m_item3;
    CMostSource m_item4;
    CHBParaString m_item5;
};

class CTelephoneRecord514 : public CMostRecordFunction {
public:
    CTelephoneRecord514();
    virtual void p0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
};

class CTelephoneRecordc4f : public CMostRecordFunction {
public:
    CTelephoneRecordc4f();
    virtual void p0();

private:
    CMostSource m_item1;
    CHBParaString m_item2;
    CMostSource m_item3;
    CHBParaBool m_item4;
    CMostSource m_item5;
    CMostSource m_item6;
};

class CTelephoneRecordc50 : public CMostRecordFunction {
public:
    CTelephoneRecordc50();
    virtual void p0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CMostSource m_item3;
};

class CTelephoneRecordc52 : public CMostRecordFunction {
public:
    CTelephoneRecordc52();
    virtual void p0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CHBParaBool m_item3;
    CMostSource m_item4;
};

class CTelephoneRecordc54 : public CMostRecordFunction {
public:
    CTelephoneRecordc54();
    virtual void p0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
};

#endif
