#ifndef CMOSTCOMMONFUNCTIONS_H
#define CMOSTCOMMONFUNCTIONS_H

#pragma interface

#include "CMostValueProperty.h"

extern const CMostRange commonFunction100Item2Range __asm__("d_09d1116c");
extern const CMostRange commonFunctionFE1Item3Range __asm__("d_09d1115c");
extern const CMostRange commonFunctionFE2Item2Range __asm__("d_09d1114c");
extern const CMostRange commonFunctionFE3Item5Range __asm__("d_09d1113c");
extern const CMostRange commonFunctionFE4Item2Range __asm__("d_09d1112c");

class CMostCommonFunction100 : public CMostValueProperty {
public:
    CMostCommonFunction100();
    virtual void p0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CMostStringItem m_item3;
};

class CMostCommonFunction101 : public CMostPropertyCtl {
public:
    CMostCommonFunction101();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CMostStringItem m_item3;
};

class CMostCommonFunction102 : public CMostPropertyCtl {
public:
    CMostCommonFunction102();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
};

class CMostCommonFunction104 : public CMostValueProperty {
public:
    CMostCommonFunction104();
    virtual void p0();

private:
    CMostSource m_item1;
    CHBParaString m_item2;
};

class CMostCommonFunction105 : public CMostPropertyCtl {
public:
    CMostCommonFunction105();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CMostStringItem m_item3;
};

class CMostCommonFunction106 : public CMostPropertyCtl {
public:
    CMostCommonFunction106();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
};

class CMostCommonFunctionFE1 : public CMostPropertyCtl {
public:
    CMostCommonFunctionFE1();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CMostSource m_item3;
    CMostSource m_item4;
    CMostStringItem m_item5;
};

class CMostCommonFunctionFE2 : public CMostPropertyCtl {
public:
    CMostCommonFunctionFE2();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CMostSource m_item3;
};

class CMostCommonFunctionFE3 : public CMostPropertyCtl {
public:
    CMostCommonFunctionFE3();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CMostStringItem m_item3;
    CMostSource m_item4;
    CMostSource m_item5;
};

class CMostCommonFunctionFE4 : public CMostPropertyCtl {
public:
    CMostCommonFunctionFE4();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CMostSource m_item3;
};

class CMostCommonFunctionFE5 : public CMostValueProperty {
public:
    CMostCommonFunctionFE5();
    virtual void p0();

private:
    CMostStringItem m_item1;
    CMostSource m_item2;
};

class CMostFblockBase {
public:
    CMostFblockBase(int device, int fblock, int instance, int connection, int isRegistered);
    virtual void b0();

private:
    int m_4[45];
};

class CMostCommonFblock : public CMostFblockBase {
public:
    CMostCommonFblock(int device, int fblock, int instance, int connection, int isRegistered);
    virtual void b0();

private:
    void registerFunctions(int device, int isRegistered) __asm__("FUN_08e41f64");

    CMostCommonFunction100 m_function100;
    CMostCommonFunction101 m_function101;
    CMostCommonFunction102 m_function102;
    CMostCommonFunction104 m_function104;
    CMostCommonFunction105 m_function105;
    CMostCommonFunction106 m_function106;
    CMostCommonFunctionFE1 m_functionFE1;
    CMostCommonFunctionFE2 m_functionFE2;
    CMostCommonFunctionFE3 m_functionFE3;
    CMostCommonFunctionFE4 m_functionFE4;
    CMostCommonFunctionFE5 m_functionFE5;
};

#endif
