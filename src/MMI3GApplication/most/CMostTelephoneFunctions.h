#ifndef CMOSTTELEPHONEFUNCTIONS_H
#define CMOSTTELEPHONEFUNCTIONS_H

#pragma interface

#include "CMostValueProperty.h"

extern const CMostRange telephoneFunction202Range __asm__("d_09d7d538");
extern const CMostRange telephoneFunction402FirstRange __asm__("d_09d7d498");
extern const CMostRange telephoneFunction402SecondRange __asm__("d_09d7d488");

class CMostTelephoneFunction202 : public CMostTextProperty {
public:
    CMostTelephoneFunction202();
    virtual void p0();

private:
    CMostSource m_value;
};

class CMostTelephoneFunction251 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction251();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_value;
};

class CMostTelephoneFunction402 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction402();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_first;
    CMostSource m_second;
};

#endif
