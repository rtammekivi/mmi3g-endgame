#ifndef CMOSTMICROPHONEFUNCTIONS_H
#define CMOSTMICROPHONEFUNCTIONS_H

#pragma interface

#include "CMostPropertyCtl.h"

extern const CMostRange microphoneFunctionC00Range __asm__("d_09d7cfa8");

class CMostMicrophoneFunctionC00 : public CMostPropertyCtl {
public:
    CMostMicrophoneFunctionC00();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_value;
};

#endif
