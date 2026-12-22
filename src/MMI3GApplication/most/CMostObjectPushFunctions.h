#ifndef CMOSTOBJECTPUSHFUNCTIONS_H
#define CMOSTOBJECTPUSHFUNCTIONS_H

#pragma interface

#include "CMostValueProperty.h"

extern const CMostRange objectPushFunctionC11Item1Range __asm__("d_09d7d038");

class CMostObjectPushFunctionC12 : public CMostPropertyCtl {
public:
    CMostObjectPushFunctionC12();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_item1;
    CHBParaBool m_item2;
    CMostULongItem m_item3;
};

class CMostObjectPushFunctionC11 : public CMostPropertyCtl {
public:
    CMostObjectPushFunctionC11();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CHBParaString m_item2;
    CMostULongItem m_item3;
    CMostStringItem m_item4;
};

class CMostObjectPushFunctionC02 : public CMostPropertyCtl {
public:
    CMostObjectPushFunctionC02();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_item1;
    CMostULongItem m_item2;
    CHBParaBool m_item3;
};

class CMostObjectPushFunctionC01 : public CMostPropertyCtl {
public:
    CMostObjectPushFunctionC01();
    virtual void p0();
    virtual void c0();

private:
    CHBParaBool m_item1;
};

#endif
