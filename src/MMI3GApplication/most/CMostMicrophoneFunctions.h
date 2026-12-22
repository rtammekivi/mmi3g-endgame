#ifndef CMOSTMICROPHONEFUNCTIONS_H
#define CMOSTMICROPHONEFUNCTIONS_H

#pragma interface

#include "CMostValueProperty.h"

extern const CMostRange microphoneFunctionC00Item1Range __asm__("d_09d7cfa8");
extern const CMostRange microphoneFunctionC21Item1Range __asm__("d_09d7cf98");

class CMostMicrophoneFunction113 : public CMostValueProperty {
public:
    CMostMicrophoneFunction113();
    virtual void p0();

private:
    CMostSource m_item1;
    CHBParaBool m_item2;
};

class CMostMicrophoneFunctionC00 : public CMostPropertyCtl {
public:
    CMostMicrophoneFunctionC00();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
};

class CMostMicrophoneFunctionC21 : public CMostValueProperty {
public:
    CMostMicrophoneFunctionC21();
    virtual void p0();

private:
    CMostSource m_item1;
    CMostLongItem m_item2;
    CMostLongItem m_item3;
    CHBParaTag m_item4;
};

#endif
