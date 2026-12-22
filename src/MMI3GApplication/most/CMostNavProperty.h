#ifndef CMOSTNAVPROPERTY_H
#define CMOSTNAVPROPERTY_H

#pragma interface

#include "CMostValueProperty.h"

extern const CMostRange longRange __asm__("d_09a6b9c8");

class CMostClassifiedProperty : public CMostPropertyBase {
public:
    CMostClassifiedProperty();
    ~CMostClassifiedProperty();
    virtual void p0();

protected:
    CMostItemList m_status;
    int m_a0[5];
    CMostErrorData m_error;
    int m_c0;
    int m_c4;
    int m_c8;
    int m_cc;
    int m_d0[6];
    unsigned char m_fieldCount;
    CMostItemList m_get;
    CMostItemList m_setGet;
    CMostItemList m_set;
    CMostItemList m_128;
    CMostItemList m_13c;
    unsigned char m_150;
    unsigned char m_151;
};

class CMostTriggerMethod : public CMostPropertyCtl {
public:
    CMostTriggerMethod();
    ~CMostTriggerMethod();
    virtual void p0();
    virtual void c0();
};

#endif
